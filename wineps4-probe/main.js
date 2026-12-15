const { app, BrowserWindow } = require("electron");
const fs = require("node:fs");
const path = require("node:path");

// WinePS4 may inject --single-process, --in-process-gpu and --disable-gpu
// to stay within the PS4's process limit. Do not force ANGLE/D3D11 here:
// that can select a graphics backend WinePS4 may not expose to this build.
app.commandLine.appendSwitch("no-sandbox");
app.commandLine.appendSwitch("disable-breakpad");

const logFile = path.join(app.getPath("userData"), "scratch-webgl-probe.log");
function log(message) {
  const line = `[${new Date().toISOString()}] ${message}\n`;
  try {
    fs.mkdirSync(path.dirname(logFile), { recursive: true });
    fs.appendFileSync(logFile, line);
  } catch (_) {}
  console.log(line.trim());
}

process.on("uncaughtException", error => {
  log("UNCAUGHT EXCEPTION: " + (error?.stack || String(error)));
});
process.on("unhandledRejection", reason => {
  log("UNHANDLED REJECTION: " + String(reason?.stack || reason));
});

function createWindow() {
  log("Creating BrowserWindow");
  const win = new BrowserWindow({
    width: 1100,
    height: 760,
    backgroundColor: "#101722",
    autoHideMenuBar: true,
    webPreferences: {
      contextIsolation: true,
      nodeIntegration: false,
      // Chromium's process model is controlled by WinePS4 on this target.
      // Avoid requesting a separate Electron renderer sandbox here.
      sandbox: false
    }
  });

  win.webContents.on("did-fail-load", (_event, code, description, url) => {
    log(`did-fail-load code=${code} description=${description} url=${url}`);
  });
  win.webContents.on("render-process-gone", (_event, details) => {
    log("render-process-gone: " + JSON.stringify(details));
  });
  win.webContents.on("console-message", (_event, details) => {
    log(`renderer console [${details.level}]: ${details.message}`);
  });
  win.on("unresponsive", () => log("BrowserWindow became unresponsive"));
  win.on("closed", () => log("BrowserWindow closed"));

  win.loadFile(path.join(__dirname, "index.html"))
    .then(() => log("index.html loaded"))
    .catch(error => log("loadFile failed: " + (error?.stack || String(error))));
}

log("Process started");
log("Electron=" + process.versions.electron + " Chromium=" + process.versions.chrome + " Node=" + process.versions.node);
log("Platform=" + process.platform + " arch=" + process.arch);
log("argv=" + JSON.stringify(process.argv));
log("commandLine=" + JSON.stringify(app.commandLine.getSwitches()));

app.whenReady().then(() => {
  log("Electron app ready");
  createWindow();
  app.on("activate", () => {
    if (BrowserWindow.getAllWindows().length === 0) createWindow();
  });
}).catch(error => log("app.whenReady failed: " + (error?.stack || String(error))));

app.on("render-process-gone", (_event, _webContents, details) => {
  log("app render-process-gone: " + JSON.stringify(details));
});
app.on("child-process-gone", (_event, details) => {
  log("child-process-gone: " + JSON.stringify(details));
});
app.on("window-all-closed", () => {
  log("All windows closed");
  if (process.platform !== "darwin") app.quit();
});
