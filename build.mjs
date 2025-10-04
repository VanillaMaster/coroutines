// import flags from "./flags.json" with { type: "json" };

const precompile_flags = [
    "--target=wasm32",
    "-std=c++20",
    "-fnew-alignment=8",
    "-nostdlib",
    "-nostdlib++",
    "-nostdinc",
    "-nostdinc++",
    "-ffreestanding",
    "-isystem./include/libcxx",
    "-isystem./include/libc",
    "-I./src"
];

const compile_flags = [
    "--target=wasm32",
    "-std=c++20",
    "-fnew-alignment=8",
    "-nostdlib",
    "-nostdlib++",
    "-nostdinc",
    "-nostdinc++",
    "-ffreestanding",
    "-isystem./include/libcxx",
    "-isystem./include/libc",
    "-I./src",
    "-O0",
    "-g",
    "-flto",
    "-fno-builtin",
    "-fno-exceptions",
    "-fno-rtti"
];

import { globSync as glob, writeFileSync as writeFile } from "node:fs";
import { fileURLToPath } from "node:url";
import { dirname, relative } from "node:path";
import { spawnSync as spawn } from "node:child_process"

const directory = dirname(fileURLToPath(import.meta.url));

/**@type { { directory: string; file: string; arguments: string[]; output: string; }[] } */
const commands = [];

for (const path of glob(`${directory}/src/**/*.{cppm,cpp}`)) {
    const file = relative(directory, path);
    const { stdout } = spawn("clang-scan-deps", ["-format=p1689", "--", "clang", ...precompile_flags, `--output=${file}.out`, "-xc++", file], { encoding: "utf-8" });
    /**@type { { rules: { provides: { "logical-name": string; }[]; requires?: { "logical-name": string; }[]; }[] } } */
    const { rules: [{ provides = [], requires = [] }] } = JSON.parse(stdout);

    for (const { "logical-name": lname } of provides) {
        const pname = `.build/${lname.replace(":", "-")}.pcm`;
        commands.push({
            directory,
            file,
            output: pname,
            arguments: ["clang", ...precompile_flags, "--precompile", `--output=${pname}`, "-xc++", file]
        });
    }
    
    const cname = `.build/${file}.o`;
    commands.push({
        directory,
        file,
        output: cname,
        arguments: ["clang", ...compile_flags, "--compile", `--output=${cname}.o`, "-xc++", file]
    });



    // for (const { "logical-name": lname } of requires) {
        
    // }

    // commands.push({
    //     directory,
    //     file: file,
    //     arguments: ["clang", ...flags, "--precompile", `-output=.build/${file}.pcm`, "-xc++", file]
    // });
}

// for (const path of glob(`${directory}/src/**/*.cpp`)) {
//     const file = relative(directory, path);
//     commands.push({
//         directory,
//         file: file,
//         arguments: ["clang", ...flags, "-c", `-output=.build/${file}.o`, "-xc++", file]
//     });
// }

// const { stdout } = spawn("clang-scan-deps", ["--", JSON.stringify(commands)], { encoding: "utf-8" })

// console.log(JSON.stringify(commands, null, 2));

writeFile("compile_commands.json", JSON.stringify(commands, null, 2));