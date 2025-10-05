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
    "-I./src",
    "-fprebuilt-module-path=.build"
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
    "-fprebuilt-module-path=.build",
    "-O0",
    "-g",
    "-flto",
    "-fno-builtin",
    "-fno-exceptions",
    "-fno-rtti"
];

import { globSync as glob, writeFileSync as writeFile, createWriteStream } from "node:fs";
import { fileURLToPath } from "node:url";
import { dirname, relative } from "node:path";
import { spawnSync as spawn } from "node:child_process"
import assert from "node:assert";

const directory = dirname(fileURLToPath(import.meta.url));
const tab = "    ";

/**@type { { directory: string; file: string; arguments: string[]; output: string; }[] } */
const commands = [];

const ninja = createWriteStream(new URL("./build2.ninja", import.meta.url), { flags: "w" });

for (const path of glob(`${directory}/src/**/*.{cppm,cpp}`)) {
    const file = relative(directory, path);
    console.log(file);

    const { stdout } = spawn("clang-scan-deps", ["-format=p1689", "--", "clang", ...precompile_flags, `--output=${file}.out`, "-xc++", file], { encoding: "utf-8" });
    console.log(stdout);
    /**@type { { rules: { provides: { "logical-name": string; }[]; requires?: { "logical-name": string; }[]; }[] } } */
    const { rules: [{ provides = [], requires = [] }] } = JSON.parse(stdout);
    assert(provides.length <= 1);
    const deps = requires.map(({ "logical-name": lname }) => `.build/${lname.replace(":", "-")}.pcm`);

    if (provides.length > 0) {
        const [{ "logical-name": lname }] = provides;
        const pname = `.build/${lname.replace(":", "-")}.pcm`;
        commands.push({
            directory,
            file,
            output: pname,
            arguments: ["clang", ...precompile_flags, "--precompile", `--output=${pname}`, "-xc++", file]
        });

        const suffix = requires.length > 0 ? ` | ${deps.join(" ")}` : "";
        const build = `build ${pname}: compile ${file}${suffix}`;
        ninja.write(`${build}\n${tab}flags = $pcxx\n\n`);
        deps.unshift(pname);
    }

    const cname = `.build/${file}.o`;
    commands.push({
        directory,
        file,
        output: cname,
        arguments: ["clang", ...compile_flags, "--compile", `--output=${cname}.o`, "-xc++", file]
    });

    const suffix = requires.length > 0 ? ` | ${deps.join(" ")}` : "";
    const build = `build ${cname}: compile ${file}${suffix}`;
    ninja.write(`${build}\n${tab}flags = $pcxx\n\n`);
}

writeFile("compile_commands.json", JSON.stringify(commands, null, 2));

ninja.end();
