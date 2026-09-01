import chalk from 'chalk';
import * as fs from 'fs-extra';
import * as path from 'path';
import { exec } from 'child_process';
import { promisify } from 'util';

const execAsync = promisify(exec);

export async function setupCommand(options: { bash?: boolean; global?: boolean }) {
  console.log(chalk.blue('🚀 Setting up Inoto development environment...'));

  try {
    // Check if Node.js is installed
    console.log(chalk.gray('Checking Node.js installation...'));
    try {
      await execAsync('node --version');
      console.log(chalk.green('✓ Node.js is installed'));
    } catch (error) {
      console.log(chalk.red('✗ Node.js is not installed. Please install Node.js 17+ first.'));
      return;
    }

    // Check if Rust is installed (for compiler)
    console.log(chalk.gray('Checking Rust installation...'));
    try {
      await execAsync('rustc --version');
      console.log(chalk.green('✓ Rust is installed'));
    } catch (error) {
      console.log(chalk.yellow('⚠ Rust is not installed. Installing Rust...'));
      console.log(chalk.gray('Please run: curl --proto "=https" --tlsv1.2 -sSf https://sh.rustup.rs | sh'));
    }

    // Check if C++ compiler is available
    console.log(chalk.gray('Checking C++ compiler...'));
    try {
      await execAsync('g++ --version');
      console.log(chalk.green('✓ GCC is installed'));
    } catch (error) {
      try {
        await execAsync('clang++ --version');
        console.log(chalk.green('✓ Clang is installed'));
      } catch (clangError) {
        console.log(chalk.yellow('⚠ C++ compiler not found. Please install GCC or Clang'));
      }
    }

    // Setup bash environment if requested
    if (options.bash) {
      console.log(chalk.gray('Setting up bash environment...'));
      const bashrcPath = path.join(process.env.HOME || '', '.bashrc');
      
      if (fs.existsSync(bashrcPath)) {
        const bashrcContent = await fs.readFile(bashrcPath, 'utf-8');
        const inotoPath = 'export PATH="$PATH:/usr/local/bin/inoto"';
        
        if (!bashrcContent.includes(inotoPath)) {
          await fs.appendFile(bashrcPath, `\n# Inoto CLI\n${inotoPath}\n`);
          console.log(chalk.green('✓ Added Inoto to PATH in .bashrc'));
        } else {
          console.log(chalk.yellow('⚠ Inoto already in PATH'));
        }
      }
    }

    // Build Rust compiler
    console.log(chalk.gray('Building Rust compiler...'));
    const compilerPath = path.join(__dirname, '../../../compiler_rust');
    if (fs.existsSync(compilerPath)) {
      try {
        await execAsync('cargo build --release', { cwd: compilerPath });
        console.log(chalk.green('✓ Rust compiler built successfully'));
      } catch (error) {
        console.log(chalk.yellow('⚠ Failed to build Rust compiler. Run: cd compiler_rust && cargo build --release'));
      }
    } else {
      console.log(chalk.yellow('⚠ Rust compiler directory not found'));
    }

    // Build C++ runtime
    console.log(chalk.gray('Building C++ runtime...'));
    const runtimePath = path.join(__dirname, '../../../runtime_cpp');
    if (fs.existsSync(runtimePath)) {
      try {
        const buildDir = path.join(runtimePath, 'build');
        await fs.ensureDir(buildDir);
        await execAsync('cmake .. -DCMAKE_BUILD_TYPE=Release', { cwd: buildDir });
        await execAsync('cmake --build . --config Release', { cwd: buildDir });
        console.log(chalk.green('✓ C++ runtime built successfully'));
      } catch (error) {
        console.log(chalk.yellow('⚠ Failed to build C++ runtime. Ensure CMake is installed'));
      }
    } else {
      console.log(chalk.yellow('⚠ C++ runtime directory not found'));
    }

    console.log(chalk.green.bold('✓ Inoto development environment setup complete!'));
    console.log(chalk.gray('You can now use: inoto build, inoto run, inoto scan'));

  } catch (error) {
    console.log(chalk.red('Setup failed:'), error);
  }
}