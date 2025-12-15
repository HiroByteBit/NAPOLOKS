import React, { useState, useCallback } from "react";
import Editor from "./components/Editor";
import Console from "./components/Console";
import Header from "./components/Header";

function App() {
  const [code, setCode] = useState(`int a = 1, x = 1;
int s = a + x;

str Name = "John";
out: Name;
out: a + x;
out: s;`);

  const [outputLogs, setOutputLogs] = useState([]);
  const [mipsLogs, setMipsLogs] = useState([]);
  const [language] = useState("pypp"); // fixed as Py++

  // Save and run parser (via server)
  const saveAndRunParser = () => {
    setOutputLogs([]);
    setMipsLogs([]);

    fetch("http://localhost:5000/run-pypp", {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ code })
    })
      .then(res => res.json())
      .then(data => {
        const newOutputLogs = [];
        const newMipsLogs = [];

        // Check for parser errors first
        const parserError = data.error || data.stderr;

        if (parserError) {
          // Clean error: remove command paths, empty lines, duplicates
          const cleanedError = parserError
            .split("\n")
            .filter(line => line.trim())
            .map(line => line.replace(/^Command failed:.*/, "").trim())
            .filter(Boolean);

          cleanedError.forEach(line => {
            newOutputLogs.push({
              type: "error",
              message: line,
              timestamp: new Date().toLocaleTimeString()
            });
          });
        } else {
          // No errors, show normal stdout and MIPS output
          if (data.stdout)
            newOutputLogs.push({
              type: "log",
              message: data.stdout,
              timestamp: new Date().toLocaleTimeString()
            });
          if (data.mips)
            newMipsLogs.push({
              type: "info",
              message: data.mips,
              timestamp: new Date().toLocaleTimeString()
            });
        }

        setOutputLogs(newOutputLogs);
        setMipsLogs(newMipsLogs);
      })
      .catch(err => {
        setOutputLogs([{
          type: "error",
          message: `Server Error: ${err.message}`,
          timestamp: new Date().toLocaleTimeString()
        }]);
        setMipsLogs([]);
      });
  };

  // JavaScript execution (optional, not used for Py++)
  const runJavaScript = useCallback(() => {
    const originalLog = console.log;
    const originalError = console.error;
    const originalWarn = console.warn;

    let output = [];

    console.log = (...args) => output.push({ 
      type: 'log', 
      message: args.join(" "),
      timestamp: new Date().toLocaleTimeString()
    });
    console.error = (...args) => output.push({ 
      type: 'error', 
      message: args.join(" "),
      timestamp: new Date().toLocaleTimeString()
    });
    console.warn = (...args) => output.push({ 
      type: 'warn', 
      message: args.join(" "),
      timestamp: new Date().toLocaleTimeString()
    });

    try {
      const userCode = new Function(code);
      const startTime = performance.now();
      userCode();
      const endTime = performance.now();
      const executionTime = (endTime - startTime).toFixed(2);

      output.push({
        type: 'info',
        message: `✓ JavaScript execution completed in ${executionTime}ms`,
        timestamp: new Date().toLocaleTimeString()
      });

      setOutputLogs(output);
    } catch (err) {
      output.push({ 
        type: 'error', 
        message: `JavaScript Error: ${err.message}`,
        timestamp: new Date().toLocaleTimeString()
      });
      setOutputLogs(output);
    } finally {
      console.log = originalLog;
      console.error = originalError;
      console.warn = originalWarn;
    }
  }, [code]);

  const runCode = () => {
    if (language === "javascript") {
      runJavaScript();
    } else if (language === "pypp") {
      saveAndRunParser();
    }
  };

  const clearConsole = () => {
    setOutputLogs([]);
    setMipsLogs([]);
  };

  const handleKeyDown = useCallback((e) => {
    if ((e.ctrlKey || e.metaKey) && e.key === 'Enter') {
      e.preventDefault();
      runCode();
    }
  }, [runCode]);

  React.useEffect(() => {
    window.addEventListener('keydown', handleKeyDown);
    return () => window.removeEventListener('keydown', handleKeyDown);
  }, [handleKeyDown]);

  return (
    <div className="app-container" style={{
      backgroundColor: '#0a0a0a',
      minHeight: '100vh',
      display: 'flex',
      flexDirection: 'column'
    }}>
      <Header 
        runCode={runCode}
      />

      <main style={{
        flex: 1,
        display: 'flex',
        flexDirection: 'column',
        padding: '20px',
        overflow: 'hidden',
        gap: '20px'
      }}>
        <div style={{
          flex: 1,
          display: 'flex',
          flexDirection: 'column',
          backgroundColor: '#1a1a1a',
          borderRadius: '8px',
          border: '1px solid #333',
          overflow: 'hidden'
        }}>
          <div style={{
            padding: '10px 15px',
            backgroundColor: '#111',
            borderBottom: '1px solid #333',
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between'
          }}>
            <span style={{
              fontFamily: "'JetBrains Mono', monospace",
              fontWeight: '500',
              color: '#e0e0e0',
              fontSize: '14px'
            }}>
              script.pypp
            </span>
          </div>
          <Editor 
            code={code} 
            setCode={setCode}
            fontSize={14}
            language={language}
          />
        </div>

        <div style={{
          flex: '0 0 300px',
          display: 'flex',
          flexDirection: 'row',
          gap: '10px',
          overflow: 'hidden'
        }}>
          <Console 
            logs={outputLogs} 
            title="Output"
          />
          <Console 
            logs={mipsLogs} 
            title="MIPS64"
          />
        </div>
      </main>

      <footer style={{
        padding: '10px 20px',
        textAlign: 'center',
        backgroundColor: '#111',
        borderTop: '1px solid #333',
        color: '#888',
        fontSize: '12px'
      }}>
        <div>
          Py++ IDE v1.0 • Lines: {code.split('\n').length} • Characters: {code.length}
        </div>
      </footer>
    </div>
  );
}

export default App;
