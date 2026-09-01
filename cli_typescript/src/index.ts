#!/usr/bin/env node

import { Command } from 'commander';
import chalk from 'chalk';
import { setupCommand } from './commands/setup';
import { buildCommand } from './commands/build';
import { runCommand } from './commands/run';
import { scanCommand } from './commands/scan';
import { installCommand } from './commands/install';

const program = new Command();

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
  .action(setupCommand);

// Build command
program
  .command('build')
  .description('Build Inoto project')
  .option('--dev', 'Build for development (produces executable)')
  .option('--release', 'Build for release (produces .tific package)')
  .option('--output <path>', 'Output directory')
  .action(buildCommand);

// Run command
program
  .command('run')
  .description('Run Inoto file')
  .argument('<file>', 'Inoto file to run (.ki, .ko, .dd, .cofog, .luna, .ui, .gui, .lex, .yu)')
  .option('--debug', 'Run in debug mode')
  .action(runCommand);

// Scan command
program
  .command('scan')
  .description('Network security scan')
  .option('-y', 'Auto-confirm')
  .option('--ports <ports>', 'Ports to scan')
  .option('--target <target>', 'Target host or localhost')
  .action(scanCommand);

// Install command
program
  .command('install')
  .description('Install Inoto packages')
  .argument('<package>', 'Package name or GitHub URL')
  .option('--global', 'Install globally')
  .action(installCommand);

// Config command
program
  .command('config')
  .description('Configure Inoto project')
  .action(() => {
    console.log(chalk.yellow('Config command coming soon...'));
  });

// Init command
program
  .command('init')
  .description('Initialize new Inoto project')
  .argument('<name>', 'Project name')
  .action((name) => {
    console.log(chalk.yellow(`Init command for project "${name}" coming soon...`));
  });

program.parse();