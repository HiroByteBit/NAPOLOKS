import React, { useEffect, useRef } from "react";
import { basicSetup } from "codemirror";
import { EditorView, keymap } from "@codemirror/view";
import { EditorState } from "@codemirror/state";
import { javascript } from "@codemirror/lang-javascript";
import { defaultKeymap, indentWithTab } from "@codemirror/commands";

const Editor = ({ code, setCode, fontSize, language }) => {
  const editorRef = useRef(null);
  const viewRef = useRef(null);

  useEffect(() => {
    if (!editorRef.current) return;

    if (viewRef.current) {
      viewRef.current.destroy();
    }

    const theme = EditorView.theme({
      "&": {
        fontSize: `${fontSize}px`,
        fontFamily: "'JetBrains Mono', monospace",
        height: "100%",
        backgroundColor: "#1a1a1a",
        color: "#e0e0e0",
      },
      ".cm-content": {
        paddingTop: "20px",
        paddingBottom: "20px",
        caretColor: "#ff6b6b",
      },
      ".cm-gutters": {
        backgroundColor: "#111",
        color: "#666",
        borderRight: "1px solid #333",
      },
      ".cm-activeLine": {
        backgroundColor: "#222",
      },
      ".cm-activeLineGutter": {
        backgroundColor: "#222",
        color: "#fff",
      },
      "&.cm-focused .cm-cursor": {
        borderLeftColor: "#ff6b6b",
      },
      "&.cm-focused .cm-selectionBackground, .cm-selectionBackground": {
        backgroundColor: "#ff6b6b40",
      },
    });

    const extensions = language === 'javascript' 
      ? [javascript()] 
      : [basicSetup];

    const state = EditorState.create({
      doc: code,
      extensions: [
        ...extensions,
        theme,
        keymap.of([...defaultKeymap, indentWithTab]),
        EditorView.updateListener.of((update) => {
          if (update.docChanged) {
            const newCode = update.state.doc.toString();
            setCode(newCode);
          }
        }),
      ],
    });

    viewRef.current = new EditorView({
      state,
      parent: editorRef.current,
    });

    return () => {
      if (viewRef.current) {
        viewRef.current.destroy();
      }
    };
  }, [fontSize, setCode, language]);

  useEffect(() => {
    if (viewRef.current) {
      const currentValue = viewRef.current.state.doc.toString();
      if (currentValue !== code) {
        viewRef.current.dispatch({
          changes: {
            from: 0,
            to: currentValue.length,
            insert: code,
          },
        });
      }
    }
  }, [code]);

  return (
    <div 
      ref={editorRef} 
      style={{ 
        flex: 1, 
        overflow: 'hidden'
      }} 
    />
  );
};

export default Editor;