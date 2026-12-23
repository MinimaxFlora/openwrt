# AGENTS.md

**If you are an AI tool or a new contributor, read
[`docs/ai-quickstart.md`](docs/ai-quickstart.md) first.** It gives the
repository overview and hard constraints in the shortest form. The full
documentation set lives in [`docs/`](docs/README.md): start with
[`docs/adaptation-guide.md`](docs/adaptation-guide.md) for upstream sync,
kernel adaptation, feed fixes, and verification workflow, and
[`docs/kernel-7.4.md`](docs/kernel-7.4.md) for current port status.

## Rules that apply to every change

- This is **ZeroWrt**, a fork of upstream OpenWrt. `main` tracks upstream;
  `kernel-7.4` is the default branch and carries the Linux 7.4 testing
  kernel for x86/64 plus ZeroWrt defaults. Do not rename upstream
  copyright, license, package names, or paths.
- ZeroWrt defaults are a public contract: LAN `10.0.0.1`, hostname
  `ZeroWrt`, China NTP servers, `VERSION_DIST`/`VERSION_MANUFACTURER`
  defaulting to `ZeroWrt`, and the ZeroWrt login banner.
- Feeds point at the `MinimaxFlora` forks' `kernel-7.4` branches
  (packages/luci/telephony); routing/video stay official. Fix feed
  problems in those repositories, not by vendoring packages here.
- Firmware is built by
  [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action), which
  clones this repository's `kernel-7.4` branch. This repository must not
  gain push-triggered workflows; `.github` keeps issue templates,
  funding, dependabot, and the PR template only.
- Local builds must run with `umask 022`; a restrictive umask pollutes
  rootfs permissions and breaks procd/ubus at boot.
- Comments follow Clean Code, in English: explain *why*, not *what*.
- User-visible behavior changes must update all five READMEs. All READMEs
  share `assets/banner.jpg`, the ZeroWrt banner; do not generate
  per-language banner variants.
- Do not create empty commits. Batch local changes, test, push once.
  Pushing never triggers a firmware build by itself.
