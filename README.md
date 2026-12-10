
# infoip

A lightweight C++20 application for Linux that detects local network interfaces and displays their IP addresses, including interface status and address type. It also retrieves external public IP information using online services.

## Features Included

- [x] Detect loopback interfaces.
- [x] Detect active and inactive network interfaces.
- [x] Display all local IP addresses and their types (IPv4 or IPv6).
- [x] Display MAC address by interface.
- [x] Retrieve external public IP addresses using online services.
- [x] Support fallback providers when the primary external IP service is unavailable.
- [x] Export IP information in JSON format.
- [x] Support command-line options for selecting displayed information and JSON export.
- [x] Support custom JSON output filenames.

## Requirements

- C++20 compatible compiler (GCC or Clang).
- CMake 3.25 or later.
- GNU Make or another supported build tool.
- libcurl development library.
- Internet connection for downloading dependencies and retrieving external IP information.

### Dependencies

The project uses the following libraries:

| Dependency | Purpose | Installation |
| --- | --- | --- |
| CMake | Build system configuration | System package manager |
| GCC / Clang | C++ compiler | System package manager |
| libcurl | HTTP/HTTPS requests | System package manager |
| CLI11 | Command-line argument parsing | CMake FetchContent |
| nlohmann-json | JSON serialization | CMake FetchContent |

**Note:** CLI11 and nlohmann-json are automatically downloaded and configured by CMake through FetchContent. There is no need to install them separately.

## Supported Operating Systems

The application is developed primarily for Linux and supports native compilation on the following distributions:

- Arch Linux
- EndeavourOS
- Debian
- Ubuntu
- Fedora

## Dependencies Installation

### Arch Linux / EndeavourOS

Update the system and install the required packages:

```bash
sudo pacman -Syu

sudo pacman -S --needed \
    base-devel \
    cmake \
    git \
    curl \
    lld
```

The installed packages provide:

| Package | Description |
| --- | --- |
| `base-devel` | Essential build tools, including GCC and Make. |
| `cmake` | Build system configuration. |
| `git` | Required by CMake FetchContent to download dependencies. |
| `curl` | libcurl library and development files. |
| `lld` | Optional LLVM linker. |

### Debian

Update the package index and install the required packages:

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    git \
    libcurl4-openssl-dev
```

The installed packages provide:

| Package | Description |
| --- | --- |
| `build-essential` | Essential build tools, including GCC and Make. |
| `cmake` | Build system configuration. |
| `git` | Required by CMake FetchContent to download dependencies. |
| `libcurl4-openssl-dev` | libcurl development library and headers. |

### Ubuntu

Update the package index and install the required packages:

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    git \
    libcurl4-openssl-dev
```

The installed packages provide:

| Package | Description |
| --- | --- |
| `build-essential` | Essential build tools, including GCC and Make. |
| `cmake` | Build system configuration. |
| `git` | Required by CMake FetchContent to download dependencies. |
| `libcurl4-openssl-dev` | libcurl development library and headers. |

### Fedora

Install the required packages:

```bash
sudo dnf install -y \
    gcc-c++ \
    make \
    cmake \
    git \
    libcurl-devel
```

The installed packages provide:

| Package | Description |
| --- | --- |
| `gcc-c++` | GNU C++ compiler. |
| `make` | Build tool. |
| `cmake` | Build system configuration. |
| `git` | Required by CMake FetchContent to download dependencies. |
| `libcurl-devel` | libcurl development library and headers. |

## Building

### 1. Clone the repository

```bash
git clone <repository-url>
cd <repository-directory>
```

### 2. Configure the project

Generate the build files using CMake:

```bash
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

CMake automatically downloads and configures CLI11 and nlohmann-json using FetchContent.

**Note:** An internet connection is required during the first configuration to download these dependencies.

### 3. Compile the application

Build the project using all available CPU cores:

```bash
cmake --build build -j$(nproc)
```

The executable will be generated at:

```text
build/infoip
```

## Running

Run the application from the project root directory:

```bash
./build/infoip
```

### Command-line Options

| Option | Description |
| --- | --- |
| `-i, --interfaces` | Display local network interfaces. |
| `-e, --external` | Display external IP information. |
| `-j, --json` | Export information in JSON format. |
| `-o, --output` | Specify the JSON output filename. |
| `-h, --help` | Display help information. |

**Examples:**

Display all information:

```bash
./build/infoip
```

Display only local network interfaces:

```bash
./build/infoip -i
```

Display only external IP information:

```bash
./build/infoip -e
```

Export all information to JSON (default filename is infoip.json):

```bash
./build/infoip -j
```

Export information using a custom filename:

```bash
./build/infoip -j -o network-info.json
```

Display available command-line options:

```bash
./build/infoip --help
```

## External IP Information

The application retrieves external IP information through online services.

Supported providers:

- [IPWho.is](https://ipwho.is/)
- [IPinfo](https://ipinfo.io/json)

The application attempts to use an alternative provider if the primary service is unavailable.

**Note:** The external IP address represents the public address observed by the remote service. It may differ from the local IP addresses assigned to network interfaces, especially when using NAT, VPNs, or proxies.

## Development

The project uses:

- **C++20** as the programming language standard.
- **CMake 3.25+** as the build system.
- **libcurl** for HTTP/HTTPS requests.
- **CLI11** for command-line argument parsing.
- **nlohmann-json** for JSON serialization.
- **CMake FetchContent** for managing external dependencies.

### Compiler Warning Flags

The following compiler warning flags are enabled:

- `-Wall`
- `-Wextra`
- `-Wpedantic`
- `-Wconversion`

### Compilation Database

CMake generates a compilation database for use with development tools such as clangd.

The file is generated at:

```text
build/compile_commands.json
```

To regenerate it:

```bash
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

## License

See the LICENSE file for details.
