<div align="center">

<p align="center">
  <img src="assets/banner.jpg" alt="ZeroWrt">
</p>

[简体中文](README_zh.md) · [繁體中文](README_zh_TW.md) · [English](README.md) · [日本語](README_ja.md) · [한국어](README_ko.md)

</div>

# ZeroWrt プロジェクト

ZeroWrt は [OpenWrt](https://openwrt.org) のフォークで、x86/64 向け Linux 7.4 テストカーネル、BBRv3 サポート、追加のアウトオブツリードライバ、中国本土ユーザー向けのローカライズ変更を提供します。<br/>
上流と比較して、より良い機能/性能/サポートを提供するために（上流に取り込めない）変更/ハックの使用を許可します。デフォルトの `kernel-7.4` ブランチは Linux 7.4 正式版カーネルを x86/64 テストカーネルとして適応し、他のターゲットは上流カーネルのままです。

デフォルトのログインアドレス：http://10.0.0.1、ユーザー名：__root__、パスワード：_なし_。

## ダウンロード
ビルド済みファームウェアイメージは x86/64 向けに提供され、ホームルーターとして使えるパッケージ選択が含まれます。ファームウェアは OpenWrt-Action ビルダーリポジトリでビルド・公開されます。

- [OpenWrt-Action Releases](https://github.com/MinimaxFlora/OpenWrt-Action/releases)

サポート対象は x86/64 のみです。書き込む前にリリースノートを読むか、以下のサポートリソースを参照してください。

## 開発
自分のファームウェアをビルドするには GNU/Linux、BSD、または macOS システム（大文字小文字を区別するファイルシステムが必要）が必要です。Cygwin は大文字小文字を区別するファイルシステムがないためサポートされません。<br/>

  ### 要件
  このプロジェクトのビルドには Debian 11 が推奨されます。AMD64 アーキテクチャの CPU、少なくとも 4GB の RAM と 25GB の空きディスク容量が必要です。__Internet__ にアクセスできることを確認してください。

  ZeroWrt のコンパイルには以下のツールが必要で、パッケージ名はディストリビューションによって異なります。

  - Debian/Ubuntu ユーザー向けの例：<br/>
    - 方法 1：
      <details>
        <summary>APT で依存関係をセットアップ</summary>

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
  - すべて通常ユーザーとして実行し、root や sudo を使わないでください。
  - 他のアーキテクチャの CPU でも ZeroWrt をコンパイルできるはずですが、より多くのハックが必要です。保証は一切ありません。
  - PATH や作業フォルダにスペースや非 ASCII 文字を**含めてはいけません**。
  - Windows Subsystem for Linux（WSL）を使う場合は、PATH から Windows フォルダを削除する必要があります。[Build system setup WSL](https://openwrt.org/docs/guide-developer/build-system/wsl) ドキュメントを参照してください。
  - macOS をホストビルド OS として使うことは**推奨されません**。保証は一切ありません。[Build system setup macOS](https://openwrt.org/docs/guide-developer/build-system/buildroot.exigence.macosx) ドキュメントからヒントを得られます。
  - 詳細は [Build system setup](https://openwrt.org/docs/guide-developer/build-system/install-buildsystem) ドキュメントを参照してください。

  ### クイックスタート
  1. `git clone -b kernel-7.4 --single-branch --filter=blob:none https://github.com/zerowrt/zerowrt` を実行してソースコードをクローンします。
  2. `cd zerowrt` を実行してソースディレクトリに入ります。
  3. `./scripts/feeds update -a` を実行して、feeds.conf / feeds.conf.default で定義された最新のパッケージ定義をすべて取得します。
  4. `./scripts/feeds install -a` を実行して、取得したすべてのパッケージのシンボリックリンクを package/feeds/ にインストールします。
  5. `make menuconfig` を実行して、ツールチェーン、ターゲットシステム、ファームウェアパッケージの設定を選択します。x86/64 ターゲットを選択し、`CONFIG_TESTING_KERNEL=y` を有効にして Linux 7.4 テストカーネルを使用します。
  6. `make` を実行してファームウェアをビルドします。すべてのソースをダウンロードし、クロスコンパイルツールチェーンをビルドして、ターゲットシステム向けに GNU/Linux カーネルと選択したすべてのアプリケーションをクロスコンパイルします。

  ### 関連リポジトリ
  メインリポジトリはカテゴリごとに複数のサブリポジトリを使ってパッケージを管理します。Web インターフェースを開発したり ZeroWrt にパッケージを移植したりする場合は、以下から適切なリポジトリを見つけてください。
  - [LuCI Web Interface](https://github.com/MinimaxFlora/luci): Web ブラウザでデバイスを制御するモダンでモジュラーなインターフェース。
  - [ZeroWrt Packages](https://github.com/MinimaxFlora/packages): 移植パッケージのコミュニティリポジトリ。
  - [ZeroWrt Telephony](https://github.com/MinimaxFlora/telephony): 電話関連パッケージ。
  - [OpenWrt Routing](https://github.com/openwrt/routing): （メッシュ）ルーティングに特化したパッケージ。
  - [OpenWrt Video](https://github.com/openwrt/video): ディスプレイサーバーとクライアント（Xorg と Wayland）に特化したパッケージ。
  - [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action): x86/64 ファームウェアをコンパイルしてリリースを公開する GitHub Actions ビルダー。

## サポート情報
ZeroWrt は現在 x86/64 ターゲットのみをサポートします。カーネル適応ノートは [docs/kernel-7.4.md](docs/kernel-7.4.md) を参照してください。
  ### ドキュメント
  - [クイックスタートガイド](https://openwrt.org/docs/guide-quick-start/start)
  - [ユーザーガイド](https://openwrt.org/docs/guide-user/start)
  - [開発者ドキュメント](https://openwrt.org/docs/guide-developer/start)
  - [技術リファレンス](https://openwrt.org/docs/techref/start)

  ### サポートコミュニティ
  - 問題と機能リクエスト：[GitHub Issues](https://github.com/zerowrt/zerowrt/issues)。

## ライセンス
ZeroWrt は [GPL-2.0-only](https://spdx.org/licenses/GPL-2.0-only.html) ライセンスです。

## 謝辞
[OpenWrt](https://openwrt.org) プロジェクトとすべての上流貢献者に感謝します。
