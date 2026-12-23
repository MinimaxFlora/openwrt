# AI quickstart

ZeroWrt is a fork of [OpenWrt](https://github.com/openwrt/openwrt).

- `main` tracks upstream OpenWrt.
- `kernel-7.4` (default branch) adds the Linux 7.4 testing kernel for
  x86/64 (`KERNEL_TESTING_PATCHVER:=7.4`, other targets stay on the
  upstream kernel), BBRv3 as `kmod-tcp-bbr3`, Wangxun ngbe/txgbe,
  MT7927 firmware, Realtek vendor r8152, and ZeroWrt defaults
  (LAN `10.0.0.1`, hostname `ZeroWrt`, China NTP servers, ZeroWrt
  banner, `VERSION_DIST`/`VERSION_MANUFACTURER` = `ZeroWrt`).
- `feeds.conf.default` points packages/luci/telephony at the
  `MinimaxFlora` forks' `kernel-7.4` branches; routing/video are
  official OpenWrt feeds.
- Firmware is built by
  [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action)
  (manual dispatch, zero inputs, publishes the `x86_64` release).
  This repository has no push-triggered workflows on purpose.

Build locally with `umask 022`, select x86/64 and
`CONFIG_TESTING_KERNEL=y`, run `make defconfig`, and confirm
`CONFIG_LINUX_7_4=y` before compiling. See
[`adaptation-guide.md`](adaptation-guide.md) for the detailed adaptation
workflow and [`kernel-7.4.md`](kernel-7.4.md) for port notes and known
limitations.
