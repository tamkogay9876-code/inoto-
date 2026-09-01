#!/usr/bin/env node

import { Command } from 'commander';
import chalk from 'chalk';
import * as fs from 'fs-extra';
import * as path from 'path';

const program = new Command();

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
    console.log(chalk.blue(`📦 mexp install ${packageName}`));
    
    // Reuse the install command logic from inoto CLI
    const { installCommand } = await import('./commands/install');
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
    console.log(chalk.blue(`🗑️  mexp uninstall ${packageName}`));
    
    const installDir = options.global 
      ? path.join(process.env.HOME || '', '.inoto', 'packages', packageName)
      : path.join(process.cwd(), 'libs', packageName);
    
    if (fs.existsSync(installDir)) {
      await fs.remove(installDir);
      console.log(chalk.green(`✓ Uninstalled ${packageName}`));
    } else {
      console.log(chalk.yellow(`⚠ Package ${packageName} not found`));
    }
  });

// List command
program
  .command('list')
  .description('List installed packages')
  .option('--global', 'List global packages')
  .action(async (options) => {
    console.log(chalk.blue('📋 Installed packages:'));
    
    const packagesDir = options.global 
      ? path.join(process.env.HOME || '', '.inoto', 'packages')
      : path.join(process.cwd(), 'libs');
    
    if (fs.existsSync(packagesDir)) {
      const packages = await fs.readdir(packagesDir);
      
      if (packages.length === 0) {
        console.log(chalk.gray('No packages installed'));
      } else {
        packages.forEach(pkg => {
          console.log(chalk.green(`  • ${pkg}`));
        });
      }
    } else {
      console.log(chalk.gray('No packages directory found'));
    }
  });

// Search command
program
  .command('search')
  .description('Search for packages')
  .argument('<query>', 'Search query')
  .action(async (query) => {
    console.log(chalk.blue(`🔍 Searching for "${query}"...`));
    console.log(chalk.yellow('⚠ Package search requires registry implementation'));
    console.log(chalk.gray('Available official packages:'));
    console.log(chalk.gray('  - desktop-framework'));
    console.log(chalk.gray('  - 3d-box-engine'));
    console.log(chalk.gray('  - cysal-framework'));
  });

// Update command
program
  .command('update')
  .description('Update packages')
  .argument('[package]', 'Package name (optional, updates all if not specified)')
  .action(async (packageName) => {
    if (packageName) {
      console.log(chalk.blue(`🔄 Updating ${packageName}...`));
      console.log(chalk.yellow('⚠ Package update requires registry implementation'));
    } else {
      console.log(chalk.blue('🔄 Updating all packages...'));
      console.log(chalk.yellow('⚠ Package update requires registry implementation'));
    }
  });

// Init command
program
  .command('init')
  .description('Initialize package.json for current project')
  .action(async () => {
    console.log(chalk.blue('📝 Initializing package.json...'));
    
    const packageJsonPath = path.join(process.cwd(), 'package.json');
    
    if (fs.existsSync(packageJsonPath)) {
      console.log(chalk.yellow('⚠ package.json already exists'));
    } else {
      const defaultPackageJson = {
        name: path.basename(process.cwd()),
        version: '1.0.0',
        description: 'Inoto project',
        main: 'src/core/main.ki',
        dependencies: {},
        devDependencies: {}
      };
      
      await fs.writeFile(packageJsonPath, JSON.stringify(defaultPackageJson, null, 2));
      console.log(chalk.green('✓ Created package.json'));
    }
  });

async function saveToPackageJson(packageName: string, isDev: boolean) {
  const packageJsonPath = path.join(process.cwd(), 'package.json');
  
  if (fs.existsSync(packageJsonPath)) {
    const packageJson = await fs.readJson(packageJsonPath);
    const targetKey = isDev ? 'devDependencies' : 'dependencies';
    
    if (!packageJson[targetKey]) {
      packageJson[targetKey] = {};
    }
    
    packageJson[targetKey][packageName] = '^1.0.0';
    await fs.writeFile(packageJsonPath, JSON.stringify(packageJson, null, 2));
    console.log(chalk.green(`✓ Saved ${packageName} to ${targetKey}`));
  } else {
    console.log(chalk.yellow('⚠ No package.json found. Run "mexp init" first'));
  }
}

program.parse();