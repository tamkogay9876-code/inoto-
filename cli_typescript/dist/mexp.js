#!/usr/bin/env node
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
const commander_1 = require("commander");
const chalk_1 = __importDefault(require("chalk"));
const fs = __importStar(require("fs-extra"));
const path = __importStar(require("path"));
const program = new commander_1.Command();
program
    .name('mexp')
    .description('Inoto Package Manager - Manage Inoto packages and dependencies')
    .version('1.0.0');
// Install command
program
    .command('install')
    .description('Install package')
    .argument('<package>', 'Package name or GitHub URL')
    .option('--save', 'Save to dependencies')
    .option('--save-dev', 'Save to dev dependencies')
    .option('--global', 'Install globally')
    .action(async (packageName, options) => {
    console.log(chalk_1.default.blue(`📦 mexp install ${packageName}`));
    // Reuse the install command logic from inoto CLI
    const { installCommand } = await Promise.resolve().then(() => __importStar(require('./commands/install')));
    await installCommand(packageName, { global: options.global });
    if (options.save || options.saveDev) {
        await saveToPackageJson(packageName, options.saveDev);
    }
});
// Uninstall command
program
    .command('uninstall')
    .description('Uninstall package')
    .argument('<package>', 'Package name')
    .option('--global', 'Uninstall globally')
    .action(async (packageName, options) => {
    console.log(chalk_1.default.blue(`🗑️  mexp uninstall ${packageName}`));
    const installDir = options.global
        ? path.join(process.env.HOME || '', '.inoto', 'packages', packageName)
        : path.join(process.cwd(), 'libs', packageName);
    if (fs.existsSync(installDir)) {
        await fs.remove(installDir);
        console.log(chalk_1.default.green(`✓ Uninstalled ${packageName}`));
    }
    else {
        console.log(chalk_1.default.yellow(`⚠ Package ${packageName} not found`));
    }
});
// List command
program
    .command('list')
    .description('List installed packages')
    .option('--global', 'List global packages')
    .action(async (options) => {
    console.log(chalk_1.default.blue('📋 Installed packages:'));
    const packagesDir = options.global
        ? path.join(process.env.HOME || '', '.inoto', 'packages')
        : path.join(process.cwd(), 'libs');
    if (fs.existsSync(packagesDir)) {
        const packages = await fs.readdir(packagesDir);
        if (packages.length === 0) {
            console.log(chalk_1.default.gray('No packages installed'));
        }
        else {
            packages.forEach(pkg => {
                console.log(chalk_1.default.green(`  • ${pkg}`));
            });
        }
    }
    else {
        console.log(chalk_1.default.gray('No packages directory found'));
    }
});
// Search command
program
    .command('search')
    .description('Search for packages')
    .argument('<query>', 'Search query')
    .action(async (query) => {
    console.log(chalk_1.default.blue(`🔍 Searching for "${query}"...`));
    console.log(chalk_1.default.yellow('⚠ Package search requires registry implementation'));
    console.log(chalk_1.default.gray('Available official packages:'));
    console.log(chalk_1.default.gray('  - desktop-framework'));
    console.log(chalk_1.default.gray('  - 3d-box-engine'));
    console.log(chalk_1.default.gray('  - cysal-framework'));
});
// Update command
program
    .command('update')
    .description('Update packages')
    .argument('[package]', 'Package name (optional, updates all if not specified)')
    .action(async (packageName) => {
    if (packageName) {
        console.log(chalk_1.default.blue(`🔄 Updating ${packageName}...`));
        console.log(chalk_1.default.yellow('⚠ Package update requires registry implementation'));
    }
    else {
        console.log(chalk_1.default.blue('🔄 Updating all packages...'));
        console.log(chalk_1.default.yellow('⚠ Package update requires registry implementation'));
    }
});
// Init command
program
    .command('init')
    .description('Initialize package.json for current project')
    .action(async () => {
    console.log(chalk_1.default.blue('📝 Initializing package.json...'));
    const packageJsonPath = path.join(process.cwd(), 'package.json');
    if (fs.existsSync(packageJsonPath)) {
        console.log(chalk_1.default.yellow('⚠ package.json already exists'));
    }
    else {
        const defaultPackageJson = {
            name: path.basename(process.cwd()),
            version: '1.0.0',
            description: 'Inoto project',
            main: 'src/core/main.ki',
            dependencies: {},
            devDependencies: {}
        };
        await fs.writeFile(packageJsonPath, JSON.stringify(defaultPackageJson, null, 2));
        console.log(chalk_1.default.green('✓ Created package.json'));
    }
});
async function saveToPackageJson(packageName, isDev) {
    const packageJsonPath = path.join(process.cwd(), 'package.json');
    if (fs.existsSync(packageJsonPath)) {
        const packageJson = await fs.readJson(packageJsonPath);
        const targetKey = isDev ? 'devDependencies' : 'dependencies';
        if (!packageJson[targetKey]) {
            packageJson[targetKey] = {};
        }
        packageJson[targetKey][packageName] = '^1.0.0';
        await fs.writeFile(packageJsonPath, JSON.stringify(packageJson, null, 2));
        console.log(chalk_1.default.green(`✓ Saved ${packageName} to ${targetKey}`));
    }
    else {
        console.log(chalk_1.default.yellow('⚠ No package.json found. Run "mexp init" first'));
    }
}
program.parse();
//# sourceMappingURL=mexp.js.map