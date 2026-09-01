"use strict";
var __createBinding = (this && this.__createBinding) || (Object.create ? (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    var desc = Object.getOwnPropertyDescriptor(m, k);
    if (!desc || ("get" in desc ? !m.__esModule : desc.writable || desc.configurable)) {
      desc = { enumerable: true, get: function() { return m[k]; } };
    }
    Object.defineProperty(o, k2, desc);
}) : (function(o, m, k, k2) {
    if (k2 === undefined) k2 = k;
    o[k2] = m[k];
}));
var __setModuleDefault = (this && this.__setModuleDefault) || (Object.create ? (function(o, v) {
    Object.defineProperty(o, "default", { enumerable: true, value: v });
}) : function(o, v) {
    o["default"] = v;
});
var __importStar = (this && this.__importStar) || (function () {
    var ownKeys = function(o) {
        ownKeys = Object.getOwnPropertyNames || function (o) {
            var ar = [];
            for (var k in o) if (Object.prototype.hasOwnProperty.call(o, k)) ar[ar.length] = k;
            return ar;
        };
        return ownKeys(o);
    };
    return function (mod) {
        if (mod && mod.__esModule) return mod;
        var result = {};
        if (mod != null) for (var k = ownKeys(mod), i = 0; i < k.length; i++) if (k[i] !== "default") __createBinding(result, mod, k[i]);
        __setModuleDefault(result, mod);
        return result;
    };
})();
var __importDefault = (this && this.__importDefault) || function (mod) {
    return (mod && mod.__esModule) ? mod : { "default": mod };
};
Object.defineProperty(exports, "__esModule", { value: true });
exports.runCommand = runCommand;
const chalk_1 = __importDefault(require("chalk"));
const fs = __importStar(require("fs-extra"));
const path = __importStar(require("path"));
const child_process_1 = require("child_process");
const util_1 = require("util");
const execAsync = (0, util_1.promisify)(child_process_1.exec);
async function runCommand(file, options) {
    console.log(chalk_1.default.blue(`🚀 Running ${file}...`));
    try {
        // Check if file exists
        const filePath = path.resolve(file);
        if (!fs.existsSync(filePath)) {
            console.log(chalk_1.default.red(`✗ File not found: ${file}`));
            return;
        }
        // Get file extension
        const ext = path.extname(filePath);
        console.log(chalk_1.default.gray(`File type: ${ext}`));
        // Check if it's a compiled file (.ko) or source file (.ki, etc.)
        if (ext === '.ko') {
            // Direct execution with C++ runtime
            await runWithRuntime(filePath, options.debug || false);
        }
        else if (['.ki', '.dd', '.cofog', '.luna', '.ui', '.gui', '.lex', '.yu'].includes(ext)) {
            // Need to compile first, then run
            console.log(chalk_1.default.gray('Source file detected, compiling first...'));
            await compileAndRun(filePath, options.debug || false);
        }
        else {
            console.log(chalk_1.default.red(`✗ Unsupported file type: ${ext}`));
            console.log(chalk_1.default.gray('Supported types: .ki, .ko, .dd, .cofog, .luna, .ui, .gui, .lex, .yu'));
        }
    }
    catch (error) {
        console.log(chalk_1.default.red('Execution failed:'), error);
    }
}
async function runWithRuntime(filePath, debug) {
    // Path to C++ runtime executable
    const runtimePath = path.join(__dirname, '../../../runtime_cpp/build/Release/inoto_runtime.exe');
    // Check if runtime exists
    if (!fs.existsSync(runtimePath)) {
        console.log(chalk_1.default.yellow('⚠ C++ runtime not found'));
        console.log(chalk_1.default.gray('Building runtime...'));
        const runtimeDir = path.join(__dirname, '../../../runtime_cpp');
        const buildDir = path.join(runtimeDir, 'build');
        try {
            await fs.ensureDir(buildDir);
            await execAsync('cmake .. -DCMAKE_BUILD_TYPE=Release', { cwd: buildDir });
            await execAsync('cmake --build . --config Release', { cwd: buildDir });
            console.log(chalk_1.default.green('✓ Runtime built successfully'));
        }
        catch (error) {
            console.log(chalk_1.default.red('✗ Failed to build runtime'), error);
            console.log(chalk_1.default.gray('Please manually build: cd runtime_cpp && mkdir build && cd build && cmake .. && cmake --build .'));
            return;
        }
    }
    try {
        // Execute with C++ runtime
        const debugFlag = debug ? '--debug' : '';
        const command = `"${runtimePath}" "${filePath}" ${debugFlag}`;
        console.log(chalk_1.default.gray('Executing with C++ runtime...'));
        const { stdout, stderr } = await execAsync(command);
        if (stdout) {
            console.log(stdout);
        }
        if (stderr) {
            console.log(chalk_1.default.yellow('Runtime output:'), stderr);
        }
        console.log(chalk_1.default.green('✓ Execution complete'));
    }
    catch (error) {
        console.log(chalk_1.default.red('Runtime execution failed'), error);
    }
}
async function compileAndRun(filePath, debug) {
    // Find Rust compiler
    const rustCompilerPath = path.join(__dirname, '../../../compiler_rust/target/release/inotoc');
    if (!fs.existsSync(rustCompilerPath)) {
        console.log(chalk_1.default.yellow('⚠ Rust compiler not found'));
        console.log(chalk_1.default.gray('Building compiler...'));
        const compilerDir = path.join(__dirname, '../../../compiler_rust');
        try {
            await execAsync('cargo build --release', { cwd: compilerDir });
            console.log(chalk_1.default.green('✓ Compiler built successfully'));
        }
        catch (error) {
            console.log(chalk_1.default.red('✗ Failed to build compiler'), error);
            console.log(chalk_1.default.gray('Please manually build: cd compiler_rust && cargo build --release'));
            return;
        }
    }
    try {
        // Compile the file
        const outputCpp = filePath.replace(/\.(ki|dd|cofog|luna|ui|gui|lex|yu)$/, '.cpp');
        const optimizeFlag = debug ? '--debug' : '--optimize';
        console.log(chalk_1.default.gray('Compiling with Rust compiler...'));
        await execAsync(`"${rustCompilerPath}" --input "${filePath}" --output "${outputCpp}" ${optimizeFlag}`);
        console.log(chalk_1.default.green('✓ Compilation successful'));
        // Now we would need to compile the C++ output and run it
        // For now, we'll indicate what needs to be done
        console.log(chalk_1.default.yellow('⚠ C++ compilation and execution requires further integration'));
        console.log(chalk_1.default.gray(`Generated C++ file: ${outputCpp}`));
        console.log(chalk_1.default.gray('To run: g++ -o temp.exe ' + outputCpp + ' && ./temp.exe'));
    }
    catch (error) {
        console.log(chalk_1.default.red('Compilation failed'), error);
    }
}
//# sourceMappingURL=run.js.map