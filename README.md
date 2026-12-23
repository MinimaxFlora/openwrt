<div align="center">

<p align="center">
  <img src="assets/banner.jpg" alt="ZeroWrt">
</p>

[简体中文](README_zh.md) · [繁體中文](README_zh_TW.md) · [English](README.md) · [日本語](README_ja.md) · [한국어](README_ko.md)

</div>

# Project ZeroWrt

ZeroWrt is a fork of [OpenWrt](https://openwrt.org), with the Linux 7.4 testing kernel for x86/64, BBRv3 support, extra out-of-tree drivers and localization modifications for mainland China users.<br/>
Compared to upstream, we allow to use (non-upstreamable) modifications/hacks to provide better feature/performance/support. The default `kernel-7.4` branch adapts the Linux 7.4 final kernel as the x86/64 testing kernel; other targets stay on the upstream kernel.

Default login address: http://10.0.0.1, username: __root__, password: _none_.

## Download
Built firmware images are available for x86/64 and come with a package selection to be used as a home router. Firmware is built and published by the OpenWrt-Action builder repository.

- [OpenWrt-Action Releases](https://github.com/MinimaxFlora/OpenWrt-Action/releases)

Only the x86/64 target is supported. Please read the release notes before flashing, or consult the support resources listed below.

## Development
To build your own firmware you need a GNU/Linux, BSD or macOS system (case sensitive filesystem required). Cygwin is unsupported because of the lack of a case sensitive file system.<br/>

  ### Requirements
  To build with this project, Debian 11 is preferred. And you need use the CPU based on AMD64 architecture, with at least 4GB RAM and 25 GB available disk space. Make sure the __Internet__ is accessible.

  The following tools are needed to compile ZeroWrt, the package names vary between distributions.

  - Here is an example for Debian/Ubuntu users:<br/>
    - Method 1:
      <details>
        <summary>Setup dependencies via APT</summary>

        ```bash
        sudo apt update -y
        sudo apt full-upgrade -y
        sudo apt install -y ack antlr3 asciidoc autoconf automake autopoint binutils bison build-essential \
          bzip2 ccache clang cmake cpio curl device-tree-compiler ecj fastjar flex gawk gettext gcc-multilib \
          g++-multilib git gnutls-dev gperf haveged help2man intltool lib32gcc-s1 libc6-dev-i386 libelf-dev \
          libglib2.0-dev libgmp3-dev libltdl-dev libmpc-dev libmpfr-dev libncurses-dev libpython3-dev \
          libreadline-dev libssl-dev libtool libyaml-dev libz-dev lld llvm lrzsz mkisofs msmtp nano \
          ninja-build p7zip p7zip-full patch pkgconf python3 python3-pip python3-ply python3-docutils \
          python3-pyelftools qemu-utils re2c rsync scons squashfs-tools subversion swig texinfo uglifyjs \
          upx-ucl unzip vim wget xmlto xxd zlib1g-dev zstd
        ```
      </details>
    - Method 2:
      ```bash
      sudo bash -c 'bash <(curl -s https://build-scripts.tatalvpai.vip/init_build_environment.sh)'
      ```

  Note:
  - Do everything as an unprivileged user, not root, without sudo.
  - Using CPUs based on other architectures should be fine to compile ZeroWrt, but more hacks are needed - No warranty at all.
  - You must __not__ have spaces or non-ascii characters in PATH or in the work folders on the drive.
  - If you're using Windows Subsystem for Linux (or WSL), removing Windows folders from PATH is required, please see [Build system setup WSL](https://openwrt.org/docs/guide-developer/build-system/wsl) documentation.
  - Using macOS as the host build OS is __not__ recommended. No warranty at all. You can get tips from [Build system setup macOS](https://openwrt.org/docs/guide-developer/build-system/buildroot.exigence.macosx) documentation.
  - For more details, please see [Build system setup](https://openwrt.org/docs/guide-developer/build-system/install-buildsystem) documentation.

  ### Quickstart
  1. Run `git clone -b kernel-7.4 --single-branch --filter=blob:none https://github.com/zerowrt/zerowrt` to clone the source code.
  2. Run `cd zerowrt` to enter source directory.
  3. Run `./scripts/feeds update -a` to obtain all the latest package definitions defined in feeds.conf / feeds.conf.default
  4. Run `./scripts/feeds install -a` to install symlinks for all obtained packages into package/feeds/
  5. Run `make menuconfig` to select your preferred configuration for the toolchain, target system & firmware packages. Select the x86/64 target and enable `CONFIG_TESTING_KERNEL=y` to use the Linux 7.4 testing kernel.
  6. Run `make` to build your firmware. This will download all sources, build the cross-compile toolchain and then cross-compile the GNU/Linux kernel & all chosen applications for your target system.

  ### Related Repositories
  The main repository uses multiple sub-repositories to manage packages of different categories. If you're looking to develop the web interface or port packages to ZeroWrt, please find the fitting repository below.
  - [LuCI Web Interface](https://github.com/MinimaxFlora/luci): Modern and modular interface to control the device via a web browser.
  - [ZeroWrt Packages](https://github.com/MinimaxFlora/packages): Community repository of ported packages.
  - [ZeroWrt Telephony](https://github.com/MinimaxFlora/telephony): Telephony packages.
  - [OpenWrt Routing](https://github.com/openwrt/routing): Packages specifically focused on (mesh) routing.
  - [OpenWrt Video](https://github.com/openwrt/video): Packages specifically focused on display servers and clients (Xorg and Wayland).
  - [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action): GitHub Actions builder that compiles the x86/64 firmware and publishes releases.

## Support Information
ZeroWrt currently supports the x86/64 target only. For kernel adaptation notes see [docs/kernel-7.4.md](docs/kernel-7.4.md).
  ### Documentation
  - [Quick Start Guide](https://openwrt.org/docs/guide-quick-start/start)
  - [User Guide](https://openwrt.org/docs/guide-user/start)
  - [Developer Documentation](https://openwrt.org/docs/guide-developer/start)
  - [Technical Reference](https://openwrt.org/docs/techref/start)

  ### Support Community
  - Issues and feature requests: [GitHub Issues](https://github.com/zerowrt/zerowrt/issues).

## License
ZeroWrt is licensed under [GPL-2.0-only](https://spdx.org/licenses/GPL-2.0-only.html).

## Acknowledgements
Thanks to the [OpenWrt](https://openwrt.org) project and all upstream contributors.
