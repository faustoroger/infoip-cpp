# infoip

A lightweight C++20 application for Linux that detects local network interfaces and displays their IP addresses, including interface status and address type. It also retrieves external public IP information using online services.

## Features Included

- [x]Detect loopback interfaces.
- [x]Detect active and inactive network interfaces.
- [x]Display all local IP addresses and their types (IPv4 or IPv6).
- [x]Display MAC address by interface.
- [x]Retrieve external public IP addresses using online services.
- [x]Support fallback providers when the primary external IP service is unavailable.
- [x]Export all IP addresses in JSON format.
- [x]Add command-line option for export data in JSON format.

## Planned Features

- [ ]Add command-line options for customizing output.
- [ ]Add unit tests.
- [ ]Add Docker support for running the application on other Linux distributions and operating systems.

## Requirements

- C++20 compatible compiler (GCC or Clang).
- CMake 3.25 or later.
- GNU Make or another supported build tool.
- libcurl.
- nlohmann-json.
- LLVM LLD linker.

## Supported Operating Systems

- Arch Linux
- EndeavourOS

For other operating systems and Linux distributions, Docker support is planned.

## Dependencies Installation

### Arch Linux / EndeavourOS

Update the system and install the required packages:

```bash
sudo pacman -Syu

sudo pacman -S --needed \
    base-devel \
    cmake \
    curl \
    nlohmann-json \
    lld
```

The installed packages provide:

| Package | Description |
| --- | --- |
| `base-devel` | Essential build tools, including GCC and Make. |
| `cmake` | Build system configuration. |
| `curl` | libcurl library for HTTP/HTTPS requests. |
| `nlohmann-json` | JSON parsing and serialization library for C++. |
| `lld` | LLVM linker used during the linking stage. |

## Building

### 1\. Clone the repository

```bash
git clone <repository-url>
cd <repository-directory>
```

### 2\. Configure the project

Generate the build files using CMake:

```bash
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

### 3\. Compile the application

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

## External IP Information

The application retrieves external IP information through online services.

Supported providers:

- [IPWho.is](<https://ipwho.is/>)
- [IPinfo](<https://ipinfo.io/json>)

The application attempts to use an alternative provider if the primary service is unavailable.

**Note:** The external IP address represents the public address observed by the remote service. It may differ from the local IP addresses assigned to network interfaces, especially when using NAT, VPNs, or proxies.

## Development

The project uses:

- **C++20** as the programming language standard.
- **CMake 3.25+** as the build system.
- **libcurl** for HTTP/HTTPS requests.
- **nlohmann-json** for JSON parsing.
- **LLD** as the linker.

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
