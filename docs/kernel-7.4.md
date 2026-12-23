# Linux 7.4 testing kernel (x86/64)

`kernel-7.4` is the default branch. It carries Linux 7.4 final
(released 2026-12-20) as the x86 testing kernel
(`KERNEL_TESTING_PATCHVER:=7.4` in `target/linux/x86/Makefile`); all
other targets stay on the upstream kernel (6.18 at the time of
writing). `main` tracks upstream OpenWrt and is merged into
`kernel-7.4` regularly (last merge: upstream `e57dd03d4c`).

## Current status

x86/64 is adapted and verified:

- All 348 generic/x86 patches apply and were refreshed with
  `make target/linux/refresh`.
- Full local build with `CONFIG_ALL_KMODS=y` and
  `CONFIG_ALL_NONSHARED=y` passes (ext4/squashfs, BIOS/EFI, 1288 kmod
  packages in the first full build).
- CI firmware builds in
  [OpenWrt-Action](https://github.com/MinimaxFlora/OpenWrt-Action)
  succeed and publish the `x86_64` release.
- The firmware boots on real hardware (PVE): LuCI zh-cn comes up and
  BBRv3 is active (`net.ipv4.tcp_congestion_control = bbr`,
  `tcp_bbr` loaded).
- Additions on top of the plain kernel port: BBRv3 as
  `kmod-tcp-bbr3`, Wangxun `kmod-ngbe`/`kmod-txgbe` (+ `libwx`),
  `kmod-mt7927-firmware`, Realtek vendor `kmod-usb-net-rtl8152-vendor`
  (r8152 2.21.4), BCM fullcone NAT (`hack-7.4/982`+`983`, with
  nftables/libnftnl/firewall4 support — see
  [adaptation-guide.md](adaptation-guide.md)), `perf` with
  `NO_RUST=1` (see
  [adaptation-guide.md](adaptation-guide.md)), and the ZeroWrt
  defaults (LAN `10.0.0.1`, hostname `ZeroWrt`, China NTP servers,
  ZeroWrt banner, `VERSION_DIST`/`VERSION_MANUFACTURER` = `ZeroWrt`).

Before building: select the x86/64 target and
`CONFIG_TESTING_KERNEL=y`, `make defconfig`, then check that
`grep CONFIG_LINUX_7_4=y .config` matches. Local builds must run with
`umask 022` (see the adaptation guide for why).

## How the port was made

Ported from graysky2/openwrt `kernel-7.4` (7.4-rc4, based on the
2026-08-18 main) by recreating the adaptation on current main instead
of cherry-picking: the 7.4 patch/config trees start as copies of
current main's 6.18 trees (`scripts/kernel_bump.sh -p generic -s v6.18
-t v7.4`, then the same with `-p x86`), and the reference changes were
applied semantically on top, so patches and symbols main added in the
meantime are kept. The branch was first based on main at
`b4e9ce138397` (2026-12-21) and has since merged upstream main.

## Notes

- Backports named v7.4 or earlier are dropped; the 17 v7.5 backports
  main added are kept in `backport-7.4`.
- Pending/hack patches the reference dropped (upstream: 707, 711-05,
  751, 793-01..04, 796, 880, 895-00; discarded: 812, hack 250/260/970,
  the YT922x series) stay dropped. Patches main added since (MxL862xx
  v19 renumbering, dma-buf/HDMI module hacks 830-835 and 906-908, v7.5
  backport companions) are carried over and adapted to the 7.4 layout.
- `LINUX_7_4` Kconfig conditions match exactly 7.4; `@ge7.3` / `@lt7.3`
  file filters mark the version that changed and stay.
- Kernel symbols were merged three-way (base, main, reference), then
  verified with `make kernel_oldconfig CONFIG_TARGET=subtarget`; a
  second run asks nothing new besides FRAME_WARN, which config-filter
  strips.
- mac80211: the per-netns wext flush backport replaces main's build/230
  call-site conditional (subsys/020 makes the call unconditional,
  build/231 renames the function before 7.4). Patch numbers shifted
  where main added its own 016/017/230/002.
- nat46 needs no dsfield patch: current main already includes it
  upstream. ntfs needed the 7.4 iomap iter-next and const mnt_idmap
  conversion; its 7.3 create signature is already in the current
  source.
- linux-atm: the ATM uapi headers removed in 7.3 are kept as local
  copies so the tools build; the kernel rejects the ioctls at runtime.
  The ATM kmods removed in 7.3 stay hidden.
- `PREEMPT_LAZY` in generic `config-7.4` is the 7.4 default and is
  not a boot problem; an early boot hang was traced to local build
  umask, not the preemption model.

## MUST-FIX before another target uses 7.4

- YT922x switch series (pending 967-27, 967-40..56, hack 967-39) is
  dropped. 7.4 moved the yt921x DSA driver into
  `drivers/net/dsa/motorcomm/`, so the series needs a port to the new
  layout, not a rebuild. Only used by mediatek/filogic (GL-BE14000).
  967-36 (the YT8824 PHY driver) is kept.
- 7.4 removed ATM CLIP/LANE/MPOA and the PCI ATM drivers; only the
  core, BR2684 and PPPoATM are left. The corresponding kmods are
  hidden and the linux-atm tools build against local header copies,
  but the SVC/LANE tools cannot work at runtime.
- From the 7.3 bring-up, still open on 7.4: pending 497 vs upstream
  MTD_VIRT_CONCAT, 739-03 !pcs check, 720-04 NULL priv.
- x86 generic/geode/legacy subtargets only had dead symbols removed
  from their configs; they were not built.
- MT7927 firmware binaries were taken as-is and not yet checked
  against the linux-firmware release version; MT7927 WiFi, Wangxun
  NICs, and USB RTL8152 hotplug are not yet verified on real hardware.
