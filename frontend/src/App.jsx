import React, { useState } from "react";

export default function App() {
  const [code, setCode] = useState("");
  const [output, setOutput] = useState("");
  const [loading, setLoading] = useState(false);

  const handleCompile = async () => {
    setLoading(true);
    try {
      const response = await fetch("http://localhost:5000/compile", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ code }),
      });

      const data = await response.json();
      setOutput(data.output || data.error || "No output");
    } catch (err) {
      setOutput("Error connecting to backend.");
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="min-h-screen bg-white flex flex-col items-center p-6 relative overflow-hidden">
      {/* Blurred Transparent Loader Overlay */}
      {loading && (
        <div className="absolute inset-0 z-20 backdrop-blur-sm bg-white/5 flex items-center justify-center">
          <div className="text-xl font-semibold text-green-700 animate-pulse">
            ⏳ Compiling your code...
          </div>
        </div>
      )}

      <h1 className="text-3xl font-bold text-green-700 mb-6 border-b-2 border-green-400 pb-2 z-10">
        Mini C Compiler
      </h1>

      <div className="w-full max-w-6xl flex flex-1 gap-6 mb-4 z-10">
        {/* Code Input Area */}
        <textarea
          className="flex-1 p-4 border-2 border-green-400 rounded-xl bg-green-50 focus:outline-none focus:ring-2 focus:ring-green-500 font-mono text-sm"
          placeholder="// Write your C code here..."
          value={code}
          onChange={(e) => setCode(e.target.value)}
        />

        {/* Output Panel */}
        <div className="flex-1 p-4 border-2 border-green-400 rounded-xl bg-green-50 overflow-auto">
          <h2 className="font-semibold text-green-700 mb-2">Output:</h2>
          <pre className="whitespace-pre-wrap text-sm text-gray-800">{output}</pre>
        </div>
      </div>

      {/* Compile Button */}
      <button
        onClick={handleCompile}
        className="bg-green-600 hover:bg-green-700 text-white font-semibold py-2 px-6 rounded-xl shadow-md transition duration-200 z-10"
      >
        Compile Code
      </button>
    </div>
  );
}
