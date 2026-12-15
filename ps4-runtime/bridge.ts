/**
 * Scratch PS4 browser-host adapter.
 * This is a browser integration layer, not an embedded browser for the native PKG.
 */
export type PadAction =
  | "up" | "down" | "left" | "right"
  | "confirm" | "cancel" | "menu" | "tab"
  | "pageUp" | "pageDown" | "run" | "stop";

export interface PadInput { action: PadAction; pressed: boolean; repeat: boolean; }
export interface Sb3ArchiveCodec<TProject> {
  decode(bytes: Uint8Array): Promise<TProject>;
  encode(project: TProject): Promise<Uint8Array>;
}
export interface ProjectRepository {
  list(): Promise<StoredProject[]>;
  save(id: string, name: string, archive: Uint8Array): Promise<void>;
  load(id: string): Promise<Uint8Array | null>;
  remove(id: string): Promise<void>;
}

export interface StoredProject {
  id: string; name: string; updatedAt: number; archive: ArrayBuffer;
}

const DB_NAME = "scratch-ps4-projects";
const DB_VERSION = 1;
const STORE = "projects";

function requestResult<T>(request: IDBRequest<T>): Promise<T> {
  return new Promise((resolve, reject) => {
    request.onsuccess = () => resolve(request.result);
    request.onerror = () => reject(request.error ?? new Error("IndexedDB request failed"));
  });
}

export class ProjectStorage implements ProjectRepository {
  private database?: Promise<IDBDatabase>;
  private open(): Promise<IDBDatabase> {
    if (!("indexedDB" in globalThis)) return Promise.reject(new Error("Persistent browser storage is unavailable"));
    if (!this.database) {
      this.database = new Promise((resolve, reject) => {
        const request = indexedDB.open(DB_NAME, DB_VERSION);
        request.onupgradeneeded = () => {
          const db = request.result;
          if (!db.objectStoreNames.contains(STORE)) db.createObjectStore(STORE, { keyPath: "id" });
        };
        request.onsuccess = () => resolve(request.result);
        request.onerror = () => reject(request.error ?? new Error("Could not open project storage"));
        request.onblocked = () => reject(new Error("Project storage upgrade is blocked"));
      });
    }
    return this.database;
  }
  async list(): Promise<StoredProject[]> {
    const db = await this.open();
    return requestResult(db.transaction(STORE, "readonly").objectStore(STORE).getAll()) as Promise<StoredProject[]>;
  }
  async save(id: string, name: string, archive: Uint8Array): Promise<void> {
    if (!id.trim() || !name.trim()) throw new Error("Project id and name are required");
    const db = await this.open();
    const record: StoredProject = { id, name, updatedAt: Date.now(), archive: archive.slice().buffer };
    const tx = db.transaction(STORE, "readwrite");
    tx.objectStore(STORE).put(record);
    await new Promise<void>((resolve, reject) => {
      tx.oncomplete = () => resolve();
      tx.onerror = () => reject(tx.error ?? new Error("Project save failed"));
      tx.onabort = () => reject(tx.error ?? new Error("Project save was aborted"));
    });
  }
  async load(id: string): Promise<Uint8Array | null> {
    const db = await this.open();
    const record = await requestResult(db.transaction(STORE, "readonly").objectStore(STORE).get(id)) as StoredProject | undefined;
    return record ? new Uint8Array(record.archive.slice(0)) : null;
  }
  async remove(id: string): Promise<void> {
    const db = await this.open();
    const tx = db.transaction(STORE, "readwrite");
    tx.objectStore(STORE).delete(id);
    await new Promise<void>((resolve, reject) => {
      tx.oncomplete = () => resolve();
      tx.onerror = () => reject(tx.error ?? new Error("Project delete failed"));
      tx.onabort = () => reject(tx.error ?? new Error("Project delete was aborted"));
    });
  }
}

const BUTTON_ACTIONS: Array<[number, PadAction]> = [
  [0, "confirm"], [1, "cancel"], [2, "tab"], [3, "menu"],
  [4, "pageUp"], [5, "pageDown"], [9, "run"], [8, "stop"],
];
const KEY_MAP: Record<PadAction, string> = {
  up: "ArrowUp", down: "ArrowDown", left: "ArrowLeft", right: "ArrowRight",
  confirm: "Enter", cancel: "Escape", menu: "ContextMenu", tab: "Tab",
  pageUp: "PageUp", pageDown: "PageDown", run: "F5", stop: "Escape",
};

export class DualShockGamepad {
  private frame = 0;
  private previous = new Set<PadAction>();
  private heldSince = new Map<PadAction, number>();
  private listener?: (input: PadInput) => void;
  private enabled = false;

  start(listener: (input: PadInput) => void): void {
    this.listener = listener;
    if (this.enabled) return;
    this.enabled = true;
    window.addEventListener("gamepadconnected", this.onConnection);
    window.addEventListener("gamepaddisconnected", this.onDisconnection);
    this.frame = requestAnimationFrame(this.poll);
  }
  stop(): void {
    this.enabled = false;
    cancelAnimationFrame(this.frame);
    window.removeEventListener("gamepadconnected", this.onConnection);
    window.removeEventListener("gamepaddisconnected", this.onDisconnection);
    for (const action of this.previous) this.emit(action, false, false);
    this.previous.clear();
    this.heldSince.clear();
  }
  private onConnection = (): void => {};
  private onDisconnection = (): void => {
    for (const action of this.previous) this.emit(action, false, false);
    this.previous.clear();
    this.heldSince.clear();
  };
  private poll = (now: number): void => {
    if (!this.enabled) return;
    const pads = navigator.getGamepads?.();
    const pad = pads ? Array.from(pads).find((item) => item?.connected) : null;
    const active = new Set<PadAction>();
    if (pad) {
      const axisX = pad.axes[0] ?? 0, axisY = pad.axes[1] ?? 0;
      if (axisX < -0.55) active.add("left");
      if (axisX > 0.55) active.add("right");
      if (axisY < -0.55) active.add("up");
      if (axisY > 0.55) active.add("down");
      for (const [index, action] of BUTTON_ACTIONS) if (pad.buttons[index]?.pressed) active.add(action);
      const dpad: Array<[number, PadAction]> = [[12, "up"], [13, "down"], [14, "left"], [15, "right"]];
      for (const [index, action] of dpad) if (pad.buttons[index]?.pressed) active.add(action);
    }
    for (const action of active) {
      const fresh = !this.previous.has(action);
      const heldAt = this.heldSince.get(action) ?? now;
      if (fresh) {
        this.heldSince.set(action, now);
        this.emit(action, true, false);
      } else if (now - heldAt > 420 && Math.floor((now - heldAt) / 115) !== Math.floor((now - heldAt - 16) / 115)) {
        this.emit(action, true, true);
      }
    }
    for (const action of this.previous) {
      if (!active.has(action)) {
        this.emit(action, false, false);
        this.heldSince.delete(action);
      }
    }
    this.previous = active;
    this.frame = requestAnimationFrame(this.poll);
  };
  private emit(action: PadAction, pressed: boolean, repeat: boolean): void {
    this.listener?.({ action, pressed, repeat });
    const key = KEY_MAP[action];
    window.dispatchEvent(new KeyboardEvent(pressed ? "keydown" : "keyup", { key, bubbles: true }));
    window.dispatchEvent(new CustomEvent<PadInput>("scratch-ps4-input", { detail: { action, pressed, repeat } }));
  }
}

export async function importSb3<TProject>(codec: Sb3ArchiveCodec<TProject>, file: File): Promise<TProject> {
  if (!file.name.toLowerCase().endsWith(".sb3")) throw new Error("Choose a Scratch .sb3 project file");
  const bytes = new Uint8Array(await file.arrayBuffer());
  if (bytes.length < 4 || bytes[0] !== 0x50 || bytes[1] !== 0x4b) {
    throw new Error("The selected file is not a valid ZIP-based SB3 archive");
  }
  return codec.decode(bytes);
}
export async function exportSb3<TProject>(codec: Sb3ArchiveCodec<TProject>, project: TProject, fileName: string): Promise<void> {
  const bytes = await codec.encode(project);
  const safeName = (fileName.replace(/[^a-z0-9-_ ]/gi, "_").trim() || "Scratch-Project").replace(/\.sb3$/i, "");
  const blobBuffer = new ArrayBuffer(bytes.byteLength);
  new Uint8Array(blobBuffer).set(bytes);
  const blob = new Blob([blobBuffer], { type: "application/x.scratch.sb3" });
  const url = URL.createObjectURL(blob);
  const anchor = document.createElement("a");
  anchor.href = url;
  anchor.download = safeName + ".sb3";
  anchor.click();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}
export function chooseSb3File(): Promise<File | null> {
  return new Promise((resolve) => {
    const input = document.createElement("input");
    input.type = "file";
    input.accept = ".sb3,application/x.scratch.sb3,application/zip";
    input.onchange = () => resolve(input.files?.[0] ?? null);
    input.click();
  });
}
