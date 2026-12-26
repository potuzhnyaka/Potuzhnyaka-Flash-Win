# ⚡ Potuzhnyaka Flash (Windows Version)

A fast, lightweight desktop app written in **C++** and **Qt6** for servicing and flashing Android phones on **Windows 10/11** via **ADB** and **Fastboot** — no manual command-line typing required.

## ✨ Features

* **Ready Out of the Box:** Bundles official Android `platform-tools` (`adb.exe` and `fastboot.exe`), so you don't need to configure system `PATH` variables manually.
* **ADB Management:** Detect connected devices, reboot straight into Bootloader or Recovery, and install `.zip` updates using `adb sideload`.
* **Fastboot Partition Flashing:** Select and flash `.img` files (`boot`, `init_boot`, `recovery`, `super`, and `vbmeta` with verity/verification disabled) through a clean file dialog.
* **Bootloader Unlock & Lock:** Safely unlock or relock your device's bootloader with built-in confirmation dialogs.
* **Live Output & Process Control:** Color-coded real-time terminal log with an emergency **Stop Current Command** button to abort stuck operations.

## 🚀 Quick Start

1. Go to the **Releases** page and download the latest Windows archive or installer.
2. Extract the archive (or run the installer) and launch `PotuzhnyakaFlash.exe`.
3. *(Optional)* Make sure the **Google USB Driver** (or your phone manufacturer's OEM Fastboot/ADB drivers) is installed in Windows Device Manager so your device is recognized properly.

## 🛠 Building from Source

### Prerequisites
* Windows 10 or Windows 11 (64-bit)
* **CMake** (3.16+)
* **Qt6** (`qtbase` with MinGW or MSVC toolchain)
* *(Optional)* **Inno Setup** if you want to package the app using `installer.iss`

### Compile Steps

```powershell
git clone https://github.com
cd Potuzhnyaka-Flash-Win
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Make sure the `platform-tools` folder and required Qt6 DLLs (via `windeployqt`) are placed alongside the compiled executable.

## ⚠ Disclaimer

Modifying partitions or changing bootloader states carries inherent risks, including permanent data loss or bricking your device, and may void your warranty. **Verify that every `.img` file matches your exact device model and codename before flashing.** The developer is not liable for any damage caused by improper use.

## 📄 License

Distributed under the **Apache-2.0 License**. See the `LICENSE` file for details.

## 🌐 Community & Bug Reports

* **Telegram Channel:** [Join here]([https://t.me](https://t.me/+Mk7rCP_ytk0xN2Ji))
* **Bug Reports & Feedback:** Reach out on Discord (`TworkerPiece`) or send a direct message via the Telegram channel.

## 🙏 Acknowledgments

* Built with architecture, C++/Qt6 code, and documentation assistance from **Gemini (Google)**.
