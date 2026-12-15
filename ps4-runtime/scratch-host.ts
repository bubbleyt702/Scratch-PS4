/**
 * Connects the official Scratch VM to PS4 browser-host services.
 *
 * The VM remains authoritative for SB3 serialization. The repository is
 * replaceable: browser builds use IndexedDB; a native host can implement the
 * same interface with /data/Scratch-PS4/Projects.
 */
import { DualShockGamepad, PadInput, ProjectRepository, ProjectStorage, StoredProject } from "./bridge";

export interface ScratchVmApi {
  loadProject(sb3: Uint8Array): Promise<unknown>;
  saveProjectSb3(): Promise<Uint8Array>;
}

export interface ScratchPs4RuntimeOptions {
  projectId?: string;
  projectName?: string;
  onPadInput?: (input: PadInput) => void;
  onError?: (error: Error) => void;
  /** Connect this to the GUI's project-state subscription for autosave. */
  subscribeToProjectChanges?: (listener: () => void) => () => void;
  autosaveDelayMs?: number;
}

function asError(value: unknown): Error {
  return value instanceof Error ? value : new Error(String(value));
}

function safeProjectName(value: string): string {
  return (value.replace(/[^a-z0-9-_ ]/gi, "_").trim() || "Scratch Project").replace(/\.sb3$/i, "");
}

function assertSb3(bytes: Uint8Array): void {
  // Scratch .sb3 is a ZIP archive. The VM performs the full archive/project validation.
  if (bytes.byteLength < 4 || bytes[0] !== 0x50 || bytes[1] !== 0x4b) {
    throw new Error("This file is not a valid ZIP-based Scratch .sb3 project");
  }
}

function downloadSb3(bytes: Uint8Array, fileName: string): void {
  const buffer = new ArrayBuffer(bytes.byteLength);
  new Uint8Array(buffer).set(bytes);
  const blob = new Blob([buffer], { type: "application/x.scratch.sb3" });
  const url = URL.createObjectURL(blob);
  const anchor = document.createElement("a");
  anchor.href = url;
  anchor.download = safeProjectName(fileName) + ".sb3";
  anchor.click();
  window.setTimeout(() => URL.revokeObjectURL(url), 1500);
}

export class ScratchPs4Runtime {
  private readonly pad = new DualShockGamepad();
  private readonly repository: ProjectRepository;
  private activeProjectId: string;
  private activeProjectName: string;
  private autosaveTimer: number | undefined;
  private unsubscribe?: () => void;
  private started = false;

  constructor(
    private readonly vm: ScratchVmApi,
    options: ScratchPs4RuntimeOptions = {},
    repository: ProjectRepository = new ProjectStorage()
  ) {
    this.repository = repository;
    this.activeProjectId = options.projectId ?? "scratch-project-1";
    this.activeProjectName = options.projectName ?? "Scratch Project";
    this.onPadInput = options.onPadInput;
    this.onError = options.onError;
    this.subscribe = options.subscribeToProjectChanges;
    this.autosaveDelayMs = Math.max(250, options.autosaveDelayMs ?? 1500);
  }

  private readonly onPadInput?: (input: PadInput) => void;
  private readonly onError?: (error: Error) => void;
  private readonly subscribe?: (listener: () => void) => () => void;
  private readonly autosaveDelayMs: number;

  start(): void {
    if (this.started) return;
    this.started = true;
    this.pad.start((input) => this.onPadInput?.(input));
    this.unsubscribe = this.subscribe?.(() => this.scheduleAutosave());
  }

  dispose(): void {
    this.started = false;
    this.pad.stop();
    this.unsubscribe?.();
    this.unsubscribe = undefined;
    if (this.autosaveTimer !== undefined) {
      window.clearTimeout(this.autosaveTimer);
      this.autosaveTimer = undefined;
    }
  }

  setActiveProject(id: string, name: string): void {
    if (!id.trim() || !name.trim()) throw new Error("Project id and name are required");
    this.activeProjectId = id;
    this.activeProjectName = safeProjectName(name);
  }

  listProjects(): Promise<StoredProject[]> {
    return this.repository.list();
  }

  async saveProject(): Promise<void> {
    const archive = await this.vm.saveProjectSb3();
    assertSb3(archive);
    await this.repository.save(this.activeProjectId, this.activeProjectName, archive);
  }

  async loadProject(id: string): Promise<void> {
    const archive = await this.repository.load(id);
    if (!archive) throw new Error("The selected saved project was not found");
    assertSb3(archive);
    await this.vm.loadProject(archive);
    const record = (await this.repository.list()).find((item) => item.id === id);
    if (record) this.setActiveProject(record.id, record.name);
  }

  async importProject(file: File): Promise<void> {
    if (!file.name.toLowerCase().endsWith(".sb3")) {
      throw new Error("Choose a Scratch .sb3 project file");
    }
    const archive = new Uint8Array(await file.arrayBuffer());
    assertSb3(archive);
    // Scratch VM parses the real SB3 archive and restores targets, assets and blocks.
    await this.vm.loadProject(archive);
    this.setActiveProject(`import-${Date.now()}`, safeProjectName(file.name));
    await this.repository.save(this.activeProjectId, this.activeProjectName, archive);
  }

  async exportProject(fileName = this.activeProjectName): Promise<void> {
    const archive = await this.vm.saveProjectSb3();
    assertSb3(archive);
    downloadSb3(archive, fileName);
  }

  async deleteProject(id: string): Promise<void> {
    await this.repository.remove(id);
    if (id === this.activeProjectId) {
      this.activeProjectId = `scratch-project-${Date.now()}`;
      this.activeProjectName = "Scratch Project";
    }
  }

  private scheduleAutosave(): void {
    if (this.autosaveTimer !== undefined) window.clearTimeout(this.autosaveTimer);
    this.autosaveTimer = window.setTimeout(() => {
      this.autosaveTimer = undefined;
      void this.saveProject().catch((error: unknown) => this.onError?.(asError(error)));
    }, this.autosaveDelayMs);
  }
}
