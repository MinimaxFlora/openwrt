# Contributing

ZeroWrt is a fork of [OpenWrt](https://github.com/openwrt/openwrt). The
`kernel-7.4` branch carries the Linux 7.4 testing kernel for x86/64 plus
ZeroWrt defaults; `main` tracks upstream OpenWrt.

## Before you start

- Read [`docs/ai-quickstart.md`](docs/ai-quickstart.md) and
  [`KERNEL-7.4.md`](KERNEL-7.4.md).
- Fixes that belong upstream should go to OpenWrt first; this fork only
  carries the kernel 7.4 adaptation and ZeroWrt defaults.
- Feed package fixes belong in the feed repositories
  (`MinimaxFlora/packages`, `MinimaxFlora/luci`, `MinimaxFlora/telephony`),
  not vendored here.

## Commits

- One logical change per commit, no empty commits.
- Sign off your commits (`git commit -s`) following the OpenWrt
  Developer Certificate of Origin practice.
- Comments follow Clean Code, in English: explain *why*, not *what*.
- User-visible behavior changes must update all five READMEs.

## Testing

Build for x86/64 with `CONFIG_TESTING_KERNEL=y` and verify the firmware
boots before opening a pull request. Firmware builds run in
[OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action); this
repository intentionally has no push-triggered workflows.
