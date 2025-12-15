import React from "react";
import { 
  FileCode, 
  Folder,
  Download,
  Upload,
  Play,
  RefreshCw
} from "lucide-react";

const Sidebar = ({ 
  activeTab, 
  setActiveTab,
  saveAndRunParser,
  uploadParserResults,
  clearConsole
}) => {
  return (
    <aside style={{
      width: '250px',
      backgroundColor: '#111',
      padding: '20px 0',
      borderRight: '1px solid #333',
      display: 'flex',
      flexDirection: 'column'
    }}>
      <div>
        <div style={{
          padding: '0 20px 15px 20px',
          display: 'flex',
          alignItems: 'center',
          gap: '10px',
          borderBottom: '1px solid #333'
        }}>
          <Folder size={18} color="#ff6b6b" />
          <span style={{
            fontWeight: '600',
            color: '#fff',
            fontSize: '14px'
          }}>
            FILES
          </span>
        </div>
        
        <div style={{ marginTop: '15px' }}>
          {['script.pypp', 'input.txt', 'output.txt', 'parser.log'].map((file) => (
            <button
              key={file}
              onClick={() => setActiveTab(file)}
              style={{
                width: '100%',
                padding: '10px 20px',
                display: 'flex',
                alignItems: 'center',
                gap: '10px',
                background: activeTab === file ? '#ff6b6b20' : 'transparent',
                border: 'none',
                color: activeTab === file ? '#ff6b6b' : '#aaa',
                cursor: 'pointer',
                fontFamily: "'JetBrains Mono', monospace",
                fontSize: '13px',
                transition: 'all 0.2s',
                borderLeft: `3px solid ${activeTab === file ? '#ff6b6b' : 'transparent'}`
              }}
              onMouseEnter={(e) => {
                if (activeTab !== file) {
                  e.target.style.backgroundColor = '#222';
                  e.target.style.color = '#fff';
                }
              }}
              onMouseLeave={(e) => {
                if (activeTab !== file) {
                  e.target.style.backgroundColor = 'transparent';
                  e.target.style.color = '#aaa';
                }
              }}
            >
              <FileCode size={14} />
              {file}
            </button>
          ))}
        </div>
      </div>
      
      <div style={{ marginTop: '20px' }}>
        <div style={{
          padding: '0 20px 15px 20px',
          display: 'flex',
          alignItems: 'center',
          gap: '10px',
          borderBottom: '1px solid #333'
        }}>
          <Play size={16} color="#4ecdc4" />
          <span style={{
            fontWeight: '600',
            color: '#fff',
            fontSize: '14px'
          }}>
            ACTIONS
          </span>
        </div>
        
        <div style={{ marginTop: '15px' }}>
          <button
            onClick={saveAndRunParser}
            style={{
              width: '100%',
              padding: '12px 20px',
              display: 'flex',
              alignItems: 'center',
              gap: '10px',
              background: 'transparent',
              border: 'none',
              color: '#4ecdc4',
              cursor: 'pointer',
              fontSize: '13px',
              transition: 'all 0.2s'
            }}
            onMouseEnter={(e) => {
              e.target.style.backgroundColor = '#222';
              e.target.style.paddingLeft = '25px';
            }}
            onMouseLeave={(e) => {
              e.target.style.backgroundColor = 'transparent';
              e.target.style.paddingLeft = '20px';
            }}
          >
            <Play size={14} />
            Save & Parse
          </button>
          
          <button
            onClick={uploadParserResults}
            style={{
              width: '100%',
              padding: '12px 20px',
              display: 'flex',
              alignItems: 'center',
              gap: '10px',
              background: 'transparent',
              border: 'none',
              color: '#ffd166',
              cursor: 'pointer',
              fontSize: '13px',
              transition: 'all 0.2s'
            }}
            onMouseEnter={(e) => {
              e.target.style.backgroundColor = '#222';
              e.target.style.paddingLeft = '25px';
            }}
            onMouseLeave={(e) => {
              e.target.style.backgroundColor = 'transparent';
              e.target.style.paddingLeft = '20px';
            }}
          >
            <Upload size={14} />
            Upload Results
          </button>
          
          <button
            onClick={clearConsole}
            style={{
              width: '100%',
              padding: '12px 20px',
              display: 'flex',
              alignItems: 'center',
              gap: '10px',
              background: 'transparent',
              border: 'none',
              color: '#ff6b6b',
              cursor: 'pointer',
              fontSize: '13px',
              transition: 'all 0.2s'
            }}
            onMouseEnter={(e) => {
              e.target.style.backgroundColor = '#222';
              e.target.style.paddingLeft = '25px';
            }}
            onMouseLeave={(e) => {
              e.target.style.backgroundColor = 'transparent';
              e.target.style.paddingLeft = '20px';
            }}
          >
            <RefreshCw size={14} />
            Clear Console
          </button>
        </div>
      </div>
      
      <div style={{ marginTop: 'auto', padding: '20px' }}>
        <div style={{
          fontSize: '11px',
          color: '#888',
          lineHeight: '1.5',
          padding: '12px',
          backgroundColor: '#222',
          borderRadius: '8px'
        }}>
          <div style={{ color: '#fff', marginBottom: '8px', fontSize: '12px' }}>
            Workflow:
          </div>
          1. Write Py++ code
          <br />
          2. Click "Save & Parse"
          <br />
          3. Run parser.exe manually
          <br />
          4. Click "Upload Results"
        </div>
      </div>
    </aside>
  );
};

export default Sidebar;