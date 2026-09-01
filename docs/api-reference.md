# API Reference Inoto

Tài liệu tham khảo API chi tiết cho ngôn ngữ lập trình Inoto.

## Core API

### Memory Management

#### allocate_deterministic

```inoto
func allocate_deterministic(uint32 size) -> hyper_pointer
```

Cấp phát bộ nhớ xác định với địa chỉ cố định.

**Parameters:**
- `size`: Kích thước bộ nhớ cần cấp phát (bytes)

**Returns:**
- `hyper_pointer`: Con trỏ đến vùng bộ nhớ đã cấp phát

**Example:**
```inoto
hyper_pointer block = allocate_deterministic(4096);
```

#### free_deterministic

```inoto
func free_deterministic(hyper_pointer ptr) -> void
```

Giải phóng bộ nhớ đã cấp phát xác định.

**Parameters:**
- `ptr`: Con trỏ đến vùng bộ nhớ cần giải phóng

#### read_uint32

```inoto
func read_uint32(hyper_pointer ptr) -> uint32
```

Đọc giá trị uint32 từ địa chỉ bộ nhớ.

**Parameters:**
- `ptr`: Con trỏ đến địa chỉ bộ nhớ

**Returns:**
- `uint32`: Giá trị đã đọc

#### write_uint32

```inoto
func write_uint32(hyper_pointer ptr, uint32 value) -> void
```

Ghi giá trị uint32 vào địa chỉ bộ nhớ.

**Parameters:**
- `ptr`: Con trỏ đến địa chỉ bộ nhớ
- `value`: Giá trị cần ghi

### Hardware Abstraction

#### detect_cpu_cores

```inoto
func detect_cpu_cores() -> uint32
```

Phát hiện số lượng CPU cores trên hệ thống.

**Returns:**
- `uint32`: Số lượng CPU cores

#### check_gpu_availability

```inoto
func check_gpu_availability() -> bool
```

Kiểm tra xem GPU có sẵn không.

**Returns:**
- `bool`: True nếu GPU có sẵn, False nếu không

#### get_hardware_timestamp

```inoto
func get_hardware_timestamp() -> uint64
```

Lấy timestamp từ phần cứng với độ chính xác cao.

**Returns:**
- `uint64`: Hardware timestamp

## CYSAL API

### CYSAL-Crypto

#### generate_key

```inoto
func generate_key(uint32 bits) -> hyper_pointer
```

Tạo khóa mã hóa ngẫu nhiên.

**Parameters:**
- `bits`: Độ dài khóa (128, 192, 256)

**Returns:**
- `hyper_pointer`: Con trỏ đến khóa đã tạo

#### encrypt_aes256

```inoto
func encrypt_aes256(hyper_pointer plaintext, uint32 size, 
                   hyper_pointer key, hyper_pointer ciphertext) -> void
```

Mã hóa dữ liệu sử dụng AES-256.

**Parameters:**
- `plaintext`: Dữ liệu cần mã hóa
- `size`: Kích thước dữ liệu
- `key`: Khóa mã hóa
- `ciphertext`: Buffer để lưu kết quả mã hóa

#### decrypt_aes256

```inoto
func decrypt_aes256(hyper_pointer ciphertext, uint32 size, 
                   hyper_pointer key, hyper_pointer plaintext) -> void
```

Giải mã dữ liệu sử dụng AES-256.

**Parameters:**
- `ciphertext`: Dữ liệu cần giải mã
- `size`: Kích thước dữ liệu
- `key`: Khóa giải mã
- `plaintext`: Buffer để lưu kết quả giải mã

### CYSAL-Hook

#### hook_function

```inoto
func hook_function(string library, string function, 
                   hyper_pointer callback) -> void
```

Hook một hàm trong thư viện dynamic.

**Parameters:**
- `library`: Tên thư viện (ví dụ: "kernel32.dll")
- `function`: Tên hàm cần hook
- `callback`: Hàm callback để xử lý

#### unhook_function

```inoto
func unhook_function(string library, string function) -> void
```

Gỡ hook cho một hàm.

**Parameters:**
- `library`: Tên thư viện
- `function`: Tên hàm

### CYSAL-Mem

#### allocate

```inoto
func allocate(uint32 size) -> hyper_pointer
```

Cấp phát bộ nhớ từ CYSAL memory pool.

**Parameters:**
- `size`: Kích thước cần cấp phát

**Returns:**
- `hyper_pointer`: Con trỏ đến bộ nhớ đã cấp phát

#### write

```inoto
func write(hyper_pointer ptr, string data, uint32 size) -> void
```

Ghi dữ liệu vào bộ nhớ.

**Parameters:**
- `ptr`: Con trỏ đích
- `data`: Dữ liệu cần ghi
- `size`: Kích thước dữ liệu

#### read

```inoto
func read(hyper_pointer ptr, uint32 size) -> string
```

Đọc dữ liệu từ bộ nhớ.

**Parameters:**
- `ptr`: Con trỏ nguồn
- `size`: Kích thước cần đọc

**Returns:**
- `string`: Dữ liệu đã đọc

### CYSAL-Async

#### spawn_thread

```inoto
func spawn_thread(hyper_pointer function, hyper_pointer data) -> uint32
```

Tạo thread mới để thực thi function.

**Parameters:**
- `function`: Hàm cần thực thi
- `data`: Dữ liệu truyền cho function

**Returns:**
- `uint32`: Thread ID

#### wait_all_threads

```inoto
func wait_all_threads() -> void
```

Chờ tất cả threads hoàn thành.

#### create_mutex

```inoto
func create_mutex() -> hyper_pointer
```

Tạo mutex để đồng bộ hóa thread.

**Returns:**
- `hyper_pointer`: Mutex handle

#### lock_mutex

```inoto
func lock_mutex(hyper_pointer mutex) -> void
```

Khóa mutex.

**Parameters:**
- `mutex`: Mutex handle

#### unlock_mutex

```inoto
func unlock_mutex(hyper_pointer mutex) -> void
```

Mở khóa mutex.

**Parameters:**
- `mutex`: Mutex handle

### CYSAL-VFS

#### create

```inoto
func create(string name, uint32 size) -> VFS
```

Tạo filesystem ảo mới.

**Parameters:**
- `name`: Tên filesystem
- `size`: Kích thước filesystem

**Returns:**
- `VFS`: Filesystem handle

#### write_file

```inoto
func write_file(VFS vfs, string path, string content) -> void
```

Ghi file vào filesystem ảo.

**Parameters:**
- `vfs`: Filesystem handle
- `path`: Đường dẫn file
- `content`: Nội dung file

#### read_file

```inoto
func read_file(VFS vfs, string path) -> string
```

Đọc file từ filesystem ảo.

**Parameters:**
- `vfs`: Filesystem handle
- `path`: Đường dẫn file

**Returns:**
- `string`: Nội dung file

### CYSAL-Packet

#### capture

```inoto
func capture(string interface) -> Packet
```

Bắt gói tin từ network interface.

**Parameters:**
- `interface`: Tên interface (ví dụ: "eth0")

**Returns:**
- `Packet`: Gói tin đã bắt

#### analyze

```inoto
func analyze(Packet packet) -> PacketInfo
```

Phân tích gói tin.

**Parameters:**
- `packet`: Gói tin cần phân tích

**Returns:**
- `PacketInfo`: Thông tin gói tin

#### filter

```inoto
func filter(string expression) -> void
```

Thiết lập bộ lọc gói tin.

**Parameters:**
- `expression`: Biểu thức lọc (BPF syntax)

### CYSAL-Signal

#### fft

```inoto
func fft(hyper_pointer signal, uint32 size) -> hyper_pointer
```

Thực hiện Fast Fourier Transform.

**Parameters:**
- `signal`: Dữ liệu tín hiệu
- `size`: Kích thước tín hiệu

**Returns:**
- `hyper_pointer`: Kết quả FFT

#### ifft

```inoto
func ifft(hyper_pointer spectrum, uint32 size) -> hyper_pointer
```

Thực hiện Inverse FFT.

**Parameters:**
- `spectrum`: Dữ liệu phổ
- `size`: Kích thước phổ

**Returns:**
- `hyper_pointer`: Tín hiệu đã khôi phục

#### generate_sine_wave

```inoto
func generate_sine_wave(float frequency, uint32 sample_rate) -> hyper_pointer
```

Tạo sóng sine.

**Parameters:**
- `frequency`: Tần số (Hz)
- `sample_rate`: Tần số mẫu (Hz)

**Returns:**
- `hyper_pointer`: Dữ liệu sóng sine

### CYSAL-HAL

#### init_gpu

```inoto
func init_gpu() -> GPUContext
```

Khởi tạo GPU context.

**Returns:**
- `GPUContext`: GPU context handle

#### gpu_available

```inoto
func gpu_available() -> bool
```

Kiểm tra GPU có sẵn không.

**Returns:**
- `bool`: True nếu GPU có sẵn

#### gpu_allocate

```inoto
func gpu_allocate(uint32 size) -> hyper_pointer
```

Cấp phát bộ nhớ trên GPU.

**Parameters:**
- `size`: Kích thước cần cấp phát

**Returns:**
- `hyper_pointer`: GPU memory pointer

#### gpu_copy_host_to_device

```inoto
func gpu_copy_host_to_device(hyper_pointer host, hyper_pointer device, 
                             uint32 size) -> void
```

Sao chép dữ liệu từ host sang device.

**Parameters:**
- `host`: Host memory pointer
- `device`: Device memory pointer
- `size`: Kích thước dữ liệu

#### gpu_copy_device_to_host

```inoto
func gpu_copy_device_to_host(hyper_pointer device, hyper_pointer host, 
                             uint32 size) -> void
```

Sao chép dữ liệu từ device sang host.

**Parameters:**
- `device`: Device memory pointer
- `host`: Host memory pointer
- `size`: Kích thước dữ liệu

#### gpu_execute

```inoto
func gpu_execute(GPUContext context, hyper_pointer shader) -> void
```

Thực thi shader trên GPU.

**Parameters:**
- `context`: GPU context
- `shader`: Shader code

### CYSAL-Guard

#### enable_anti_debug

```inoto
func enable_anti_debug() -> void
```

Bật chế độ chống debug.

#### hide_process

```inoto
func hide_process() -> void
```

Ẩn process khỏi task manager.

#### protect_memory_region

```inoto
func protect_memory_region(hyper_pointer start, uint32 size) -> void
```

Bảo vệ vùng bộ nhớ.

**Parameters:**
- `start`: Địa chỉ bắt đầu
- `size`: Kích thước vùng

#### detect_integrity

```inoto
func detect_integrity() -> bool
```

Phát hiện xem process có bị can thiệp không.

**Returns:**
- `bool`: True nếu phát hiện can thiệp

### CYSAL-Telemetry

#### start_monitoring

```inoto
func start_monitoring() -> void
```

Bắt đầu giám sát hệ thống.

#### stop_monitoring

```inoto
func stop_monitoring() -> void
```

Dừng giám sát hệ thống.

#### get_cpu_usage

```inoto
func get_cpu_usage() -> uint32
```

Lấy sử dụng CPU hiện tại.

**Returns:**
- `uint32`: Phần trăm sử dụng CPU

#### get_memory_usage

```inoto
func get_memory_usage() -> uint32
```

Lấy sử dụng bộ nhớ hiện tại.

**Returns:**
- `uint32**: Phần trăm sử dụng bộ nhớ

#### get_uptime

```inoto
func get_uptime() -> uint64
```

Lấy thời gian chạy hệ thống.

**Returns:**
- `uint64`: Thời gian chạy (seconds)

#### log_event

```inoto
func log_event(string event) -> void
```

Ghi log sự kiện.

**Parameters:**
- `event`: Mô tả sự kiện

#### log_metric

```inoto
func log_metric(string name, float value) -> void
```

Ghi metric.

**Parameters:**
- `name`: Tên metric
- `value`: Giá trị metric

## Desktop Framework API

### Window Management

#### create_window

```inoto
func create_window(string title, uint32 width, uint32 height) -> Window
```

Tạo cửa sổ mới.

**Parameters:**
- `title`: Tiêu đề cửa sổ
- `width**: Chiều rộng
- `height**: Chiều cao

**Returns:**
- `Window`: Window handle

#### run_window

```inoto
func run_window(Window window) -> void
```

Chạy vòng lặp sự kiện cửa sổ.

**Parameters:**
- `window`: Window handle

#### close_window

```inoto
func close_window(Window window) -> void
```

Đóng cửa sổ.

**Parameters:**
- `window`: Window handle

### Component API

#### create_button

```inoto
func create_button(string text) -> Button
```

Tạo button.

**Parameters:**
- `text**: Text hiển thị

**Returns:**
- `Button`: Button handle

#### create_label

```inoto
func create_label(string text) -> Label
```

Tạo label.

**Parameters:**
- `text**: Text hiển thị

**Returns:**
- `Label`: Label handle

#### add_component

```inoto
func add_component(Window window, Component component) -> void
```

Thêm component vào cửa sổ.

**Parameters:**
- `window**: Window handle
- `component**: Component handle

## 3D BOX Engine API

### Model Loading

#### load_obj

```inoto
func load_obj(string file_path) -> Model3D
```

Tải model 3D từ file .obj.

**Parameters:**
- `file_path`: Đường dẫn file .obj

**Returns:**
- `Model3D`: Model handle

#### load_json

```inoto
func load_json(string json_data) -> Model3D
```

Tải model 3D từ JSON (Three.js format).

**Parameters:**
- `json_data`: Dữ liệu JSON

**Returns:**
- `Model3D`: Model handle

### Compilation

#### compile_to_ki

```inoto
func compile_to_ki(Model3D model, string output_path) -> void
```

Biên dịch model sang file .ki.

**Parameters:**
- `model`: Model handle
- `output_path`: Đường dẫn file output

#### compile_to_ko

```inoto
func compile_to_ko(Model3D model, string output_path) -> void
```

Biên dịch model sang file .ko.

**Parameters:**
- `model`: Model handle
- `output_path**: Đường dẫn file output

## Minecraft Launcher API

### Configuration

#### create_config

```inoto
func create_config() -> MinecraftConfig
```

Tạo cấu hình Minecraft mặc định.

**Returns:**
- `MinecraftConfig`: Cấu hình Minecraft

#### setup_minecraft_directory

```inoto
func setup_minecraft_directory() -> string
```

Thiết lập thư mục .minecraft.

**Returns:**
- `string`: Đường dẫn thư mục .minecraft

### Launching

#### launch

```inoto
func launch(MinecraftConfig config) -> void
```

Khởi chạy Minecraft.

**Parameters:**
- `config`: Cấu hình Minecraft

#### download_version

```inoto
func download_version(MinecraftConfig config, string version) -> VersionInfo
```

Tải Minecraft version.

**Parameters:**
- `config`: Cấu hình Minecraft
- `version`: Version cần tải

**Returns:**
- `VersionInfo`: Thông tin version

## Network API

### Server

#### create_server_socket

```inoto
func create_server_socket(string host, uint16 port, uint32 max_connections) -> hyper_pointer
```

Tạo server socket.

**Parameters:**
- `host`: Host address
- `port**: Port number
- `max_connections**: Số kết nối tối đa

**Returns:**
- `hyper_pointer`: Socket handle

#### start_server_loop

```inoto
func start_server_loop(hyper_pointer socket, hyper_pointer handler) -> void
```

Bắt đầu vòng lặp server.

**Parameters:**
- `socket**: Socket handle
- `handler**: Hàm xử lý kết nối

### Client

#### create_client_socket

```inoto
func create_client_socket(string host, uint16 port) -> hyper_pointer
```

Tạo client socket.

**Parameters:**
- `host**: Server address
- `port**: Server port

**Returns:**
- `hyper_pointer`: Socket handle

#### connect

```inoto
func connect(hyper_pointer socket) -> void
```

Kết nối đến server.

**Parameters:**
- `socket**: Socket handle

#### send_data

```inoto
func send_data(hyper_pointer socket, string data) -> void
```

Gửi dữ liệu.

**Parameters:**
- `socket**: Socket handle
- `data**: Dữ liệu cần gửi

#### receive_data

```inoto
func receive_data(hyper_pointer socket) -> string
```

Nhận dữ liệu.

**Parameters:**
- `socket**: Socket handle

**Returns:**
- `string`: Dữ liệu đã nhận

## Error Codes

### Memory Errors
- `ERR_MEM_ALLOC_FAILED`: Cấp phát bộ nhớ thất bại
- `ERR_MEM_INVALID_POINTER`: Con trỏ không hợp lệ
- `ERR_MEM_OUT_OF_BOUNDS`: Truy cập ngoài vùng bộ nhớ

### Hardware Errors
- `ERR_HARDWARE_NOT_FOUND`: Phần cứng không tìm thấy
- `ERR_HARDWARE_INIT_FAILED`: Khởi tạo phần cứng thất bại
- `ERR_HARDWARE_UNSUPPORTED`: Phần cứng không được hỗ trợ

### GPU Errors
- `ERR_GPU_NOT_AVAILABLE`: GPU không có sẵn
- `ERR_GPU_OUT_OF_MEMORY`: GPU hết bộ nhớ
- `ERR_GPU_COMPUTE_ERROR`: Lỗi tính toán GPU

### Network Errors
- `ERR_NET_CONNECTION_FAILED`: Kết nối thất bại
- `ERR_NET_TIMEOUT`: Timeout
- `ERR_NET_INVALID_ADDRESS`: Địa chỉ không hợp lệ

---

**Generated with [Devin](https://devin.ai)**