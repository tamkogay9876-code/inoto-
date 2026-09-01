# Tài liệu thư viện Inoto

Tài liệu chi tiết về các thư viện chính thức của Inoto.

## Desktop Framework

Thay thế hoàn toàn Electron. Cho phép khởi chạy các file giao diện .ui và .gui trực tiếp trên cửa sổ hệ điều hành mà không cần nhúng trình duyệt Chromium.

### Cài đặt

```bash
inoto install desktop-framework
```

### Sử dụng

```inoto
use desktop_framework;

func create_window() -> void {
    Window window = desktop_framework.create_window(
        "My Application",
        800,
        600
    );
    
    desktop_framework.run_window(window);
}
```

### Features
- Native window rendering
- 90% RAM reduction so với Electron
- Cross-platform support
- Hardware acceleration

## 3D BOX Engine

Động cơ dựng hình 3D tích hợp. Tự động đọc dữ liệu JSON từ Three.js hoặc nạp trực tiếp file .obj xuất từ Blender.

### Cài đặt

```bash
inoto install 3d-box-engine
```

### Sử dụng

```inoto
use 3d_box_engine;

func load_3d_model(string obj_file) -> void {
    Model3D model = 3d_box_engine.load_obj(obj_file);
    3d_box_engine.compile_to_ki(model, "output.ki");
}
```

### Features
- Three.js JSON import
- Blender .obj file support
- Automatic compilation to .ki/.ko
- GPU-accelerated rendering

## Nmap Network Module

Thư viện quét mạng và phát hiện dịch vụ mạng theo thời gian thực.

### Cài đặt

```bash
inoto install nmap-module
```

### Sử dụng

```inoto
use nmap_module;

func scan_network(string target) -> void {
    ScanResult result = nmap_module.scan(target, "1-1000");
    print("Open ports: ", result.open_ports);
}
```

### Features
- Real-time port scanning
- Service detection
- Network mapping
- Vulnerability scanning

## CYSAL Framework

Bộ 10 công cụ xử lý chuyên sâu cho Inoto.

### Cài đặt

```bash
inoto install cysal-framework
```

### Các thành phần

#### CYSAL-Crypto
Thư viện mã hóa bất đối xứng và băm dữ liệu tốc độ cao.

```inoto
use cysal_crypto;

func encrypt_data(hyper_pointer data, uint32 size) -> void {
    hyper_pointer key = cysal_crypto.generate_key(256);
    cysal_crypto.encrypt_aes256(data, size, key, data);
}
```

#### CYSAL-Hook
Trình can thiệp và lắng nghe sự kiện hệ thống.

```inoto
use cysal_hook;

func hook_function() -> void {
    cysal_hook.hook_function("kernel32.dll", "CreateFileW", my_hook);
}
```

#### CYSAL-Mem
Công cụ thao tác trực tiếp trên bộ nhớ RAM.

```inoto
use cysal_mem;

func manipulate_memory() -> void {
    hyper_pointer buffer = cysal_mem.allocate(1024);
    cysal_mem.write(buffer, "Hello", 5);
}
```

#### CYSAL-Async
Trình quản lý bất đồng bộ đa luồng cấp phần cứng.

```inoto
use cysal_async;

func async_operation() -> void {
    cysal_async.spawn_thread(worker_function, data);
    cysal_async.wait_all_threads();
}
```

#### CYSAL-VFS
Hệ thống tệp ảo tối ưu tốc độ đọc/ghi.

```inoto
use cysal_vfs;

func virtual_filesystem() -> void {
    VFS vfs = cysal_vfs.create("my_vfs", 1024 * 1024);
    cysal_vfs.write_file(vfs, "/data.txt", "Hello World");
}
```

#### CYSAL-Packet
Trình chặn và phân tích gói tin mạng.

```inoto
use cysal_packet;

func packet_analysis() -> void {
    Packet packet = cysal_packet.capture("eth0");
    cysal_packet.analyze(packet);
}
```

#### CYSAL-Signal
Thư viện xử lý tín hiệu số và ma trận tần số.

```inoto
use cysal_signal;

func signal_processing() -> void {
    hyper_pointer signal = generate_sine_wave(1000, 44100);
    hyper_pointer fft_result = cysal_signal.fft(signal, 1024);
}
```

#### CYSAL-HAL
Lớp ánh xạ phần cứng trực tiếp.

```inoto
use cysal_hal;

func hardware_access() -> void {
    GPUContext gpu = cysal_hal.init_gpu();
    cysal_hal.gpu_execute(gpu, shader_code);
}
```

#### CYSAL-Guard
Công cụ phát hiện can thiệp và bảo vệ tiến trình.

```inoto
use cysal_guard;

func process_protection() -> void {
    cysal_guard.enable_anti_debug();
    cysal_guard.hide_process();
}
```

#### CYSAL-Telemetry
Trình giám sát và đo đạc thông số thời gian thực.

```inoto
use cysal_telemetry;

func monitoring() -> void {
    cysal_telemetry.start_monitoring();
    uint32 cpu_usage = cysal_telemetry.get_cpu_usage();
    print("CPU Usage: ", cpu_usage, "%");
}
```

## Opsec Lower (Privacy Layer)

Thư viện bảo mật và ẩn danh cấp thấp.

### Cài đặt

```bash
inoto install opsec-lower
```

### Sử dụng

```inoto
use opsec_lower;

func enable_privacy() -> void {
    opsec_lower.remove_hardware_fingerprint();
    opsec_lower.remove_mac_address();
    opsec_lower.enable_tor_routing();
}
```

### Features
- Hardware fingerprint removal
- MAC address spoofing
- Tor network integration
- Data encryption

## E-craft & E-craft Custom

Thư viện dựng GUI cơ bản và nâng cao.

### Cài đặt

```bash
inoto install e-craft
inoto install e-craft-custom
```

### Sử dụng cơ bản

```inoto
use e_craft;

func basic_gui() -> void {
    Window window = e_craft.create_window("App", 800, 600);
    Button button = e_craft.create_button("Click Me");
    e_craft.add_component(window, button);
}
```

### Sử dụng nâng cao

```inoto
use e_craft_custom;

func advanced_gui() -> void {
    RenderContext context = e_craft_custom.init_render_context(800, 600);
    ParticleSystem particles = e_craft_custom.create_particles(1000);
    e_craft_custom.render_loop(context, particles);
}
```

### Features
- Basic GUI components
- Advanced graphics
- Particle systems
- Shader support
- Animation framework

## Antutu Performance Audit

Thư viện phân tích phần cứng thực tế.

### Cài đặt

```bash
inoto install antutu-performance-audit
```

### Sử dụng

```inoto
use antutu_audit;

func benchmark() -> void {
    HardwareInfo info = antutu_audit.get_hardware_info();
    BenchmarkResult result = antutu_audit.run_benchmark();
    print("Score: ", result.score);
}
```

### Features
- Real hardware detection
- Anti-spoofing
- 3D benchmark
- Performance scoring

## RG-search Engine

Thư viện thu thập và trích xuất thông tin tự động.

### Cài đặt

```bash
inoto install rg-search-engine
```

### Sử dụng

```inoto
use rg_search;

func web_scraping() -> void {
    SearchResult[] results = rg_search.search("keyword", 10);
    for (uint32 i =  Integration with AI platforms like Cline, OpenCode, Continue.

### Cài đặt

```bash
inoto install cloud-integration
```

### Sử dụng

```inoto
use cloud_integration;

func deploy_model(Model model) -> void {
    cloud_integration.publish(model, "my-model");
    string url = cloud_integration.get_model_url("my-model");
}
```

### Features
- Model sharing
- API management
- Credit system
- Integration with AI tools

## CGH Anti-Cheat

Thư viện tích hợp bảo vệ dự án.

### Cài đặt

```bash
inoto install cgh-anti-cheat
```

### Sử dụng

```inoto
use cgh_anti_cheat;

func protect_application() -> void {
    cgh_anti_cheat.enable_protection();
    cgh_anti_cheat.add_anti_tamper();
}
```

### Features
- Automatic anti-cheat integration
- Memory integrity checking
- API injection detection
- Process monitoring

## Minecraft Launcher Toolkit

Thư viện hỗ trợ khởi tạo và điều khiển Minecraft Java Edition.

### Cài đặt

```bash
inoto install minecraft-launcher-toolkit
```

### Sử dụng

```inoto
use minecraft_launcher;

func launch_minecraft() -> void {
    MinecraftConfig config = minecraft_launcher.create_config();
    config.version = "1.20.4";
    config.offline_mode = true;
    minecraft_launcher.launch(config);
}
```

### Features
- Automatic .minecraft setup
- Version management
- Offline mode support
- Cracked launcher support

## Control Mobile

Thư viện xây dựng giao diện điều khiển đa điểm cho mobile.

### Cài đặt

```bash
inoto install control-mobile
```

### Sử dụng

```inoto
use control_mobile;

func mobile_ui() -> void {
    TouchScreen screen = control_mobile.create_screen();
    VirtualKeyboard keyboard = control_mobile.create_keyboard();
    control_mobile.enable_multi_touch(screen);
}
```

### Features
- Multi-touch support
- Virtual keyboard
- Mobile-specific UI components
- Cross-platform mobile support

## Quản lý thư viện

### Liệt kê thư viện đã cài đặt

```bash
inoto list
```

### Tìm kiếm thư viện

```bash
inoto search <keyword>
```

### Cập nhật thư viện

```bash
inoto update <library_name>
```

### Gỡ cài đặt thư viện

```bash
inoto remove <library_name>
```

## Tài liệu bổ sung

- [API Reference](./api-reference.md)
- [Programming Guide](./programming-guide.md)
- [Installation Guide](./installation-guide.md)

---

**Generated with [Devin](https://devin.ai)**