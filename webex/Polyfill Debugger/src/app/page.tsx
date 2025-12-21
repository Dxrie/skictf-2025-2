'use client';

import { useState } from 'react';

export default function ActionDebugger() {
  const [status, setStatus] = useState('Idle');
  const [response, setResponse] = useState('');
  
  const [actionId, setActionId] = useState('x');
  const [payloadChunks, setPayloadChunks] = useState(JSON.stringify({}, null, 2));

  const handleExploit = async () => {
    setStatus('Sending...');
    setResponse('');

    try {
      const chunks = JSON.parse(payloadChunks);
      const formData = new FormData();

      Object.entries(chunks).forEach(([key, value]) => {
        const content = typeof value === 'string' ? value : JSON.stringify(value);
        formData.append(key, content);
      });

      const res = await fetch('/api/action-handler', {
        method: 'POST',
        headers: {
          'Next-Action': actionId,
        },
        body: formData,
      });

      const text = await res.text();
      setResponse(`Status: ${res.status}\n\nResponse Body:\n${text}`);
      setStatus('Done');

    } catch (err: any) {
      setResponse(`Error: ${err.message}`);
      setStatus('Error');
    }
  };

  return (
    <div className="min-h-screen text-green-400 p-8 font-mono">
      <div className="max-w-4xl mx-auto border border-green-800 p-6 rounded bg-gray-900">
        <h1 className="text-2xl font-bold mb-2 border-b border-green-800 pb-2">
          RSC Polyfill Debugger (v0.1-alpha)
        </h1>
        <p className="text-sm text-gray-400 mb-6">
          WARNING: This tool directly hydrates server state. Use for debugging rehydration mismatches only.
        </p>

        <div className="grid gap-6">
          <div>
            <label className="block text-xs uppercase mb-1 text-gray-500">Target Action ID (Header)</label>
            <input 
              type="text" 
              value={actionId}
              onChange={(e) => setActionId(e.target.value)}
              className="w-full bg-black border border-green-700 p-2 text-sm focus:outline-none focus:border-green-500"
            />
          </div>

          <div>
            <label className="block text-xs uppercase mb-1 text-gray-500">
              Serialized Flight Chunks (JSON)
            </label>
            <textarea
              value={payloadChunks}
              onChange={(e) => setPayloadChunks(e.target.value)}
              rows={16}
              className="w-full bg-black border border-green-700 p-2 text-sm font-mono focus:outline-none focus:border-green-500"
            />
          </div>

          <button
            onClick={handleExploit}
            disabled={status === 'Sending...'}
            className="bg-green-700 hover:bg-green-600 text-black font-bold py-3 px-6 rounded transition-colors uppercase tracking-widest"
          >
            {status === 'Sending...' ? 'Hydrating...' : 'Hydrate State'}
          </button>

          <div className="mt-4">
            <label className="block text-xs uppercase mb-1 text-gray-500">Server Response / Stdout</label>
            <div className="bg-black border border-gray-700 p-4 h-64 overflow-auto whitespace-pre-wrap text-xs text-gray-300">
              {response || "// Waiting for server response..."}
            </div>
          </div>
        </div>
      </div>
    </div>
  );
}