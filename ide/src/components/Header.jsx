import React from "react";
import { Code2, Play } from "lucide-react";

const Header = ({ language, setLanguage, runCode }) => {
  return (
    <header style={{
      padding: '15px 20px',
      backgroundColor: '#111',
      borderBottom: '1px solid #333',
      display: 'flex',
      alignItems: 'center',
      justifyContent: 'space-between'
    }}>
      <div style={{
        display: 'flex',
        alignItems: 'center',
        gap: '12px'
      }}>
        <div style={{
          display: 'flex',
          alignItems: 'center',
          gap: '10px'
        }}>
          <div style={{
            padding: '8px',
            backgroundColor: '#ff6b6b',
            borderRadius: '10px',
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'center'
          }}>
            <Code2 size={24} color="#000" />
          </div>
          <div>
            <h1 style={{
              fontSize: '24px',
              fontWeight: '700',
              background: 'linear-gradient(90deg, #ff6b6b, #ffd166)',
              WebkitBackgroundClip: 'text',
              WebkitTextFillColor: 'transparent',
              margin: 0
            }}>
              Py++ IDE
            </h1>
            <p style={{
              fontSize: '12px',
              color: '#888',
              margin: '2px 0 0 0'
            }}>
              Custom Language Development
            </p>
          </div>
        </div>
      </div>
      
      <div style={{
        display: 'flex',
        alignItems: 'center',
        gap: '15px'
      }}>

        <button
          onClick={runCode}
          style={{
            display: 'flex',
            alignItems: 'center',
            gap: '8px',
            padding: '10px 24px',
            backgroundColor: '#ff6b6b',
            color: '#000',
            border: 'none',
            borderRadius: '8px',
            cursor: 'pointer',
            fontFamily: "'Inter', sans-serif",
            fontSize: '14px',
            fontWeight: '600',
            transition: 'all 0.2s'
          }}
          onMouseEnter={(e) => e.target.style.transform = 'scale(1.05)'}
          onMouseLeave={(e) => e.target.style.transform = 'scale(1)'}
        >
          <Play size={16} fill="#000" />
          {language === 'javascript' ? 'Run JavaScript' : 'Run Py++'}
        </button>
      </div>
    </header>
  );
};

export default Header;