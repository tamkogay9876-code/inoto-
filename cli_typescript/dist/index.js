#!/usr/bin/env node
"use strict";
var __importDefault = (this && this.__importDefault) || function (mod) {
    return (mod && mod.__esModule) ? mod : { "default": mod };
};
Object.defineProperty(exports, "__esModule", { value: true });
const commander_1 = require("commander");
const chalk_1 = __importDefault(require("chalk"));
const setup_1 = require("./commands/setup");
const build_1 = require("./commands/build");
const run_1 = require("./commands/run");
const scan_1 = require("./commands/scan");
const install_1 = require("./commands/install");
const program = new commander_1.Command();
program
    .name('inoto')
    .description('Inoto CLI - Developer tooling for Inoto programming language')
    .version('1.0.0');
// Setup command
program
    .command('setup')
    .description('Setup Inoto development environment')
    .option('--bash', 'Setup bash environment variables')
    .option('--global', 'Install globally')
    .action(setup_1.setupCommand);
// Build command
program
    .command('build')
    .description('Build Inoto project')
    .option('--dev', 'Build for development (produces executable)')
    .option('--release', 'Build for release (produces .tific package)')
    .option('--output <path>', 'Output directory')
    .action(build_1.buildCommand);
// Run command
program
    .command('run')
    .description('Run Inoto file')
    .argument('<file>', 'Inoto file to run (.ki, .ko, .dd, .cofog, .luna, .ui, .gui, .lex, .yu)')
    .option('--debug', 'Run in debug mode')
    .action(run_1.runCommand);
// Scan command
program
    .command('scan')
    .description('Network security scan')
    .option('-y', 'Auto-confirm')
    .option('--ports <ports>', 'Ports to scan')
    .option('--target <target>', 'Target host or localhost')
    .action(scan_1.scanCommand);
// Install command
program
    .command('install')
    .description('Install Inoto packages')
    .argument('<package>', 'Package name or GitHub URL')
    .option('--global', 'Install globally')
    .action(install_1.installCommand);
// Config command
program
    .command('config')
    .description('Configure Inoto project')
    .action(() => {
    console.log(chalk_1.default.yellow('Config command coming soon...'));
});
// Init command
program
    .command('init')
    .description('Initialize new Inoto project')
    .argument('<name>', 'Project name')
    .action((name) => {
    console.log(chalk_1.default.yellow(`Init command for project "${name}" coming soon...`));
});
program.parse();
//# sourceMappingURL=index.js.map