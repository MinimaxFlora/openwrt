<div align="center">

<p align="center">
  <img src="assets/banner.jpg" alt="ZeroWrt">
</p>

[简体中文](README_zh.md) · [繁體中文](README_zh_TW.md) · [English](README.md) · [日本語](README_ja.md) · [한국어](README_ko.md)

</div>

# ZeroWrt 项目

ZeroWrt 是 [OpenWrt](https://openwrt.org) 的一个分支，为 x86/64 提供 Linux 7.4 测试内核、BBRv3 支持、额外的树外驱动，以及面向中国大陆用户的本地化修改。<br/>
与上游相比，我们允许使用（无法合入上游的）修改/补丁，以提供更好的功能/性能/支持。默认 `kernel-7.4` 分支将 Linux 7.4 正式版内核适配为 x86/64 测试内核；其他目标保持上游内核。

默认登陆地址：http://10.0.0.1，用户名：__root__，密码：_无_。

## 下载
已编译的固件镜像面向 x86/64，带有可作为家庭路由器使用的软件包选择。固件由 OpenWrt-Action 编译仓库构建并发布。

- [OpenWrt-Action Releases](https://github.com/MinimaxFlora/OpenWrt-Action/releases)

仅支持 x86/64 目标。刷机前请阅读发布说明，或查阅下方支持资源。

## 开发
要编译自己的固件，你需要 GNU/Linux、BSD 或 macOS 系统（需要区分大小写的文件系统）。Cygwin 因缺乏区分大小写的文件系统而不受支持。<br/>

  ### 要求
  编译本项目推荐 Debian 11。需要使用 AMD64 架构的 CPU，至少 4GB 内存和 25GB 可用磁盘空间。确保 __Internet__ 可访问。

  编译 ZeroWrt 需要以下工具，包名因发行版而异。

  - 以下是 Debian/Ubuntu 用户的示例：<br/>
    - 方法 1：
      <details>
        <summary>通过 APT 安装依赖</summary>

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
    - 方法 2：
      ```bash
      sudo bash -c 'bash <(curl -s https://build-scripts.tatalvpai.vip/init_build_environment.sh)'
      ```

  注意：
  - 以普通用户执行所有操作，不要使用 root，不要使用 sudo。
  - 使用其他架构的 CPU 应该也能编译 ZeroWrt，但需要更多补丁——不提供任何保证。
  - PATH 或工作目录中**不得**有空格或非 ASCII 字符。
  - 如果你使用 Windows Subsystem for Linux（WSL），需要从 PATH 中移除 Windows 目录，请参阅 [Build system setup WSL](https://openwrt.org/docs/guide-developer/build-system/wsl) 文档。
  - **不**推荐使用 macOS 作为编译主机。不提供任何保证。可参阅 [Build system setup macOS](https://openwrt.org/docs/guide-developer/build-system/buildroot.exigence.macosx) 文档获取提示。
  - 更多详情请参阅 [Build system setup](https://openwrt.org/docs/guide-developer/build-system/install-buildsystem) 文档。

  ### 快速开始
  1. 运行 `git clone -b kernel-7.4 --single-branch --filter=blob:none https://github.com/zerowrt/zerowrt` 克隆源代码。
  2. 运行 `cd zerowrt` 进入源码目录。
  3. 运行 `./scripts/feeds update -a` 获取 feeds.conf / feeds.conf.default 中定义的全部最新软件包定义。
  4. 运行 `./scripts/feeds install -a` 将获取的软件包符号链接安装到 package/feeds/。
  5. 运行 `make menuconfig` 选择工具链、目标系统与固件软件包配置。选择 x86/64 目标并启用 `CONFIG_TESTING_KERNEL=y` 以使用 Linux 7.4 测试内核。
  6. 运行 `make` 编译固件。这会下载全部源码、构建交叉编译工具链，并为目标系统交叉编译 GNU/Linux 内核与所有选定的应用程序。

  ### 相关仓库
  主仓库使用多个子仓库管理不同类别的软件包。如果你想开发 Web 界面或为 ZeroWrt 移植软件包，请在下方找到合适的仓库。
  - [LuCI Web Interface](https://github.com/MinimaxFlora/luci): 通过 Web 浏览器控制设备的现代模块化界面。
  - [ZeroWrt Packages](https://github.com/MinimaxFlora/packages): 移植软件包的社区仓库。
  - [ZeroWrt Telephony](https://github.com/MinimaxFlora/telephony): 电话相关软件包。
  - [OpenWrt Routing](https://github.com/openwrt/routing): 专注于（mesh）路由的软件包。
  - [OpenWrt Video](https://github.com/openwrt/video): 专注于显示服务器与客户端（Xorg 和 Wayland）的软件包。
  - [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action): 编译 x86/64 固件并发布 release 的 GitHub Actions 编译仓库。

## 支持信息
ZeroWrt 目前仅支持 x86/64 目标。内核适配说明见 [docs/kernel-7.4.md](docs/kernel-7.4.md)。
  ### 文档
  - [快速入门指南](https://openwrt.org/docs/guide-quick-start/start)
  - [用户指南](https://openwrt.org/docs/guide-user/start)
  - [开发者文档](https://openwrt.org/docs/guide-developer/start)
  - [技术参考](https://openwrt.org/docs/techref/start)

  ### 支持社区
  - 问题与功能请求：[GitHub Issues](https://github.com/zerowrt/zerowrt/issues)。

## 许可证
ZeroWrt 以 [GPL-2.0-only](https://spdx.org/licenses/GPL-2.0-only.html) 许可证发布。

## 致谢
感谢 [OpenWrt](https://openwrt.org) 项目与所有上游贡献者。
