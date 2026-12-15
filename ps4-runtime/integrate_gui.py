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

panel_source = Path(__file__).with_name("ps4-project-panel.jsx").read_text()
panel_target = src / "components" / "ps4-project-panel.jsx"
panel_target.parent.mkdir(parents=True, exist_ok=True)
panel_target.write_text(panel_source)

text = gui.read_text()
imports = "import ScratchPs4Runtime from '../ps4-runtime-host';\nimport Ps4ProjectPanel from '../components/ps4-project-panel.jsx';\n"
if "ScratchPs4Runtime from '../ps4-runtime-host'" not in text:
    anchor = "import GUIComponent from '../components/gui/gui.jsx';\n"
    if anchor not in text:
        raise SystemExit("Could not locate GUI component import anchor")
    text = text.replace(anchor, anchor + imports, 1)

mount_anchor = "        this.maybePrewarmPaperSandbox();\n"
mount_code = """        this.maybePrewarmPaperSandbox();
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
if "this.ps4Runtime = new ScratchPs4Runtime" not in text:
    if text.count(mount_anchor) != 1:
        raise SystemExit("Could not locate unique GUI mount anchor")
    text = text.replace(mount_anchor, mount_code, 1)

if "componentWillUnmount ()" not in text:
    update_anchor = "    componentDidUpdate (prevProps) {\n"
    unmount = """    componentWillUnmount () {
        if (this.ps4Runtime) {
            this.ps4Runtime.dispose();
            this.ps4Runtime = null;
        }
    }
"""
    if update_anchor not in text:
        raise SystemExit("Could not locate GUI update lifecycle anchor")
    text = text.replace(update_anchor, unmount + update_anchor, 1)

project_anchor = "            this.props.storage.setProjectMetadata?.(this.props.projectId);\n        }\n"
project_code = """            this.props.storage.setProjectMetadata?.(this.props.projectId);
            if (this.ps4Runtime && this.props.projectId !== null && this.props.projectId !== undefined) {
                this.ps4Runtime.setActiveProject(String(this.props.projectId), 'Scratch Project');
            }
        }
"""
if "this.ps4Runtime.setActiveProject" not in text:
    if text.count(project_anchor) != 1:
        raise SystemExit("Could not locate project-id update anchor")
    text = text.replace(project_anchor, project_code, 1)

render_anchor = """        return (
            <GUIComponent
"""
render_code = """        return (
            <React.Fragment>
            <GUIComponent
"""
if "<Ps4ProjectPanel runtime={this.state && this.state.ps4Runtime} />" not in text:
    if text.count(render_anchor) != 1:
        raise SystemExit("Could not locate GUI render anchor")
    text = text.replace(render_anchor, render_code, 1)
    close_anchor = """            >
                {children}
            </GUIComponent>
        );
"""
    close_code = """            >
                {children}
            </GUIComponent>
            <Ps4ProjectPanel runtime={this.state && this.state.ps4Runtime} />
            </React.Fragment>
        );
"""
    if text.count(close_anchor) != 1:
        raise SystemExit("Could not locate GUI render closing anchor")
    text = text.replace(close_anchor, close_code, 1)

gui.write_text(text)
print("Scratch PS4 runtime and project panel integrated into Scratch GUI.")
