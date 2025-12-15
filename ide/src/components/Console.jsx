import React from "react";
import { Terminal, X, Upload } from "lucide-react";

const Console = ({ logs, clearConsole, title = "CONSOLE", onUploadClick }) => {
  const getLogIcon = (type) => {
    switch(type) {
      case 'error': return <Terminal size={12} color="#ff6b6b" />;
      case 'warn': return <Terminal size={12} color="#ffd166" />;
      case 'info': return <Terminal size={12} color="#4ecdc4" />;
      case 'success': return <Terminal size={12} color="#00ffaa" />;
      default: return <Terminal size={12} color="#e0e0e0" />;
    }
  };

  const getLogColor = (type) => {
    switch(type) {
      case 'error': return '#ff6b6b';
      case 'warn': return '#ffd166';
      case 'info': return '#4ecdc4';
      case 'success': return '#00ffaa';
      default: return '#e0e0e0';
    }
  };

  return (
    <div style={{
      flex: 1,
      display: 'flex',
      flexDirection: 'column',
      backgroundColor: '#1a1a1a',
      borderRadius: '8px',
      border: '1px solid #333',
      overflow: 'hidden'
    }}>
      {/* Header */}
      <div style={{
        padding: '12px 20px',
        backgroundColor: '#111',
        borderBottom: '1px solid #333',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'space-between'
      }}>
        <div style={{
          display: 'flex',
          alignItems: 'center',
          gap: '10px'
        }}>
          <Terminal size={16} color="#ff6b6b" />
          <span style={{
            fontWeight: '600',
            color: '#e0e0e0',
            fontSize: '14px'
          }}>
            {title}
          </span>
          <span style={{
            padding: '2px 8px',
            backgroundColor: '#333',
            color: '#888',
            borderRadius: '10px',
            fontSize: '11px',
            fontWeight: '500'
          }}>
            {logs.length} messages
          </span>
        </div>

        {/* Buttons */}
        <div style={{ display: 'flex', alignItems: 'center', gap: '10px' }}>
          {onUploadClick && (
            <button
              onClick={onUploadClick}
              style={{
                padding: '6px 12px',
                backgroundColor: '#222',
                border: '1px solid #333',
                color: '#ffd166',
                cursor: 'pointer',
                borderRadius: '6px',
                fontSize: '12px',
                display: 'flex',
                alignItems: 'center',
                gap: '6px',
                transition: 'all 0.2s'
              }}
              onMouseEnter={(e) => {
                e.target.style.backgroundColor = '#333';
                e.target.style.borderColor = '#ffd166';
              }}
              onMouseLeave={(e) => {
                e.target.style.backgroundColor = '#222';
                e.target.style.borderColor = '#333';
              }}
            >
              <Upload size={12} />
              Upload
            </button>
          )}

          <button
            onClick={clearConsole}
            style={{
              padding: '6px',
              backgroundColor: 'transparent',
              border: 'none',
              color: '#888',
              cursor: 'pointer',
              borderRadius: '6px',
              display: 'flex',
              alignItems: 'center',
              justifyContent: 'center',
              transition: 'all 0.2s'
            }}
            onMouseEnter={(e) => {
              e.target.style.backgroundColor = '#333';
              e.target.style.color = '#ff6b6b';
            }}
            onMouseLeave={(e) => {
              e.target.style.backgroundColor = 'transparent';
              e.target.style.color = '#888';
            }}
          >
            <X size={16} />
          </button>
        </div>
      </div>

      {/* Log Content */}
      <div style={{
        flex: 1,
        overflowY: 'auto',
        padding: '15px',
        fontFamily: "'JetBrains Mono', monospace",
        fontSize: '13px'
      }}>
        {logs.length === 0 ? (
          <div style={{
            height: '100%',
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'center',
            color: '#666',
            flexDirection: 'column',
            gap: '10px'
          }}>
            <Terminal size={32} color="#333" />
            <div style={{ textAlign: 'center' }}>
              <div>No output yet</div>
              <div style={{ fontSize: '12px', color: '#555', marginTop: '5px' }}>
                Run code to see output here
              </div>
            </div>
          </div>
        ) : (
          logs.map((log, index) => (
            <div
              key={index}
              style={{
                padding: '8px 0',
                borderBottom: '1px solid #222',
                display: 'flex',
                alignItems: 'flex-start',
                gap: '10px'
              }}
            >
              <div style={{ flexShrink: 0, marginTop: '2px' }}>
                {getLogIcon(log.type)}
              </div>
              <div style={{ flex: 1 }}>
                <div style={{
                  color: getLogColor(log.type),
                  whiteSpace: 'pre-wrap',
                  wordBreak: 'break-word',
                  lineHeight: '1.5'
                }}>
                  {log.message}
                </div>
                {log.timestamp && (
                  <div style={{
                    fontSize: '11px',
                    color: '#666',
                    marginTop: '4px',
                    fontFamily: "'Inter', sans-serif"
                  }}>
                    {log.timestamp}
                  </div>
                )}
              </div>
            </div>
          ))
        )}
      </div>
    </div>
  );
};

export default Console;
