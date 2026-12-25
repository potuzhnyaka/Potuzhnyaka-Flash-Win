# ⚡ Potuzhnyaka Flash (windows version)

A lightweight, fast, and user-friendly GUI utility built with **C++** and **Qt6** for flashing and managing Android devices via **ADB** and **Fastboot** on Linux — without memorizing long terminal commands.

---

## ✨ Features

* **One-Click Linux Environment Setup:** Automatically detects your package manager (`apt`, `pacman`, or `dnf`) to install `adb` & `fastboot`, and configures universal `udev` rules for major Android brands (Google, Xiaomi, Samsung, OnePlus, Motorola, Nothing, Huawei, etc.).
* **ADB Tools:** Check connected devices, reboot to Bootloader or Recovery, and flash `.zip` packages via `adb sideload`.
* **Fastboot Flashing:** Flash `boot`, `init_boot`, `recovery`, `super`, and `vbmeta` (with `--disable-verity --disable-verification` flags) using a simple file picker.
* **Bootloader Control:** Unlock or lock your bootloader with built-in safety confirmation prompts.
* **Real-Time Console & Process Control:** Live color-coded output log and a **Stop Current Command** button to safely terminate hung `fastboot` or `adb` processes.

---

## ⚠️ Disclaimer

Flashing firmware images and unlocking/locking the bootloader carries inherent risks and may void your warranty or wipe all user data. **Always double-check that the `.img` files match your exact device codename.** The author (`Potuzhnyaka`) is not responsible for bricked devices or lost data.

---

## 📄 License

This project is licensed under the **MIT License** — feel free to use, modify, and distribute it.

## 🙏 Acknowledgments

* Built with architecture, C++/Qt6 implementation, and documentation assistance from **Gemini (Google)**.

## ⚠️Bug report
My discord
  ```TworkerPiece```
