<div align="center">

<p align="center">
  <img src="assets/banner.jpg" alt="ZeroWrt">
</p>

[简体中文](README_zh.md) · [繁體中文](README_zh_TW.md) · [English](README.md) · [日本語](README_ja.md) · [한국어](README_ko.md)

</div>

# ZeroWrt 專案

ZeroWrt 是 [OpenWrt](https://openwrt.org) 的一個分支，為 x86/64 提供 Linux 7.4 測試核心、BBRv3 支援、額外的樹外驅動，以及面向中國大陸使用者的在地化修改。<br/>
與上游相比，我們允許使用（無法合入上游的）修改/補丁，以提供更好的功能/效能/支援。預設 `kernel-7.4` 分支將 Linux 7.4 正式版核心適配為 x86/64 測試核心；其他目標保持上游核心。

預設登入位址：http://10.0.0.1，使用者名稱：__root__，密碼：_無_。

## 下載
已編譯的韌體映像面向 x86/64，帶有可作為家庭路由器使用的套件選擇。韌體由 OpenWrt-Action 編譯倉庫建置並發布。

- [OpenWrt-Action Releases](https://github.com/MinimaxFlora/OpenWrt-Action/releases)

僅支援 x86/64 目標。刷機前請閱讀發布說明，或查閱下方支援資源。

## 開發
要編譯自己的韌體，你需要 GNU/Linux、BSD 或 macOS 系統（需要區分大小寫的檔案系統）。Cygwin 因缺乏區分大小寫的檔案系統而不受支援。<br/>

  ### 要求
  編譯本專案推薦 Debian 11。需要使用 AMD64 架構的 CPU，至少 4GB 記憶體和 25GB 可用磁碟空間。確保 __Internet__ 可存取。

  編譯 ZeroWrt 需要以下工具，套件名稱因發行版而異。

  - 以下是 Debian/Ubuntu 使用者的範例：<br/>
    - 方法 1：
      <details>
        <summary>透過 APT 安裝相依套件</summary>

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
  - 以一般使用者執行所有操作，不要使用 root，不要使用 sudo。
  - 使用其他架構的 CPU 應該也能編譯 ZeroWrt，但需要更多補丁——不提供任何保證。
  - PATH 或工作目錄中**不得**有空格或非 ASCII 字元。
  - 如果你使用 Windows Subsystem for Linux（WSL），需要從 PATH 中移除 Windows 目錄，請參閱 [Build system setup WSL](https://openwrt.org/docs/guide-developer/build-system/wsl) 文件。
  - **不**推薦使用 macOS 作為編譯主機。不提供任何保證。可參閱 [Build system setup macOS](https://openwrt.org/docs/guide-developer/build-system/buildroot.exigence.macosx) 文件取得提示。
  - 更多詳情請參閱 [Build system setup](https://openwrt.org/docs/guide-developer/build-system/install-buildsystem) 文件。

  ### 快速開始
  1. 執行 `git clone -b kernel-7.4 --single-branch --filter=blob:none https://github.com/zerowrt/zerowrt` 複製原始碼。
  2. 執行 `cd zerowrt` 進入原始碼目錄。
  3. 執行 `./scripts/feeds update -a` 取得 feeds.conf / feeds.conf.default 中定義的全部最新套件定義。
  4. 執行 `./scripts/feeds install -a` 將取得的套件符號連結安裝到 package/feeds/。
  5. 執行 `make menuconfig` 選擇工具鏈、目標系統與韌體套件設定。選擇 x86/64 目標並啟用 `CONFIG_TESTING_KERNEL=y` 以使用 Linux 7.4 測試核心。
  6. 執行 `make` 編譯韌體。這會下載全部原始碼、建置交叉編譯工具鏈，並為目標系統交叉編譯 GNU/Linux 核心與所有選定的應用程式。

  ### 相關倉庫
  主倉庫使用多個子倉庫管理不同類別的套件。如果你想開發 Web 介面或為 ZeroWrt 移植套件，請在下方找到合適的倉庫。
  - [LuCI Web Interface](https://github.com/MinimaxFlora/luci): 透過 Web 瀏覽器控制裝置的現代模組化介面。
  - [ZeroWrt Packages](https://github.com/MinimaxFlora/packages): 移植套件的社群倉庫。
  - [ZeroWrt Telephony](https://github.com/MinimaxFlora/telephony): 電話相關套件。
  - [OpenWrt Routing](https://github.com/openwrt/routing): 專注於（mesh）路由的套件。
  - [OpenWrt Video](https://github.com/openwrt/video): 專注於顯示伺服器與用戶端（Xorg 和 Wayland）的套件。
  - [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action): 編譯 x86/64 韌體並發布 release 的 GitHub Actions 編譯倉庫。

## 支援資訊
ZeroWrt 目前僅支援 x86/64 目標。核心適配說明見 [docs/kernel-7.4.md](docs/kernel-7.4.md)。
  ### 文件
  - [快速入門指南](https://openwrt.org/docs/guide-quick-start/start)
  - [使用者指南](https://openwrt.org/docs/guide-user/start)
  - [開發者文件](https://openwrt.org/docs/guide-developer/start)
  - [技術參考](https://openwrt.org/docs/techref/start)

  ### 支援社群
  - 問題與功能請求：[GitHub Issues](https://github.com/zerowrt/zerowrt/issues)。

## 授權條款
ZeroWrt 以 [GPL-2.0-only](https://spdx.org/licenses/GPL-2.0-only.html) 授權條款發布。

## 致謝
感謝 [OpenWrt](https://openwrt.org) 專案與所有上游貢獻者。
