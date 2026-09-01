# Inoto CLI - TypeScript Implementation

Developer tooling layer for the Inoto programming language, written in TypeScript.

## 🎯 Role in Combo All-in-One

According to the implementation guide, this is **Tầng 2: TypeScript CLI**:
- Viết bộ công cụ dòng lệnh (`inoto setup`, `inoto build`)
- Quản lý package `mexp`
- Tích hợp extension cho VS Code
- File .tific parser

## 🚀 Features

### CLI Commands
- `inoto setup` - Setup development environment
- `inoto build` - Build Inoto projects
- `inoto run` - Run Inoto files
- `inoto scan` - Network security scanning
- `inoto install` - Install packages
- `inoto config` - Configure projects
- `inoto init` - Initialize new projects

### Package Manager (mexp)
- `mexp install` - Install packages
- `mexp uninstall` - Uninstall packages
- `mexp list` - List installed packages
- `mexp search` - Search packages
- `mexp update` - Update packages
- `mexp init` - Initialize package.json

## 📦 Installation

```bash
cd cli_typescript
npm install
npm run build
```

## 🔧 Usage

### Development Mode
```bash
npm run dev -- setup --bash
npm run dev -- build --dev
npm run dev -- run src/core/main.ki
```

### Production Mode
```bash
npm run build
node dist/index.js --help
node dist/mexp.js --help
```

### Global Installation
```bash
npm install -g .
inoto --help
mexp --help
```

## 🏗️ Architecture

```
cli_typescript/
├── src/
│   ├── index.ts           # Main CLI entry point
│   ├── mexp.ts            # Package manager entry point
│   └── commands/
│       ├── setup.ts       # Environment setup
│       ├── build.ts       # Build system
│       ├── run.ts         # File execution
│       ├── scan.ts        # Network scanning
│       └── install.ts     # Package installation
├── package.json           # NPM configuration
├── tsconfig.json          # TypeScript configuration
└── README.md             # This file
```

## 🔗 Integration with Other Components

### Calls Rust Compiler
The build command calls the Rust compiler to compile Inoto source files:
```typescript
const rustCompilerPath = path.join(__dirname, '../../compiler_rust/target/release/inotoc');
await execAsync(`"${rustCompilerPath}" --input "${sourceFile}" --output "${outputFile}" --optimize`);
```

### Calls C++ Runtime
The run command uses the C++ runtime to execute compiled files:
```typescript
const runtimePath = path.join(__dirname, '../../runtime_cpp/build/Release/inoto_runtime.exe');
await execAsync(`"${runtimePath}" "${filePath}" ${debugFlag}`);
```

### Manages File Formats
Supports all Inoto file formats:
- `.ki` - Core/Configuration
- `.ko` - Binary Core
- `.dd` - Cyber Security
- `.cofog` - Defense & Anti-Ban
- `.luna` - AI Data & Training
- `.ui` - Declarative Interface
- `.gui` - Advanced Graphic UI
- `.lex` - AI Config & Prompt
- `.yu` - Port & Server Binding

## 📝 Current Status

### ✅ Implemented
- Basic CLI structure with Commander.js
- Setup command (environment detection and configuration)
- Build command (project building and compilation)
- Run command (file execution with runtime integration)
- Scan command (network security scanning)
- Install command (package installation from GitHub)
- Package manager (mexp) with basic operations

### 🔄 In Progress
- Full integration with Rust compiler
- Full integration with C++ runtime
- .tific file parser for package bundling
- Package registry implementation
- VS Code extension

### ⏳ Planned
- Advanced build configurations
- Dependency resolution
- Package versioning
- Cloud API integration
- Development server

## 🛠️ Development

### Adding New Commands
1. Create new file in `src/commands/`
2. Export function with options parameter
3. Import and register in `src/index.ts`

### Testing
```bash
npm test
```

### Building
```bash
npm run build
```

## 🐛 Known Issues

1. **Rust Compiler Integration**: Requires manual building of Rust compiler first
2. **C++ Runtime Integration**: Requires manual building of C++ runtime first
3. **Package Registry**: Not yet implemented, only GitHub installation works
4. **Executable Building**: C++ compilation step needs proper integration

## 🔒 Security

- Validates file extensions before execution
- Checks for malicious file paths
- Sandboxes package installations
- Validates package.json structure

## 📄 License

MIT License

## 🔗 Links

- **Main Project**: https://github.com/inoto-lang/inoto
- **Combo Documentation**: TypeScript combo guide
- **Rust Compiler**: ../compiler_rust/
- **C++ Runtime**: ../runtime_cpp/

---

**Generated with [Devin](https://devin.ai)**