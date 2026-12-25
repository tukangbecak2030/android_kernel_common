/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_VSEQ_H
#define _LINUX_VSEQ_H
#include <linux/init.h>
#include <linux/types.h>

struct vseq_ent {
	int (*fn)(void);
	const char *mod;
	unsigned int lvl;
};

struct vseq_mod_order {
	const char *name;
	unsigned int seq;
};

extern const struct vseq_mod_order __vseq_mod_order[];
extern const unsigned int __vseq_mod_order_nr;

#ifdef CONFIG_DEVICE_MODULES_ALLOW_BUILTIN
void vseq_replay(void);
#else
static inline void vseq_replay(void) {}
#endif

#define __VSEQ_LVL_EARLY		0
#define __VSEQ_LVL_CORE		1
#define __VSEQ_LVL_POSTCORE		2
#define __VSEQ_LVL_ARCH		3
#define __VSEQ_LVL_ARCH_SYNC		4
#define __VSEQ_LVL_SUBSYS		5
#define __VSEQ_LVL_SUBSYS_SYNC	6
#define __VSEQ_LVL_FS			7
#define __VSEQ_LVL_FS_SYNC		8
#define __VSEQ_LVL_ROOTFS		9
#define __VSEQ_LVL_DEVICE		10
#define __VSEQ_LVL_DEVICE_SYNC	11
#define __VSEQ_LVL_LATE		12
#define __VSEQ_LVL_LATE_SYNC		13

#if defined(CONFIG_DEVICE_MODULES_ALLOW_BUILTIN) && !defined(MODULE)

#define __vseq_entry(__fn, __mod, __lvl) \
	static const struct vseq_ent __vseq_ent_##__fn __used \
	__section(".vseq.entries") = { .fn = (__fn), .mod = (__mod), .lvl = (__lvl) };

#define vseq_module_init(fn)		__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_DEVICE)
#define vseq_core_initcall(fn)		__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_CORE)
#define vseq_early_initcall(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_EARLY)
#define vseq_postcore_initcall(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_POSTCORE)
#define vseq_arch_initcall(fn)		__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_ARCH)
#define vseq_subsys_initcall(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_SUBSYS)
#define vseq_fs_initcall(fn)		__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_FS)
#define vseq_rootfs_initcall(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_ROOTFS)
#define vseq_device_initcall(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_DEVICE)
#define vseq_late_initcall(fn)		__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_LATE)
#define vseq_subsys_initcall_sync(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_SUBSYS_SYNC)
#define vseq_arch_initcall_sync(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_ARCH_SYNC)
#define vseq_fs_initcall_sync(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_FS_SYNC)
#define vseq_rootfs_initcall_sync(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_ROOTFS)
#define vseq_device_initcall_sync(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_DEVICE_SYNC)
#define vseq_late_initcall_sync(fn)	__vseq_entry(fn, KBUILD_MODNAME, __VSEQ_LVL_LATE_SYNC)

#elif defined(MODULE)

#include <linux/module.h>

#define vseq_module_init(fn)		module_init(fn)
#define vseq_core_initcall(fn)		module_init(fn)
#define vseq_early_initcall(fn)		module_init(fn)
#define vseq_postcore_initcall(fn)	module_init(fn)
#define vseq_arch_initcall(fn)		module_init(fn)
#define vseq_subsys_initcall(fn)	module_init(fn)
#define vseq_fs_initcall(fn)		module_init(fn)
#define vseq_rootfs_initcall(fn)	module_init(fn)
#define vseq_device_initcall(fn)	module_init(fn)
#define vseq_late_initcall(fn)		module_init(fn)
#define vseq_subsys_initcall_sync(fn)	module_init(fn)
#define vseq_arch_initcall_sync(fn)	module_init(fn)
#define vseq_fs_initcall_sync(fn)	module_init(fn)
#define vseq_rootfs_initcall_sync(fn)	module_init(fn)
#define vseq_device_initcall_sync(fn)	module_init(fn)
#define vseq_late_initcall_sync(fn)	module_init(fn)

#else /* !CONFIG_DEVICE_MODULES_ALLOW_BUILTIN && !MODULE */

#define vseq_module_init(fn)		module_init(fn)
#define vseq_core_initcall(fn)		core_initcall(fn)
#define vseq_early_initcall(fn)		early_initcall(fn)
#define vseq_postcore_initcall(fn)	postcore_initcall(fn)
#define vseq_arch_initcall(fn)		arch_initcall(fn)
#define vseq_subsys_initcall(fn)	subsys_initcall(fn)
#define vseq_fs_initcall(fn)		fs_initcall(fn)
#define vseq_rootfs_initcall(fn)	rootfs_initcall(fn)
#define vseq_device_initcall(fn)	device_initcall(fn)
#define vseq_late_initcall(fn)		late_initcall(fn)
#define vseq_subsys_initcall_sync(fn)	subsys_initcall_sync(fn)
#define vseq_arch_initcall_sync(fn)	arch_initcall_sync(fn)
#define vseq_fs_initcall_sync(fn)	fs_initcall_sync(fn)
#define vseq_rootfs_initcall_sync(fn)	rootfs_initcall_sync(fn)
#define vseq_device_initcall_sync(fn)	device_initcall_sync(fn)
#define vseq_late_initcall_sync(fn)	late_initcall_sync(fn)

#endif

#define vseq_module_driver(__driver, __register, __unregister, ...) \
static int __init __driver##_init(void) \
{ \
	return __register(&(__driver) , ##__VA_ARGS__); \
} \
vseq_module_init(__driver##_init); \
static void __exit __driver##_exit(void) \
{ \
	__unregister(&(__driver) , ##__VA_ARGS__); \
} \
module_exit(__driver##_exit);

#define vseq_module_platform_driver(__platform_driver) \
	vseq_module_driver(__platform_driver, platform_driver_register, \
			platform_driver_unregister)

#define vseq_module_platform_driver_probe(__platform_driver, __platform_probe) \
static int __init __platform_driver##_init(void) \
{ \
	return platform_driver_probe(&(__platform_driver), \
				     __platform_probe);    \
} \
vseq_module_init(__platform_driver##_init); \
static void __exit __platform_driver##_exit(void) \
{ \
	platform_driver_unregister(&(__platform_driver)); \
} \
module_exit(__platform_driver##_exit);

#define vseq_module_i2c_driver(__i2c_driver) \
	vseq_module_driver(__i2c_driver, i2c_add_driver, \
			i2c_del_driver)

#define vseq_module_mipi_dsi_driver(__mipi_dsi_driver) \
	vseq_module_driver(__mipi_dsi_driver, mipi_dsi_driver_register, \
			mipi_dsi_driver_unregister)

#define vseq_module_spmi_driver(__spmi_driver) \
	vseq_module_driver(__spmi_driver, spmi_driver_register, \
			spmi_driver_unregister)

#define vseq_module_scmi_driver(__scmi_driver)	\
	vseq_module_driver(__scmi_driver, scmi_register, scmi_unregister)

#endif /* _LINUX_VSEQ_H */
