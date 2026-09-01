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
exports.installCommand = installCommand;
const chalk_1 = __importDefault(require("chalk"));
const fs = __importStar(require("fs-extra"));
const path = __importStar(require("path"));
const child_process_1 = require("child_process");
const util_1 = require("util");
const execAsync = (0, util_1.promisify)(child_process_1.exec);
async function installCommand(packageName, options) {
    console.log(chalk_1.default.blue(`📦 Installing ${packageName}...`));
    try {
        // Check if it's a GitHub URL
        if (packageName.startsWith('https://') || packageName.startsWith('http://')) {
            console.log(chalk_1.default.gray('GitHub URL detected, cloning repository...'));
            await installFromGitHub(packageName, options.global || false);
        }
        else {
            // Assume it's a package name from registry
            console.log(chalk_1.default.gray('Package name detected, installing from registry...'));
            await installFromRegistry(packageName, options.global || false);
        }
    }
    catch (error) {
        console.log(chalk_1.default.red('Installation failed:'), error);
    }
}
async function installFromGitHub(url, global) {
    try {
        // Extract repo name from URL
        const repoName = url.split('/').pop()?.replace('.git', '') || 'package';
        // Determine installation directory
        const installDir = global
            ? path.join(process.env.HOME || '', '.inoto', 'packages', repoName)
            : path.join(process.cwd(), 'libs', repoName);
        await fs.ensureDir(installDir);
        console.log(chalk_1.default.gray(`Cloning to: ${installDir}`));
        // Clone the repository
        await execAsync(`git clone "${url}" "${installDir}"`);
        console.log(chalk_1.default.green(`✓ Cloned ${repoName}`));
        // Check if it's an Inoto package and build if needed
        const tinoFile = path.join(installDir, 'inoto.tific');
        if (fs.existsSync(tinoFile)) {
            console.log(chalk_1.default.gray('Inoto package detected, building...'));
            // This would trigger the build process
            console.log(chalk_1.default.yellow('⚠ Package building requires build integration'));
        }
        console.log(chalk_1.default.green.bold(`✓ Successfully installed ${repoName}`));
    }
    catch (error) {
        console.log(chalk_1.default.red('GitHub installation failed'), error);
        console.log(chalk_1.default.gray('Ensure git is installed and you have network access'));
    }
}
async function installFromRegistry(packageName, global) {
    // For now, we'll simulate a package registry
    // In a real implementation, this would query a package registry API
    console.log(chalk_1.default.yellow('⚠ Package registry not yet implemented'));
    console.log(chalk_1.default.gray('Available official packages:'));
    console.log(chalk_1.default.gray('  - desktop-framework'));
    console.log(chalk_1.default.gray('  - 3d-box-engine'));
    console.log(chalk_1.default.gray('  - cysal-framework'));
    // Check if it's an official package
    const officialPackages = ['desktop-framework', '3d-box-engine', 'cysal-framework'];
    if (officialPackages.includes(packageName)) {
        console.log(chalk_1.default.gray(`Official package "${packageName}" detected`));
        console.log(chalk_1.default.yellow('⚠ Official packages will be available when registry is implemented'));
        // For now, we could create a placeholder
        const installDir = global
            ? path.join(process.env.HOME || '', '.inoto', 'packages', packageName)
            : path.join(process.cwd(), 'libs', packageName);
        await fs.ensureDir(installDir);
        await fs.writeFile(path.join(installDir, 'package.json'), JSON.stringify({
            name: packageName,
            version: '1.0.0',
            status: 'placeholder',
            message: 'Registry implementation pending'
        }, null, 2));
        console.log(chalk_1.default.green(`✓ Created placeholder for ${packageName}`));
    }
    else {
        console.log(chalk_1.default.red(`✗ Package "${packageName}" not found in registry`));
        console.log(chalk_1.default.gray('Try installing from GitHub: inoto install https://github.com/user/repo'));
    }
}
//# sourceMappingURL=install.js.map