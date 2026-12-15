import React from 'react';

const shellStyle = {
    position: 'fixed',
    left: '12px',
    bottom: '12px',
    zIndex: 10000,
    display: 'flex',
    alignItems: 'center',
    flexWrap: 'wrap',
    gap: '8px',
    maxWidth: 'calc(100vw - 24px)',
    padding: '10px 12px',
    color: '#fff',
    background: 'rgba(24, 31, 42, 0.96)',
    border: '1px solid #536174',
    borderRadius: '10px',
    boxShadow: '0 4px 18px rgba(0,0,0,.35)',
    font: '13px Arial, sans-serif'
};
const buttonStyle = {
    padding: '7px 10px',
    color: '#fff',
    background: '#34465d',
    border: '1px solid #71839a',
    borderRadius: '6px',
    cursor: 'pointer'
};

class Ps4ProjectPanel extends React.Component {
    state = {projects: [], selected: '', error: ''};

    componentDidMount () {
        this.refresh();
    }

    componentDidUpdate (previousProps) {
        if (previousProps.runtime !== this.props.runtime) this.refresh();
    }

    refresh = async () => {
        if (!this.props.runtime) return;
        try {
            const projects = await this.props.runtime.listProjects();
            this.setState({
                projects,
                selected: this.state.selected || (projects[0] && projects[0].id) || '',
                error: ''
            });
        } catch (error) {
            this.setState({error: error.message || String(error)});
        }
    };

    run = async action => {
        if (!this.props.runtime) return;
        try {
            await action();
            await this.refresh();
            this.setState({error: ''});
        } catch (error) {
            this.setState({error: error.message || String(error)});
        }
    };

    importFile = event => {
        const file = event.target.files && event.target.files[0];
        if (file) this.run(() => this.props.runtime.importProject(file));
        event.target.value = '';
    };

    render () {
        const runtime = this.props.runtime;
        if (!runtime) return null;
        return (
            <div style={shellStyle} role="region" aria-label="Scratch PS4 project tools">
                <strong>PS4 Projects</strong>
                <button style={buttonStyle} onClick={() => this.run(() => runtime.saveProject())}>Save</button>
                <button style={buttonStyle} onClick={() => this.fileInput && this.fileInput.click()}>Import .sb3</button>
                <button style={buttonStyle} onClick={() => this.run(() => runtime.exportProject())}>Export .sb3</button>
                <input
                    ref={node => { this.fileInput = node; }}
                    type="file"
                    accept=".sb3,application/zip"
                    onChange={this.importFile}
                    style={{display: 'none'}}
                />
                <select
                    aria-label="Saved Scratch projects"
                    value={this.state.selected}
                    onChange={event => this.setState({selected: event.target.value})}
                    style={{padding: '7px', maxWidth: '180px'}}
                >
                    <option value="">Saved projects</option>
                    {this.state.projects.map(project => (
                        <option key={project.id} value={project.id}>{project.name}</option>
                    ))}
                </select>
                <button
                    style={buttonStyle}
                    disabled={!this.state.selected}
                    onClick={() => this.run(() => runtime.loadProject(this.state.selected))}
                >Open</button>
                <button
                    style={buttonStyle}
                    disabled={!this.state.selected}
                    onClick={() => this.run(() => runtime.deleteProject(this.state.selected))}
                >Delete</button>
                {this.state.error ? <span role="alert">{this.state.error}</span> : null}
            </div>
        );
    }
}

export default Ps4ProjectPanel;
