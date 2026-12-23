<div align="center">

<p align="center">
  <img src="assets/banner.jpg" alt="ZeroWrt">
</p>

[简体中文](README_zh.md) · [繁體中文](README_zh_TW.md) · [English](README.md) · [日本語](README_ja.md) · [한국어](README_ko.md)

</div>

# ZeroWrt 프로젝트

ZeroWrt는 [OpenWrt](https://openwrt.org)의 포크로, x86/64용 Linux 7.4 테스트 커널, BBRv3 지원, 추가 아웃오브트리 드라이버, 중국 본토 사용자를 위한 현지화 수정을 제공합니다.<br/>
업스트림과 비교해 더 나은 기능/성능/지원을 제공하기 위해 (업스트림에 병합할 수 없는) 수정/해킹 사용을 허용합니다. 기본 `kernel-7.4` 브랜치는 Linux 7.4 정식 커널을 x86/64 테스트 커널로 적용하며, 다른 타깃은 업스트림 커널을 유지합니다.

기본 로그인 주소: http://10.0.0.1, 사용자 이름: __root__, 비밀번호: _없음_.

## 다운로드
빌드된 펌웨어 이미지는 x86/64용으로 제공되며 홈 라우터로 사용할 수 있는 패키지 선택이 포함됩니다. 펌웨어는 OpenWrt-Action 빌더 저장소에서 빌드 및 게시됩니다.

- [OpenWrt-Action Releases](https://github.com/MinimaxFlora/OpenWrt-Action/releases)

x86/64 타깃만 지원됩니다. 플래싱 전에 릴리스 노트를 읽거나 아래 지원 리소스를 참조하세요.

## 개발
자신의 펌웨어를 빌드하려면 GNU/Linux, BSD 또는 macOS 시스템(대소문자를 구분하는 파일 시스템 필요)이 필요합니다. Cygwin은 대소문자 구분 파일 시스템이 없어 지원되지 않습니다.<br/>

  ### 요구 사항
  이 프로젝트를 빌드하려면 Debian 11이 권장됩니다. AMD64 아키텍처 CPU, 최소 4GB RAM과 25GB 여유 디스크 공간이 필요합니다. __Internet__에 접근할 수 있는지 확인하세요.

  ZeroWrt를 컴파일하려면 다음 도구가 필요하며, 패키지 이름은 배포판마다 다릅니다.

  - Debian/Ubuntu 사용자를 위한 예시:<br/>
    - 방법 1:
      <details>
        <summary>APT로 의존성 설정</summary>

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
    - 방법 2:
      ```bash
      sudo bash -c 'bash <(curl -s https://build-scripts.tatalvpai.vip/init_build_environment.sh)'
      ```

  참고:
  - 모든 작업은 root가 아닌 일반 사용자로 sudo 없이 수행하세요.
  - 다른 아키텍처 CPU로도 ZeroWrt를 컴파일할 수 있어야 하지만 더 많은 해킹이 필요합니다. 보장은 전혀 없습니다.
  - PATH나 작업 폴더에 공백이나 비 ASCII 문자가 **있어서는 안 됩니다**.
  - Windows Subsystem for Linux(WSL)를 사용하는 경우 PATH에서 Windows 폴더를 제거해야 합니다. [Build system setup WSL](https://openwrt.org/docs/guide-developer/build-system/wsl) 문서를 참조하세요.
  - macOS를 호스트 빌드 OS로 사용하는 것은 **권장되지 않습니다**. 보장은 전혀 없습니다. [Build system setup macOS](https://openwrt.org/docs/guide-developer/build-system/buildroot.exigence.macosx) 문서에서 팁을 얻을 수 있습니다.
  - 자세한 내용은 [Build system setup](https://openwrt.org/docs/guide-developer/build-system/install-buildsystem) 문서를 참조하세요.

  ### 빠른 시작
  1. `git clone -b kernel-7.4 --single-branch --filter=blob:none https://github.com/zerowrt/zerowrt`를 실행해 소스 코드를 클론합니다.
  2. `cd zerowrt`를 실행해 소스 디렉터리로 들어갑니다.
  3. `./scripts/feeds update -a`를 실행해 feeds.conf / feeds.conf.default에 정의된 최신 패키지 정의를 모두 가져옵니다.
  4. `./scripts/feeds install -a`를 실행해 가져온 모든 패키지의 심볼릭 링크를 package/feeds/에 설치합니다.
  5. `make menuconfig`를 실행해 툴체인, 타깃 시스템, 펌웨어 패키지 설정을 선택합니다. x86/64 타깃을 선택하고 `CONFIG_TESTING_KERNEL=y`를 활성화해 Linux 7.4 테스트 커널을 사용합니다.
  6. `make`를 실행해 펌웨어를 빌드합니다. 모든 소스를 다운로드하고 크로스 컴파일 툴체인을 빌드한 뒤 타깃 시스템용 GNU/Linux 커널과 선택한 모든 애플리케이션을 크로스 컴파일합니다.

  ### 관련 저장소
  메인 저장소는 카테고리별 패키지를 관리하기 위해 여러 하위 저장소를 사용합니다. 웹 인터페이스를 개발하거나 ZeroWrt에 패키지를 포팅하려면 아래에서 적합한 저장소를 찾으세요.
  - [LuCI Web Interface](https://github.com/MinimaxFlora/luci): 웹 브라우저로 장치를 제어하는 현대적이고 모듈화된 인터페이스.
  - [ZeroWrt Packages](https://github.com/MinimaxFlora/packages): 포팅된 패키지의 커뮤니티 저장소.
  - [ZeroWrt Telephony](https://github.com/MinimaxFlora/telephony): 전화 관련 패키지.
  - [OpenWrt Routing](https://github.com/openwrt/routing): (메시) 라우팅에 특화된 패키지.
  - [OpenWrt Video](https://github.com/openwrt/video): 디스플레이 서버와 클라이언트(Xorg 및 Wayland)에 특화된 패키지.
  - [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action): x86/64 펌웨어를 컴파일하고 릴리스를 게시하는 GitHub Actions 빌더.

## 지원 정보
ZeroWrt는 현재 x86/64 타깃만 지원합니다. 커널 적용 노트는 [docs/kernel-7.4.md](docs/kernel-7.4.md)를 참조하세요.
  ### 문서
  - [빠른 시작 가이드](https://openwrt.org/docs/guide-quick-start/start)
  - [사용자 가이드](https://openwrt.org/docs/guide-user/start)
  - [개발자 문서](https://openwrt.org/docs/guide-developer/start)
  - [기술 레퍼런스](https://openwrt.org/docs/techref/start)

  ### 지원 커뮤니티
  - 문제 및 기능 요청: [GitHub Issues](https://github.com/zerowrt/zerowrt/issues).

## 라이선스
ZeroWrt는 [GPL-2.0-only](https://spdx.org/licenses/GPL-2.0-only.html) 라이선스로 배포됩니다.

## 감사의 말
[OpenWrt](https://openwrt.org) 프로젝트와 모든 업스트림 기여자에게 감사합니다.
