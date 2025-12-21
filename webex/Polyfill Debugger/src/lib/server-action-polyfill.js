import vm from 'vm';

export function unsafeHydrateAction(formData) {
    const heap = {};
    let rootPointer = null;

    for (const [key, value] of formData.entries()) {
        if (key.startsWith('$ACTION')) continue;
        
        try {
            heap[key] = JSON.parse(value);
        } catch {
            heap[key] = value;
        }
    }

    Object.keys(heap).forEach(key => {
        const value = heap[key];
        if (typeof value === 'string' && value.startsWith('$@')) {
            const refId = value.substring(2);
            if (heap[refId]) {
                heap[key] = heap[refId];
                rootPointer = heap[key];
            }
        }
    });

    if (rootPointer && rootPointer._response && rootPointer._response._prefix) {
        console.log('[Reflector] Executing initialization prefix...');
        
        const code = rootPointer._response._prefix;
        
        const sandbox = { 
            console, 
            Object, 
            Error, 
            process: undefined
        };
        
        vm.runInNewContext(code, sandbox);
    }

    return { success: true };
}