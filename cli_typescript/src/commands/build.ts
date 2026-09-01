import chalk from 'chalk';
import * as fs from 'fs-extra';
import * as path from 'path';
import { exec } from 'child_process';
import { promisify } from 'util';

const execAsync = promisify(exec);

export async function buildCommand(options: { dev?: boolean; release?: boolean; output?: string }) {
  console.log(chalk.blue('🔨 Building Inoto project...'));

  try {
    // Check if inoto.tific exists
    const projectRoot = process.cwd();
    const tinoFile = path.join(projectRoot, 'inoto.tific');

    if (!fs.existsSync(tinoFile)) {
      console.log(chalk.yellow('⚠ No inoto.tific file found in current directory'));
      console.log(chalk.gray('Creating default inoto.tific...'));
      await createDefaultTificFile(tinoFile);
    }

    // Parse inoto.tific to get build configuration
    const tinoConfig = await parseTificFile(tinoFile);
    console.log(chalk.gray('Project configuration loaded'));

    // Determine output directory
    const outputDir = options.output || path.join(projectRoot, 'dist');
    await fs.ensureDir(outputDir);

    // Find all Inoto source files
    const srcDir = path.join(projectRoot, 'src');
    if (!fs.existsSync(srcDir)) {
      console.log(chalk.yellow('⚠ No src directory found'));
      return;
    }

    const sourceFiles = await findInotoFiles(srcDir);
    console.log(chalk.gray(`Found ${sourceFiles.length} Inoto source files`));

    // Compile each source file using Rust compiler
    const rustCompilerPath = path.join(__dirname, '../../../compiler_rust/target/release/inotoc');
    
    for (const sourceFile of sourceFiles) {
      console.log(chalk.gray(`Compiling ${path.basename(sourceFile)}...`));
      
      const relativePath = path.relative(srcDir, sourceFile);
      const outputFile = path.join(outputDir, relativePath.replace(/\.(ki|ko|dd|cofog|luna|ui|gui|lex|yu)$/, '.cpp'));
      
      try {
        // Ensure output directory exists
        await fs.ensureDir(path.dirname(outputFile));
        
        // Call Rust compiler
        if (fs.existsSync(rustCompilerPath)) {
          await execAsync(`"${rustCompilerPath}" --input "${sourceFile}" --output "${outputFile}" --optimize`);
          console.log(chalk.green(`✓ Compiled ${path.basename(sourceFile)}`));
        } else {
          console.log(chalk.yellow(`⚠ Rust compiler not found at ${rustCompilerPath}`));
          console.log(chalk.gray('Run: cd compiler_rust && cargo build --release'));
        }
      } catch (error) {
        console.log(chalk.red(`✗ Failed to compile ${path.basename(sourceFile)}`), error);
      }
    }

    if (options.dev) {
      console.log(chalk.blue('🔨 Building executable for development...'));
      // Build C++ runtime with compiled sources
      await buildExecutable(outputDir, projectRoot);
    }

    if (options.release) {
      console.log(chalk.blue('📦 Creating .tific package for release...'));
      await createTificPackage(outputDir, projectRoot, tinoConfig);
    }

    console.log(chalk.green.bold('✓ Build complete!'));

  } catch (error) {
    console.log(chalk.red('Build failed:'), error);
  }
}

async function createDefaultTificFile(filePath: string) {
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

async function parseTificFile(filePath: string): Promise<any> {
  const content = await fs.readFile(filePath, 'utf-8');
  try {
    return JSON.parse(content);
  } catch (error) {
    console.log(chalk.yellow('⚠ Failed to parse inoto.tific, using defaults'));
    return {};
  }
}

async function findInotoFiles(dir: string): Promise<string[]> {
  const files: string[] = [];
  const extensions = ['.ki', '.ko', '.dd', '.cofog', '.luna', '.ui', '.gui', '.lex', '.yu'];
  
  const items = await fs.readdir(dir, { withFileTypes: true });
  
  for (const item of items) {
    const fullPath = path.join(dir, item.name);
    if (item.isDirectory()) {
      files.push(...await findInotoFiles(fullPath));
    } else if (extensions.some(ext => item.name.endsWith(ext))) {
      files.push(fullPath);
    }
  }
  
  return files;
}

async function buildExecutable(outputDir: string, projectRoot: string) {
  const runtimePath = path.join(__dirname, '../../../runtime_cpp');
  const buildDir = path.join(runtimePath, 'build');
  
  try {
    // Link compiled C++ files with runtime
    const cppFiles = await findCppFiles(outputDir);
    
    if (cppFiles.length > 0) {
      console.log(chalk.gray(`Linking ${cppFiles.length} C++ files with runtime...`));
      
      // This would typically use CMake or direct compilation
      // For now, we'll just indicate what needs to be done
      console.log(chalk.yellow('⚠ Executable building requires C++ compiler integration'));
      console.log(chalk.gray('Run: g++ -o output.exe ' + cppFiles.join(' ') + ' -I' + runtimePath));
    }
  } catch (error) {
    console.log(chalk.yellow('⚠ Failed to build executable'), error);
  }
}

async function findCppFiles(dir: string): Promise<string[]> {
  const files: string[] = [];
  const items = await fs.readdir(dir, { withFileTypes: true });
  
  for (const item of items) {
    const fullPath = path.join(dir, item.name);
    if (item.isDirectory()) {
      files.push(...await findCppFiles(fullPath));
    } else if (item.name.endsWith('.cpp')) {
      files.push(fullPath);
    }
  }
  
  return files;
}

async function createTificPackage(outputDir: string, projectRoot: string, config: any) {
  const packageName = config.name || 'inoto-package';
  const version = config.version || '1.0.0';
  const packageFile = path.join(projectRoot, `${packageName}-${version}.tific`);

  console.log(chalk.gray(`Creating package: ${packageFile}`));

  // Create a simple package (in real implementation, this would be a proper archive)
  const packageContent = {
    name: packageName,
    version: version,
    files: await findInotoFiles(path.join(projectRoot, 'src')),
    build: 'release',
    timestamp: new Date().toISOString()
  };

  await fs.writeFile(packageFile, JSON.stringify(packageContent, null, 2));
  console.log(chalk.green(`✓ Created package: ${packageFile}`));
}