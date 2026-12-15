#!/usr/bin/env python3
"""Apply the Scratch PS4 browser-host integration to the pinned Scratch GUI source."""
from pathlib import Path
import sys

if len(sys.argv) != 2:
    raise SystemExit("usage: integrate_gui.py <scratch-gui-src-directory>")
src = Path(sys.argv[1]).resolve()
gui = src / "containers" / "gui.jsx"
if not gui.is_file():
    raise SystemExit(f"Scratch GUI entry component not found: {gui}")
panel_target = src / "components" / "ps4-project-panel.jsx"
panel_target.parent.mkdir(parents=True, exist_ok=True)
panel_target.write_text(Path(__file__).with_name("ps4-project-panel.jsx").read_text())
text = gui.read_text()

imports = "import {ScratchPs4Runtime} from '../ps4-runtime-host';\nimport Ps4ProjectPanel from '../components/ps4-project-panel.jsx';\n"
if "from '../ps4-runtime-host'" not in text:
    anchor = "import GUIComponent from '../components/gui/gui.jsx';\n"
    if anchor not in text:
        raise SystemExit("Could not locate GUI component import anchor")
    text = text.replace(anchor, anchor + imports, 1)

if "this.ps4Runtime = new ScratchPs4Runtime" not in text:
    start = text.find("    componentDidMount () {")
    end = text.find("    componentDidUpdate (prevProps) {", start)
    if start < 0 or end < 0:
        raise SystemExit("Could not locate GUI componentDidMount method")
    method = text[start:end]
    needle = "        this.maybePrewarmPaperSandbox();\n"
    if method.count(needle) != 1:
        raise SystemExit("Could not locate prewarm call inside componentDidMount")
    mount = """        this.maybePrewarmPaperSandbox();
        this.ps4Runtime = new ScratchPs4Runtime(this.props.vm, {
            projectId: this.props.projectId ? String(this.props.projectId) : 'scratch-project-1',
            projectName: 'Scratch Project',
            onPadInput: input => {
                if (!input.pressed || input.repeat) return;
                if (input.action === 'run') this.props.vm.greenFlag();
                if (input.action === 'stop') this.props.vm.stopAll();
            },
            onError: error => console.error('[Scratch PS4 runtime]', error),
            subscribeToProjectChanges: listener => {
                const vm = this.props.vm;
                vm.on('PROJECT_CHANGED', listener);
                return () => vm.removeListener('PROJECT_CHANGED', listener);
            }
        });
        this.ps4Runtime.start();
        this.setState({ps4Runtime: this.ps4Runtime});
"""
    method = method.replace(needle, mount, 1)
    text = text[:start] + method + text[end:]

if "componentWillUnmount ()" not in text:
    anchor = "    componentDidUpdate (prevProps) {\n"
    unmount = """    componentWillUnmount () {
        if (this.ps4Runtime) {
            this.ps4Runtime.dispose();
            this.ps4Runtime = null;
        }
    }
"""
    if anchor not in text:
        raise SystemExit("Could not locate GUI update lifecycle anchor")
    text = text.replace(anchor, unmount + anchor, 1)

if "this.ps4Runtime.setActiveProject" not in text:
    anchor = "            this.props.storage.setProjectMetadata?.(this.props.projectId);\n        }\n"
    replacement = """            this.props.storage.setProjectMetadata?.(this.props.projectId);
            if (this.ps4Runtime && this.props.projectId !== null && this.props.projectId !== undefined) {
                this.ps4Runtime.setActiveProject(String(this.props.projectId), 'Scratch Project');
            }
        }
"""
    if text.count(anchor) != 1:
        raise SystemExit("Could not locate project-id update anchor")
    text = text.replace(anchor, replacement, 1)

if "<Ps4ProjectPanel runtime={this.state && this.state.ps4Runtime} />" not in text:
    anchor = "        return (\n            <GUIComponent\n"
    if text.count(anchor) != 1:
        raise SystemExit("Could not locate GUI render anchor")
    text = text.replace(anchor, "        return (\n            <React.Fragment>\n            <GUIComponent\n", 1)
    anchor = "            >\n                {children}\n            </GUIComponent>\n        );\n"
    replacement = """            >
                {children}
            </GUIComponent>
            <Ps4ProjectPanel runtime={this.state && this.state.ps4Runtime} />
            </React.Fragment>
        );
"""
    if text.count(anchor) != 1:
        raise SystemExit("Could not locate GUI render closing anchor")
    text = text.replace(anchor, replacement, 1)

gui.write_text(text)
print("Scratch PS4 runtime and project panel integrated into Scratch GUI.")
