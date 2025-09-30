import { readFile } from "node:fs/promises";

const source = /**@type { BufferSource } */(await readFile("./coro.wasm"));

/**
 * @param { number } ptr 
 */
function log(ptr) {
    // console.log(ptr, mem);
    const decoder = new TextDecoder();
    const cstr = mem.subarray(ptr, mem.indexOf(0, ptr));
    const str = decoder.decode(cstr);
    console.log(str);
}

const wasm = await WebAssembly.instantiate(source, { env: { log } });
const mem = new Uint8Array(/**@type { WebAssembly.Memory } */ (wasm.instance.exports.memory).buffer);
const entry = /**@type { () => void } */ (wasm.instance.exports.entry);

entry();

debugger;
