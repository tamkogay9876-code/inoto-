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
exports.setupCommand = setupCommand;
const chalk_1 = __importDefault(require("chalk"));
const fs = __importStar(require("fs-extra"));
const path = __importStar(require("path"));
const child_process_1 = require("child_process");
const util_1 = require("util");
const execAsync = (0, util_1.promisify)(child_process_1.exec);
async function setupCommand(options) {
    console.log(chalk_1.default.blue('🚀 Setting up Inoto development environment...'));
    try {
        // Check if Node.js is installed
        console.log(chalk_1.default.gray('Checking Node.js installation...'));
        try {
            await execAsync('node --version');
            console.log(chalk_1.default.green('✓ Node.js is installed'));
        }
        catch (error) {
            console.log(chalk_1.default.red('✗ Node.js is not installed. Please install Node.js 17+ first.'));
            return;
        }
        // Check if Rust is installed (for compiler)
        console.log(chalk_1.default.gray('Checking Rust installation...'));
        try {
            await execAsync('rustc --version');
            console.log(chalk_1.default.green('✓ Rust is installed'));
        }
        catch (error) {
            console.log(chalk_1.default.yellow('⚠ Rust is not installed. Installing Rust...'));
            console.log(chalk_1.default.gray('Please run: curl --proto "=https" --tlsv1.2 -sSf https://sh.rustup.rs | sh'));
        }
        // Check if C++ compiler is available
        console.log(chalk_1.default.gray('Checking C++ compiler...'));
        try {
            await execAsync('g++ --version');
            console.log(chalk_1.default.green('✓ GCC is installed'));
        }
        catch (error) {
            try {
                await execAsync('clang++ --version');
                console.log(chalk_1.default.green('✓ Clang is installed'));
            }
            catch (clangError) {
                console.log(chalk_1.default.yellow('⚠ C++ compiler not found. Please install GCC or Clang'));
            }
        }
        // Setup bash environment if requested
        if (options.bash) {
            console.log(chalk_1.default.gray('Setting up bash environment...'));
            const bashrcPath = path.join(process.env.HOME || '', '.bashrc');
            if (fs.existsSync(bashrcPath)) {
                const bashrcContent = await fs.readFile(bashrcPath, 'utf-8');
                const inotoPath = 'export PATH="$PATH:/usr/local/bin/inoto"';
                if (!bashrcContent.includes(inotoPath)) {
                    await fs.appendFile(bashrcPath, `\n# Inoto CLI\n${inotoPath}\n`);
                    console.log(chalk_1.default.green('✓ Added Inoto to PATH in .bashrc'));
                }
                else {
                    console.log(chalk_1.default.yellow('⚠ Inoto already in PATH'));
                }
            }
        }
        // Build Rust compiler
        console.log(chalk_1.default.gray('Building Rust compiler...'));
        const compilerPath = path.join(__dirname, '../../../compiler_rust');
        if (fs.existsSync(compilerPath)) {
            try {
                await execAsync('cargo build --release', { cwd: compilerPath });
                console.log(chalk_1.default.green('✓ Rust compiler built successfully'));
            }
            catch (error) {
                console.log(chalk_1.default.yellow('⚠ Failed to build Rust compiler. Run: cd compiler_rust && cargo build --release'));
            }
        }
        else {
            console.log(chalk_1.default.yellow('⚠ Rust compiler directory not found'));
        }
        // Build C++ runtime
        console.log(chalk_1.default.gray('Building C++ runtime...'));
        const runtimePath = path.join(__dirname, '../../../runtime_cpp');
        if (fs.existsSync(runtimePath)) {
            try {
                const buildDir = path.join(runtimePath, 'build');
                await fs.ensureDir(buildDir);
                await execAsync('cmake .. -DCMAKE_BUILD_TYPE=Release', { cwd: buildDir });
                await execAsync('cmake --build . --config Release', { cwd: buildDir });
                console.log(chalk_1.default.green('✓ C++ runtime built successfully'));
            }
            catch (error) {
                console.log(chalk_1.default.yellow('⚠ Failed to build C++ runtime. Ensure CMake is installed'));
            }
        }
        else {
            console.log(chalk_1.default.yellow('⚠ C++ runtime directory not found'));
        }
        console.log(chalk_1.default.green.bold('✓ Inoto development environment setup complete!'));
        console.log(chalk_1.default.gray('You can now use: inoto build, inoto run, inoto scan'));
    }
    catch (error) {
        console.log(chalk_1.default.red('Setup failed:'), error);
    }
}
//# sourceMappingURL=setup.js.map