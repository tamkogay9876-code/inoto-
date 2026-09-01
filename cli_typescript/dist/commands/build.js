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
exports.buildCommand = buildCommand;
const chalk_1 = __importDefault(require("chalk"));
const fs = __importStar(require("fs-extra"));
const path = __importStar(require("path"));
const child_process_1 = require("child_process");
const util_1 = require("util");
const execAsync = (0, util_1.promisify)(child_process_1.exec);
async function buildCommand(options) {
    console.log(chalk_1.default.blue('🔨 Building Inoto project...'));
    try {
        // Check if inoto.tific exists
        const projectRoot = process.cwd();
        const tinoFile = path.join(projectRoot, 'inoto.tific');
        if (!fs.existsSync(tinoFile)) {
            console.log(chalk_1.default.yellow('⚠ No inoto.tific file found in current directory'));
            console.log(chalk_1.default.gray('Creating default inoto.tific...'));
            await createDefaultTificFile(tinoFile);
        }
        // Parse inoto.tific to get build configuration
        const tinoConfig = await parseTificFile(tinoFile);
        console.log(chalk_1.default.gray('Project configuration loaded'));
        // Determine output directory
        const outputDir = options.output || path.join(projectRoot, 'dist');
        await fs.ensureDir(outputDir);
        // Find all Inoto source files
        const srcDir = path.join(projectRoot, 'src');
        if (!fs.existsSync(srcDir)) {
            console.log(chalk_1.default.yellow('⚠ No src directory found'));
            return;
        }
        const sourceFiles = await findInotoFiles(srcDir);
        console.log(chalk_1.default.gray(`Found ${sourceFiles.length} Inoto source files`));
        // Compile each source file using Rust compiler
        const rustCompilerPath = path.join(__dirname, '../../../compiler_rust/target/release/inotoc');
        for (const sourceFile of sourceFiles) {
            console.log(chalk_1.default.gray(`Compiling ${path.basename(sourceFile)}...`));
            const relativePath = path.relative(srcDir, sourceFile);
            const outputFile = path.join(outputDir, relativePath.replace(/\.(ki|ko|dd|cofog|luna|ui|gui|lex|yu)$/, '.cpp'));
            try {
                // Ensure output directory exists
                await fs.ensureDir(path.dirname(outputFile));
                // Call Rust compiler
                if (fs.existsSync(rustCompilerPath)) {
                    await execAsync(`"${rustCompilerPath}" --input "${sourceFile}" --output "${outputFile}" --optimize`);
                    console.log(chalk_1.default.green(`✓ Compiled ${path.basename(sourceFile)}`));
                }
                else {
                    console.log(chalk_1.default.yellow(`⚠ Rust compiler not found at ${rustCompilerPath}`));
                    console.log(chalk_1.default.gray('Run: cd compiler_rust && cargo build --release'));
                }
            }
            catch (error) {
                console.log(chalk_1.default.red(`✗ Failed to compile ${path.basename(sourceFile)}`), error);
            }
        }
        if (options.dev) {
            console.log(chalk_1.default.blue('🔨 Building executable for development...'));
            // Build C++ runtime with compiled sources
            await buildExecutable(outputDir, projectRoot);
        }
        if (options.release) {
            console.log(chalk_1.default.blue('📦 Creating .tific package for release...'));
            await createTificPackage(outputDir, projectRoot, tinoConfig);
        }
        console.log(chalk_1.default.green.bold('✓ Build complete!'));
    }
    catch (error) {
        console.log(chalk_1.default.red('Build failed:'), error);
    }
}
async function createDefaultTificFile(filePath) {
    const defaultContent = `{
  "name": "inoto-project",
  "version": "1.0.0",
  "description": "Inoto project",
  "main": "src/core/main.ki",
  "dependencies": {},
  "build": {
    "target": "native",
    "optimization": "release"
  }
}`;
    await fs.writeFile(filePath, defaultContent);
}
async function parseTificFile(filePath) {
    const content = await fs.readFile(filePath, 'utf-8');
    try {
        return JSON.parse(content);
    }
    catch (error) {
        console.log(chalk_1.default.yellow('⚠ Failed to parse inoto.tific, using defaults'));
        return {};
    }
}
async function findInotoFiles(dir) {
    const files = [];
    const extensions = ['.ki', '.ko', '.dd', '.cofog', '.luna', '.ui', '.gui', '.lex', '.yu'];
    const items = await fs.readdir(dir, { withFileTypes: true });
    for (const item of items) {
        const fullPath = path.join(dir, item.name);
        if (item.isDirectory()) {
            files.push(...await findInotoFiles(fullPath));
        }
        else if (extensions.some(ext => item.name.endsWith(ext))) {
            files.push(fullPath);
        }
    }
    return files;
}
async function buildExecutable(outputDir, projectRoot) {
    const runtimePath = path.join(__dirname, '../../../runtime_cpp');
    const buildDir = path.join(runtimePath, 'build');
    try {
        // Link compiled C++ files with runtime
        const cppFiles = await findCppFiles(outputDir);
        if (cppFiles.length > 0) {
            console.log(chalk_1.default.gray(`Linking ${cppFiles.length} C++ files with runtime...`));
            // This would typically use CMake or direct compilation
            // For now, we'll just indicate what needs to be done
            console.log(chalk_1.default.yellow('⚠ Executable building requires C++ compiler integration'));
            console.log(chalk_1.default.gray('Run: g++ -o output.exe ' + cppFiles.join(' ') + ' -I' + runtimePath));
        }
    }
    catch (error) {
        console.log(chalk_1.default.yellow('⚠ Failed to build executable'), error);
    }
}
async function findCppFiles(dir) {
    const files = [];
    const items = await fs.readdir(dir, { withFileTypes: true });
    for (const item of items) {
        const fullPath = path.join(dir, item.name);
        if (item.isDirectory()) {
            files.push(...await findCppFiles(fullPath));
        }
        else if (item.name.endsWith('.cpp')) {
            files.push(fullPath);
        }
    }
    return files;
}
async function createTificPackage(outputDir, projectRoot, config) {
    const packageName = config.name || 'inoto-package';
    const version = config.version || '1.0.0';
    const packageFile = path.join(projectRoot, `${packageName}-${version}.tific`);
    console.log(chalk_1.default.gray(`Creating package: ${packageFile}`));
    // Create a simple package (in real implementation, this would be a proper archive)
    const packageContent = {
        name: packageName,
        version: version,
        files: await findInotoFiles(path.join(projectRoot, 'src')),
        build: 'release',
        timestamp: new Date().toISOString()
    };
    await fs.writeFile(packageFile, JSON.stringify(packageContent, null, 2));
    console.log(chalk_1.default.green(`✓ Created package: ${packageFile}`));
}
//# sourceMappingURL=build.js.map