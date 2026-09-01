# Inoto Development Kit

Ngôn ngữ lập trình mã nguồn mở thế hệ mới, được thiết kế để thay thế C/C++ và CUDA trong các tác vụ tính toán hiệu năng cao, xử lý đồ họa, an ninh mạng và trí tuệ nhân tạo.

## 🚀 Tính năng chính

- **Zero-GC Memory Management**: Quản lý bộ nhớ siêu cấp với Hyper-pointers và Deterministic Memory Mapping
- **High-Performance Computing**: Tối ưu hóa phần cứng ở mức thấp, hỗ trợ GPU acceleration
- **Advanced Security**: Công cụ an ninh mạng tích hợp sẵn với CYSAL Framework
- **AI & Machine Learning**: Thay thế CUDA với khả năng tính toán ma trận song song trên GPU
- **Cross-Platform Desktop**: Thay thế Electron với Desktop Framework (giảm 90% RAM)
- **3D Graphics Engine**: 3D BOX Engine tích hợp sẵn với Three.js và Blender

## 📋 Định dạng file Inoto

| Định dạng | Phân loại | Chức năng |
|-----------|-----------|-----------|
| `.ki` | Core/Configuration | File cấu hình cốt lõi và thuật toán logic chính |
| `.ko` | Binary Core | Kernel Object chứa mã máy đã tối ưu hóa |
| `.dd` | Cyber Security | File lập trình an ninh mạng, xử lý gói tin raw |
| `.cofog` | Defense & Anti-Ban | File mã hóa nâng cao bảo vệ ứng dụng |
| `.luna` | AI Data & Training | File chứa kiến trúc mô hình và dữ liệu AI |
| `.ui` | Declarative Interface | File định nghĩa giao diện người dùng tiêu chuẩn |
| `.gui` | Advanced Graphic UI | File giao diện nâng cao với đồ họa phức tạp |
| `.lex` | AI Config & Prompt | File cấu hình siêu thông số cho mô hình AI |
| `.yu` | Port & Server Binding | File quản lý luồng Runtime Localhost |
| `.tific` | Package Bundler | File đóng gói hoàn chỉnh từ lệnh build |
| `.no` | Ignore Matrix | File quy định các quy tắc bỏ qua khi build |

## 🛠️ Cài đặt

### Phương thức 1: File cài đặt .exe (Khuyến nghị)

```bash
# Tải và chạy file cài đặt
inoto-setup.exe
```

File cài đặt tự động cấu hình đường dẫn biến môi trường (PATH) và môi trường phụ thuộc.

### Phương thức 2: Nguồn GitHub

```bash
# Clone repository
git clone https://github.com/inoto-lang/inoto.git
cd inoto

# Setup TypeScript CLI
cd cli_typescript
npm install
npm run build

# Cài đặt dependencies
cd ..
node cli_typescript/dist/index.js setup --bash
```

### Yêu cầu hệ thống

- **End-user**: Không yêu cầu Node.js hay môi trường trung gian
- **Developer Build**: Node.js để biên dịch công cụ gốc và quản lý package
- **OS**: Windows, Linux, macOS
- **Java**: 17+ (cho Minecraft Launcher Toolkit)

## 📚 Hướng dẫn sử dụng

### Khởi động dự án mới

```bash
# Tạo dự án mới
inoto init my-project

# Cấu hình dự án
cd my-project
inoto config
```

### Biên dịch dự án

```bash
# Biên dịch thành gói .tific
inoto build

# Biên dịch thành file thực thi
inoto build dev
```

### Chạy ứng dụng

```bash
# Chạy file Inoto
inoto run src/core/main.ki

# Chạy các định dạng hỗ trợ (.ki, .ko, .dd, .cofog, .luna, .ui, .gui, .lex, .yu)
inoto run <file_path>
```

### Quản lý thư viện

```bash
# Cài đặt thư viện chính thức
inoto install desktop-framework
inoto install 3d-box-engine
inoto install cysal-framework

# Cài đặt từ GitHub
inoto install https://github.com/user/repo

# Quản lý package với mexp
mexp install <package_name>
```

### Quét mạng an ninh

```bash
# Quét cổng và phân tích mạng
inoto scan -y ~78 [port_or_localhost]
```

## 🎯 Thư viện chính thức

### Desktop Framework
Thay thế hoàn toàn Electron. Khởi chạy file .ui và .gui trực tiếp trên cửa sổ hệ điều hành.

### 3D BOX Engine
Động cơ dựng hình 3D tích hợp. Đọc dữ liệu JSON từ Three.js hoặc file .obj từ Blender.

### CYSAL Framework
Bộ 10 công cụ xử lý chuyên sâu:
- CYSAL-Crypto: Mã hóa bất đối xứng và băm dữ liệu
- CYSAL-Hook: Can thiệp và lắng nghe sự kiện hệ thống
- CYSAL-Mem: Thao tác trực tiếp trên bộ nhớ RAM
- CYSAL-Async: Quản lý bất đồng bộ đa luồng
- CYSAL-VFS: Hệ thống tệp ảo tối ưu
- CYSAL-Packet: Chặn và phân tích gói tin mạng
- CYSAL-Signal: Xử lý tín hiệu số và ma trận tần số
- CYSAL-HAL: Lớp ánh xạ phần cứng trực tiếp
- CYSAL-Guard: Phát hiện can thiệp và bảo vệ tiến trình
- CYSAL-Telemetry: Giám sát thông số thời gian thực

### Minecraft Launcher Toolkit
Hỗ trợ khởi tạo và điều khiển Minecraft Java Edition với chế độ Offline (Cracked).

## 🏗️ Cấu trúc dự án

```
inoto/
├── src/
│   ├── core/          # File .ki cấu hình cốt lõi
│   ├── binary/        # File .ko kernel object
│   ├── security/      # File .dd, .cofog an ninh mạng
│   ├── ai/            # File .luna, .lex AI và training
│   ├── ui/            # File .ui, .gui giao diện người dùng
│   ├── network/       # File .yu server binding
│   └── minecraft/     # Minecraft launcher toolkit
├── libs/              # Thư viện liên kết động
├── tests/             # File test
├── docs/              # Tài liệu
├── config/            # File cấu hình build
├── .no                # Ignore matrix
└── inoto.tific          # Package bundler
```

## 💻 Ví dụ code

### Core Configuration (.ki)

```inoto
hyper_pointer core_memory_map {
    region: "KERNEL_SPACE",
    size: 0x1000000,
    access: READ_WRITE_EXECUTE,
    deterministic: true
}

func initialize_system() -> void {
    hyper_pointer sys_mem = allocate_deterministic(0x10000000);
    init_memory_manager(sys_mem);
    init_cpu_scheduler(detect_cpu_cores());
}
```

### Neural Network (.luna)

```inoto
struct NeuralNetwork {
    NeuralLayer[] layers;
    hyper_pointer training_data;
    uint32 batch_size;
    float learning_rate;
}

func forward_pass(NeuralNetwork network, hyper_pointer input) -> hyper_pointer {
    // GPU-accelerated matrix multiplication
    for (uint32 i = 0; i < network.layers.length; i++) {
        matrix_multiply_vector(input, layer.weights, ...);
        apply_activation(output, "relu");
    }
    return output;
}
```

### User Interface (.ui)

```inoto
WINDOW main_window {
    title: "Inoto IDE",
    width: 1200,
    height: 800,
    theme: "dark"
}

COMPONENT button {
    type: "button",
    text: "Build",
    action: "build_project",
    background: "#00aa55"
}
```

## 🔒 An ninh

Inoto được thiết kế với an ninh là ưu tiên hàng đầu:

- **Zero-GC**: Loại bỏ các lỗ hổng memory-related
- **Hardware-Level Protection**: Bảo vệ ở mức phần cứng với CYSAL-Guard
- **Anti-Ban**: Cơ chế chống phát hiện với file .cofog
- **Encrypted Communications**: Mã hóa dữ liệu với CYSAL-Crypto

## 📖 Tài liệu mở rộng

- [Đặc tả ngôn ngữ đầy đủ](./docs/specification.md)
- [Hướng dẫn lập trình](./docs/programming-guide.md)
- [Tài liệu thư viện](./docs/libraries.md)
- [Hướng dẫn an ninh](./docs/security-guide.md)
- [API Reference](./docs/api-reference.md)

## 🤝 Đóng góp

Inoto là dự án mã nguồn mở. Chúng tôi chào đón mọi đóng góp!

1. Fork repository
2. Tạo branch mới (`git checkout -b feature/AmazingFeature`)
3. Commit changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to branch (`git push origin feature/AmazingFeature`)
5. Mở Pull Request

## 📝 License

Dự án này được cấp phép theo MIT License - xem file [LICENSE](LICENSE) để biết chi tiết.

## 📧 Liên hệ

- Website: https://inoto-lang.org
- GitHub: https://github.com/inoto-lang/inoto
- Discord: https://discord.gg/inoto

## 🙏 Lời cảm ơn

Cảm ơn tất cả những người đã đóng góp vào dự án Inoto!

---

**Generated with [Devin](https://devin.ai)**