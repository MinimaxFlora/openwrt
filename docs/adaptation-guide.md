# Adaptation guide

How to work on this repository: sync upstream, adapt a new kernel,
fix feeds, add packages/drivers, and verify locally before pushing.
Read [`ai-quickstart.md`](ai-quickstart.md) first for the short form
and [`kernel-7.4.md`](kernel-7.4.md) for the current kernel port
notes and known limitations.

## Repository layout and branches

- `main` tracks upstream [OpenWrt](https://github.com/openwrt/openwrt).
  It is a plain fast-forward of upstream; never commit ZeroWrt changes
  to it.
- `kernel-7.4` (default branch) is where all work happens: the Linux
  7.4 testing kernel for x86/64, BBRv3, extra drivers, and the ZeroWrt
  defaults. Other targets stay on the upstream kernel.
- `.github` contains issue templates, funding, dependabot, and the PR
  template only. There are deliberately no push-triggered workflows;
  firmware is built by
  [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action)
  (manual dispatch, zero inputs, clones this branch, publishes the
  `x86_64` release). Pushing here never triggers a build.
- ZeroWrt defaults are a public contract: LAN `10.0.0.1`, hostname
  `ZeroWrt`, China NTP servers (`ntp.tencent.com`, `ntp.aliyun.com`,
  `ntp.ntsc.ac.cn`, `cn.ntp.org.cn`) in
  `package/base-files/files/bin/config_generate`, the ZeroWrt login
  banner in `package/base-files/files/etc/banner`, and
  `VERSION_DIST`/`VERSION_MANUFACTURER` defaulting to `ZeroWrt` in
  `include/version.mk`. Do not rename upstream copyright, license,
  package names, or paths.

## Syncing upstream main

```sh
git remote add upstream https://github.com/openwrt/openwrt.git  # once
git fetch upstream
git branch -f main upstream/main        # main is a pure fast-forward
git checkout kernel-7.4
git merge upstream/main                 # resolve, then verify (below)
```

Upstream changes usually do not touch the x86/generic kernel version,
so merges are often conflict-free; the last merge (upstream
`e57dd03d4c`) was. After merging, run at least a defconfig smoke test
(`CONFIG_LINUX_7_4=y` and the key packages still selected) and a full
build before pushing. If upstream bumps the default kernel, the
testing-kernel patch/config trees need a refresh (next section).

## Adapting a new kernel version

Do not cherry-pick an old adaptation branch onto a much newer main;
recreate it semantically so patches and symbols main added meanwhile
are kept. This is how 7.4 was ported from graysky2's rc4 branch:

1. Copy the current kernel's trees as the starting point:
   `scripts/kernel_bump.sh -p generic -s v6.18 -t v7.4`, then the
   same with `-p x86` (adjust versions).
2. Apply the reference adaptation semantically: drop backports that
   the new kernel already contains, keep newer backports in
   `backport-<ver>`, carry over pending/hack patches main added and
   adapt them to the new layout.
3. Merge kernel config symbols three-way (base, main, reference) into
   `target/linux/generic/config-<ver>` and the target configs, then
   verify with `make kernel_oldconfig CONFIG_TARGET=subtarget`; a
   second run should ask nothing new (FRAME_WARN is stripped by
   config-filter). Watch for symbols that only appear when optional
   features are on (for example BPF `DEBUG_INFO` pulled in tracing
   symbols that had to be pinned not-set in `config-7.4`).
4. Refresh patches with `make target/linux/refresh` and make sure
   every patch applies cleanly.
5. Point the target at the new kernel as testing first
   (`KERNEL_TESTING_PATCHVER:=<ver>`), keep other targets on the
   upstream kernel, and record dropped patches and limitations in
   `docs/kernel-<ver>.md`.

Patch tree conventions (`target/linux/generic/`):

- `backport-<ver>/` — upstream fixes backported to this kernel;
  drop anything the kernel already contains.
- `pending-<ver>/` — patches pending upstream submission.
- `hack-<ver>/` — OpenWrt-specific hacks that will not go upstream.
- Keep upstream numbering where possible; when main adds its own
  patches with colliding numbers, shift ours and note it in the docs
  (the mac80211 wext flush renumbering is an example).
- `LINUX_<ver>` Kconfig conditions match exactly that version;
  `@ge<ver>` / `@lt<ver>` file filters mark the version that changed.

## Feeds: where fixes belong

`feeds.conf.default` points packages/luci/telephony at the
`MinimaxFlora` forks' `kernel-7.4` branches; routing/video are
official OpenWrt feeds. Fix feed problems in those repositories, not
by vendoring packages here. Examples from the 7.4 bring-up:

- packages: `netatop` (7.4 dropped `strncpy`, use `strscpy`),
  `xtables-addons` (rtsp conntrack helper API change, lua `strncpy`).
- telephony: `dahdi-linux` (missing `linux/umh.h` include).
- luci: no kernel fixes needed so far; LuCI zh-cn is selected via
  `CONFIG_LUCI_LANG_zh_Hans=y` (the `luci-i18n-base-zh-cn` package
  symbol itself is hidden and gets dropped by defconfig).

Feed patches follow the feed repository's own rules (quilt-generated
patches, `git am` compatible headers, note when not submitted
upstream).

## Adding packages and drivers

Reference implementations are a starting point, not copy-paste: check
the kernel version they target (a 6.18 patch set may not apply to 7.4
at all) and the license of every component. Cases in this tree:

- **BBRv3** (`kmod-tcp-bbr3`): the 20 Google patches for 6.18 do not
  apply to 7.4 (`net/ipv4/tcp_rate.c` no longer exists). The port
  refreshed an existing 7.3 BBRv3 patch to 7.4 as a six-patch
  series `target/linux/generic/backport-7.4/010-bbr3-000{1..6}-*.patch`
  (rate-sample/TLP infrastructure, in-flight handling, ECN_LOW,
  then the tcp_bbr.c core in three parts, mirroring the sbwml
  20-patch split for 6.18),
  dropping parts 7.4 already merged upstream, and renamed the
  `tcp-bbr` package to `tcp-bbr3` in `netsupport.mk` (same KCONFIG,
  files, and sysctl, so `net.ipv4.tcp_congestion_control = bbr`).
- **Wangxun ngbe/txgbe** (`kmod-ngbe`, `kmod-txgbe`, `libwx`): the
  7.4 kernel already contains the driver source; only package
  definitions were needed (`lib.mk`/`netdevices.mk`), with titles and
  dependencies updated for 7.4 (`+kmod-mdio-devres` for ngbe).
- **MT7927 firmware** (`kmod-mt7927-firmware`): check whether the
  mt76 patches are already upstream before adding them — here they
  were, so only the firmware package definition and binaries were
  added. Verify firmware binary versions against linux-firmware.
- **Realtek vendor r8152** (`kmod-usb-net-rtl8152-vendor`): vendored
  driver source following the in-tree `r8125` package pattern,
  `CONFLICTS` with the kernel driver, plus a small 7.4 compatibility
  patch (`linux/hex.h`, `usb_register_device_driver` owner removal).
- **Fullcone NAT** (BCM/brcmfullcone + fullcone expression): ported
  from sbwml's 6.18/25.12 set, adapted per component — kernel
  `hack-7.4/982` (BCM helper in `nf_nat_masquerade.c`; 7.4 changed
  `struct nf_conntrack_helper`, so it is initialised with
  `nf_ct_helper_init()` and never registered/unregistered) and
  `hack-7.4/983` (`nft_masq` addr registers), plus
  `package/{libs/libnftnl,network/utils/nftables,network/config/firewall4}/patches/`
  (libnftnl needs `PKG_FIXUP:=autoreconf` for `src/Makefile.am`;
  nftables 1.1.7 scanner keywords take a `<*>` prefix; firewall4
  2026.11.08 already collects physdev+l3dev for flow offload, so
  `001` only adds the network-up check). Enable with
  `defaults.fullcone=1`, `defaults.brcmfullcone=1` (BCM, IPv4 only,
  in-kernel) or `0` (Chion82 `fullcone` expression, which needs the
  out-of-tree `kmod-nft-fullcone` package — not in this tree; fw4
  probes at runtime and disables fullcone if the expression is
  unavailable), and `zone.fullcone4/fullcone6=1`. LuCI's
  `L.hasSystemFeature('fullcone')` needs a `fullcone` entry in
  luci-base's rpcd `getFeatures` probing
  `/usr/share/firewall4/fullcone.supported` (shipped by firewall4).
  There is no `zone.nat6` backend here: sbwml's IPv6 NAT option is
  backed by its external `packages_new_nat6` package, not by
  firewall4; use fw4's native `zone.masq6` for IPv6 masquerade.
- **perf**: 7.4 perf hardcodes the `x86_64-unknown-linux-gnu` Rust
  target and auto-enables Rust when the build host has rustc, which
  links glibc Rust std into a musl binary and fails. The package sets
  `NO_RUST=1`; keep it.

New kernel-module packages go in `package/kernel/linux/modules/`
(or the relevant subsystem Makefile), follow the existing
`KernelPackage` pattern, and declare license and dependencies
explicitly.

## Local build and verification

```sh
umask 022    # mandatory, see below
./scripts/feeds update -a && ./scripts/feeds install -a
# .config: x86/64 + CONFIG_TESTING_KERNEL=y (+ your packages)
make defconfig
grep -E 'CONFIG_LINUX_7_4=y|CONFIG_TARGET_x86_64=y' .config
make -j$(nproc)   # on failure: make -j1 V=s to find the real error
```

- **`umask 022` is mandatory.** A restrictive umask (for example
  `0007`) pollutes rootfs permissions (`/sbin` 0770, `/etc/passwd`
  0660); procd then cannot exec ubusd as the ubus user and boot hangs
  at `procd: - ubus -`. The source tree's own permissions matter too
  (`cp -fpR` carries them into packages). CI pins `umask 022` in the
  workflow; do the same locally.
- **Verify symbols after defconfig, not before.** Requested symbols
  can be silently dropped (hidden packages, missing dependencies —
  `perf` needs `CONFIG_KERNEL_PERF_EVENTS=y`). Grep the final
  `.config` and the image manifest for everything you claim is
  included.
- **Full-coverage builds catch feed breakage:** `CONFIG_ALL_KMODS=y`
  plus `CONFIG_ALL_NONSHARED=y` with `make -k` collects every failing
  package in one run; fix them together instead of one CI round each.
- **BPF builds need host LLVM** (`CONFIG_BPF_TOOLCHAIN_HOST=y`,
  clang/opt in PATH; qosify fails with `opt-not-found` otherwise).
  Note `kselftests-bpf` is excluded in the CI config: BTF+BPF_EVENTS
  auto-selects it under ALL_NONSHARED but it does not build natively
  on x86_64.
- **Boot-test the image** (QEMU serial log is enough): it must pass
  `procd: - ubus -` into init/rcS and bring up br-lan. For BBRv3,
  check `sysctl net.ipv4.tcp_congestion_control` and `lsmod | grep
  bbr`. Local checks do not replace real-hardware verification; say
  what is unverified.
- **LuCI software page slowness** is usually feed reachability, not a
  LuCI bug: the firmware points at the official snapshots feeds, and
  with no WAN/DNS each of the 7 feeds times out in turn (~35 s total)
  before the page renders. Official snapshot kmods also mismatch the
  7.4 kernel vermagic and cannot be installed.

## Commits and pushing

- Commit identity: `MinimaxFlora <MinimaxFlora@users.noreply.github.com>`
  (other addresses do not link the GitHub avatar), with
  `Signed-off-by` following OpenWrt convention.
- Comments follow Clean Code, in English: explain *why*, not *what*;
  keep copyright/license/security headers.
- Batch local changes, test, then push once. No empty commits.
  Pushing never triggers a firmware build; triggering
  OpenWrt-Action is a separate, explicit step.
- User-visible behavior changes update all five READMEs. All READMEs
  share `assets/banner.jpg`; do not generate per-language variants.

## Known issues

See [`kernel-7.4.md`](kernel-7.4.md) for the MUST-FIX list (YT922x,
ATM runtime, pending 497/739-03/720-04, unbuilt x86 subtargets) and
unverified hardware. x86/64 itself is adapted and verified.
