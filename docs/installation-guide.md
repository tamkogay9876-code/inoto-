# Hướng dẫn cài đặt Inoto

Hướng dẫn chi tiết về cách cài đặt và cấu hình môi trường phát triển Inoto.

## Yêu cầu hệ thống

### Yêu cầu tối thiểu
- **OS**: Windows 10+, Linux (Ubuntu 20.04+), macOS 11+
- **RAM**: 4GB
- **Disk Space**: 2GB
- **Processor**: x86_64 hoặc ARM64

### Yêu cầu cho Developer Build
- **Node.js**: 16.0+
- **Git**: 2.0+
- **Python**: 3.8+ (cho một số build tools)
- **Java**: 17+ (cho Minecraft Launcher Toolkit)

## Phương thức cài đặt

### Phương thức 1: File cài đặt .exe (Khuyến nghị)

#### Windows

1. Tải file cài đặt từ trang chủ: https://inoto-lang.org/downloads
2. Chạy file `inoto-setup.exe`
3. Follow installation wizard:
   - Chọn installation directory (mặc định: `C:\Program Files\Inoto`)
   - Chọn components để cài đặt
   - Chọn "Add to PATH" để tự động cấu hình environment variables
4. Click "Install" và chờ quá trình cài đặt hoàn tất
5. Restart terminal hoặc command prompt

#### Linux

```bash
# Tải installer
wget https://inoto-lang.org/downloads/inoto-installer.run

# Chạy installer
chmod +x inoto-installer.run
sudo ./inoto-installer.run
```

#### macOS

```bash
# Tải installer
curl -O https://inoto-lang.org/downloads/inoto-installer.pkg

# Chạy installer
sudo installer -pkg inoto-installer.pkg -target /
```

### Phương thức 2: Nguồn GitHub

#### Clone và build từ source

```bash
# Clone repository
git clone https://github.com/inoto-lang/inoto.git
cd inoto

# Cài đặt dependencies
inoto setup --bash

# Hoặc sử dụng wizard tương tác
inoto setup
```

#### Build thủ công

```bash
# Cài đặt Node.js dependencies
npm install

# Build tools
npm run build-tools

# Build Inoto compiler
npm run build-compiler

# Build runtime
npm run build-runtime

# Cài đặt globally
npm install -g .
```

## Cấu hình môi trường

### Environment Variables

Inoto sử dụng các environment variables sau:

```bash
# Inoto home directory
export INOTO_HOME="~/Documents/Inoto"

# Thêm Inoto tools vào PATH
export PATH="$INOTO_HOME/tools:$PATH"

# Library path
export INOTO_LIB_PATH="$INOTO_HOME/libs"

# Config path
export INOTO_CONFIG_PATH="$INOTO_HOME/config"
```

### Windows Configuration

```powershell
# Thêm vào System Environment Variables
[Environment]::SetEnvironmentVariable("INOTO_HOME", "C:\Users\YourName\Documents\Inoto", "User")
[Environment]::SetEnvironmentVariable("PATH", "$env:INOTO_HOME\tools;$env:PATH", "User")
```

### Linux/macOS Configuration

```bash
# Thêm vào ~/.bashrc hoặc ~/.zshrc
echo 'export INOTO_HOME="$HOME/Documents/Inoto"' >> ~/.bashrc
echo 'export PATH="$INOTO_HOME/tools:$PATH"' >> ~/.bashrc
echo 'export INOTO_LIB_PATH="$INOTO_HOME/libs"' >> ~/.bashrc

# Reload shell
source ~/.bashrc
```

## Cài đặt thư viện

### Cài đặt thư viện chính thức

```bash
# Desktop Framework
inoto install desktop-framework

# 3D BOX Engine
inoto install 3d-box-engine

# CYSAL Framework
inoto install cysal-framework

# Minecraft Launcher Toolkit
inoto install minecraft-launcher-toolkit
```

### Cài đặt tất cả thư viện

```bash
# Cài đặt toàn bộ thư viện chính thức
inoto install --all
```

### Cài đặt từ GitHub

```bash
# Cài đặt package từ GitHub repository
inoto install https://github.com/user/inoto-package
```

### Sử dụng mexp package manager

```bash
# Cài đặt package dynamic library
mexp install package-name

# Cài đặt từ file
mexp install ./package.tific

# Update package
mexp update package-name

# Remove package
mexp remove package-name
```

## Cấu hình cho Minecraft Launcher

### Cài đặt Java

```bash
# Kiểm tra version Java
java -version

# Nếu chưa có Java, cài đặt:
# Windows: Tải từ oracle.com
# Linux: sudo apt install openjdk-17-jre
# macOS: brew install openjdk@17
```

### Cấu hình Minecraft Launcher

```bash
# Tạo launcher config
inoto minecraft init

# Tải Minecraft version
inoto minecraft download 1.20.4

# Chạy launcher
inoto minecraft launch
```

## Xác thực cài đặt

### Kiểm tra version

```bash
inoto --version
# Output: Inoto version 1.0.0
```

### Kiểm tra installation

```bash
inoto doctor
```

Command này sẽ kiểm tra:
- Inoto installation
- Environment variables
- Required dependencies
- Library availability
- System compatibility

### Test basic functionality

```bash
# Tạo test project
inoto init test-project
cd test-project

# Tạo file test đơn giản
echo 'func main() -> void { print("Hello Inoto!"); }' > src/test.ki

# Biên dịch và chạy
inoto build
inoto run test.ki
```

## Xử lý sự cố

### Lỗi "command not found"

**Problem**: Terminal không tìm thấy command `inoto`

**Solution**:
1. Kiểm tra environment variables: `echo $INOTO_HOME`
2. Kiểm tra PATH: `echo $PATH`
3. Thêm Inoto vào PATH thủ công
4. Restart terminal

### Lỗi "library not found"

**Problem**: Không tìm thấy thư viện cần thiết

**Solution**:
```bash
# Reinstall library
inoto reinstall <library_name>

# Hoặc sử dụng mexp
mexp reinstall <library_name>
```

### Lỗi "permission denied"

**Problem**: Không có quyền truy cập file hoặc directory

**Solution**:
```bash
# Linux/macOS: Sử dụng sudo
sudo inoto install <library_name>

# Hoặc change permissions
chmod +x inoto-tools/*
```

### Lỗi "GPU not detected"

**Problem**: Inoto không phát hiện GPU

**Solution**:
1. Kiểm tra GPU drivers: `nvidia-smi` (NVIDIA) hoặc `rocm-smi` (AMD)
2. Cài đặt GPU drivers mới nhất
3. Kiểm tra hardware compatibility với `inoto doctor --gpu`

## Gỡ cài đặt

### Windows

```powershell
# Chạy uninstaller
C:\Program Files\Inoto\uninstall.exe

# Hoặc xóa thủ công
Remove-Item -Recurse -Force "C:\Program Files\Inoto"
[Environment]::SetEnvironmentVariable("INOTO_HOME", $null, "User")
```

### Linux/macOS

```bash
# Xóa installation directory
sudo rm -rf /usr/local/inoto
sudo rm -rf ~/Documents/Inoto

# Xóa environment variables từ ~/.bashrc hoặc ~/.zshrc
# Remove các dòng export INOTO_HOME...
```

## Cập nhật

### Cập nhật Inoto

```bash
# Check for updates
inoto check-update

# Update to latest version
inoto update
```

### Cập nhật thư viện

```bash
# Update tất cả libraries
inoto update --all

# Update library cụ thể
inoto update <library_name>
```

## Tài liệu bổ sung

- [Programming Guide](./programming-guide.md)
- [API Reference](./api-reference.md)
- [Troubleshooting](./troubleshooting.md)

## Hỗ trợ

Nếu gặp vấn đề trong quá trình cài đặt:
- Documentation: https://docs.inoto-lang.org
- GitHub Issues: https://github.com/inoto-lang/inoto/issues
- Discord: https://discord.gg/inoto
- Email: support@inoto-lang.org

---

**Generated with [Devin](https://devin.ai)**