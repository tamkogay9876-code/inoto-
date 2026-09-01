import chalk from 'chalk';
import * as fs from 'fs-extra';
import * as path from 'path';
import { exec } from 'child_process';
import { promisify } from 'util';

const execAsync = promisify(exec);

export async function runCommand(file: string, options: { debug?: boolean }) {
  console.log(chalk.blue(`🚀 Running ${file}...`));

  try {
    // Check if file exists
    const filePath = path.resolve(file);
    if (!fs.existsSync(filePath)) {
      console.log(chalk.red(`✗ File not found: ${file}`));
      return;
    }

    // Get file extension
    const ext = path.extname(filePath);
    console.log(chalk.gray(`File type: ${ext}`));

    // Check if it's a compiled file (.ko) or source file (.ki, etc.)
    if (ext === '.ko') {
      // Direct execution with C++ runtime
      await runWithRuntime(filePath, options.debug || false);
    } else if (['.ki', '.dd', '.cofog', '.luna', '.ui', '.gui', '.lex', '.yu'].includes(ext)) {
      // Need to compile first, then run
      console.log(chalk.gray('Source file detected, compiling first...'));
      await compileAndRun(filePath, options.debug || false);
    } else {
      console.log(chalk.red(`✗ Unsupported file type: ${ext}`));
      console.log(chalk.gray('Supported types: .ki, .ko, .dd, .cofog, .luna, .ui, .gui, .lex, .yu'));
    }

  } catch (error) {
    console.log(chalk.red('Execution failed:'), error);
  }
}

async function runWithRuntime(filePath: string, debug: boolean) {
  // Path to C++ runtime executable
  const runtimePath = path.join(__dirname, '../../../runtime_cpp/build/Release/inoto_runtime.exe');
  
  // Check if runtime exists
  if (!fs.existsSync(runtimePath)) {
    console.log(chalk.yellow('⚠ C++ runtime not found'));
    console.log(chalk.gray('Building runtime...'));
    
    const runtimeDir = path.join(__dirname, '../../../runtime_cpp');
    const buildDir = path.join(runtimeDir, 'build');
    
    try {
      await fs.ensureDir(buildDir);
      await execAsync('cmake .. -DCMAKE_BUILD_TYPE=Release', { cwd: buildDir });
      await execAsync('cmake --build . --config Release', { cwd: buildDir });
      console.log(chalk.green('✓ Runtime built successfully'));
    } catch (error) {
      console.log(chalk.red('✗ Failed to build runtime'), error);
      console.log(chalk.gray('Please manually build: cd runtime_cpp && mkdir build && cd build && cmake .. && cmake --build .'));
      return;
    }
  }

  try {
    // Execute with C++ runtime
    const debugFlag = debug ? '--debug' : '';
    const command = `"${runtimePath}" "${filePath}" ${debugFlag}`;
    
    console.log(chalk.gray('Executing with C++ runtime...'));
    const { stdout, stderr } = await execAsync(command);
    
    if (stdout) {
      console.log(stdout);
    }
    
    if (stderr) {
      console.log(chalk.yellow('Runtime output:'), stderr);
    }
    
    console.log(chalk.green('✓ Execution complete'));
    
  } catch (error) {
    console.log(chalk.red('Runtime execution failed'), error);
  }
}

async function compileAndRun(filePath: string, debug: boolean) {
  // Find Rust compiler
  const rustCompilerPath = path.join(__dirname, '../../../compiler_rust/target/release/inotoc');
  
  if (!fs.existsSync(rustCompilerPath)) {
    console.log(chalk.yellow('⚠ Rust compiler not found'));
    console.log(chalk.gray('Building compiler...'));
    
    const compilerDir = path.join(__dirname, '../../../compiler_rust');
    
    try {
      await execAsync('cargo build --release', { cwd: compilerDir });
      console.log(chalk.green('✓ Compiler built successfully'));
    } catch (error) {
      console.log(chalk.red('✗ Failed to build compiler'), error);
      console.log(chalk.gray('Please manually build: cd compiler_rust && cargo build --release'));
      return;
    }
  }

  try {
    // Compile the file
    const outputCpp = filePath.replace(/\.(ki|dd|cofog|luna|ui|gui|lex|yu)$/, '.cpp');
    const optimizeFlag = debug ? '--debug' : '--optimize';
    
    console.log(chalk.gray('Compiling with Rust compiler...'));
    await execAsync(`"${rustCompilerPath}" --input "${filePath}" --output "${outputCpp}" ${optimizeFlag}`);
    console.log(chalk.green('✓ Compilation successful'));
    
    // Now we would need to compile the C++ output and run it
    // For now, we'll indicate what needs to be done
    console.log(chalk.yellow('⚠ C++ compilation and execution requires further integration'));
    console.log(chalk.gray(`Generated C++ file: ${outputCpp}`));
    console.log(chalk.gray('To run: g++ -o temp.exe ' + outputCpp + ' && ./temp.exe'));
    
  } catch (error) {
    console.log(chalk.red('Compilation failed'), error);
  }
}