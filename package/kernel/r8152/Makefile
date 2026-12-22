include $(TOPDIR)/rules.mk

PKG_NAME:=r8152
PKG_VERSION:=2.21.4
PKG_RELEASE:=1

PKG_BUILD_PARALLEL:=1
PKG_LICENSE:=GPL-2.0-only

include $(INCLUDE_DIR)/kernel.mk
include $(INCLUDE_DIR)/package.mk

define KernelPackage/usb-net-rtl8152-vendor
  SUBMENU:=USB Support
  TITLE:=Realtek RTL8152 USB Fast/Gigabit Ethernet driver
  DEPENDS:=+kmod-usb-net +kmod-libphy
  FILES:=$(PKG_BUILD_DIR)/r8152.ko
  AUTOLOAD:=$(call AutoProbe,r8152)
  CONFLICTS:=kmod-usb-net-rtl8152
endef

define KernelPackage/usb-net-rtl8152-vendor/description
  Kernel module for Realtek RTL8152/RTL8153/RTL8154/RTL8156/RTL8157/RTL8159
  based USB Ethernet adapters, using the vendor driver from Realtek.
endef

define Build/Compile
	+$(KERNEL_MAKE) $(PKG_JOBS) \
		M="$(PKG_BUILD_DIR)" \
		modules
endef

$(eval $(call KernelPackage,usb-net-rtl8152-vendor))
