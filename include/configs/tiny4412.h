/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2011 Samsung Electronics
 *
 * Configuration settings for the SAMSUNG TINY4412 (EXYNOS4412) board.
 */

#ifndef __CONFIG_TINY4412_H
#define __CONFIG_TINY4412_H

#include <configs/exynos4-common.h>

/* High Level Configuration Options */
#define CONFIG_EXYNOS4412		1	/* which is a EXYNOS4412 SoC */
#define CONFIG_TINY4412			1	/* working with TINY4412*/
/* TINY4412 has 4 bank of DRAM */
#define CFG_SYS_SDRAM_BASE		0x40000000
#define PHYS_SDRAM_1			CFG_SYS_SDRAM_BASE
#define SDRAM_BANK_SIZE			(256 << 20)	/* 256 MB */

/* memtest works on */
#undef CONFIG_SYS_LOAD_ADDR
#define CONFIG_SYS_LOAD_ADDR		(CFG_SYS_SDRAM_BASE + 0x3E00000)

#define CONFIG_MACH_TYPE		MACH_TYPE_TINY4412

/* select serial console configuration */

/* Console configuration */
#define CONFIG_DEFAULT_CONSOLE		"console=ttySAC0,115200n8\0"

#undef CONFIG_SYS_MEM_TOP_HIDE
#define CONFIG_SYS_MEM_TOP_HIDE	(1 << 20)	/* ram console */

#define CONFIG_SYS_MONITOR_BASE	0x00000000

/* Power Down Modes */
#define S5P_CHECK_SLEEP			0x00000BAD
#define S5P_CHECK_DIDLE			0xBAD00000
#define S5P_CHECK_LPA			0xABAD0000

/* MMC SPL */
#define COPY_BL2_FNPTR_ADDR	0x02020030

/* 
	mmcdev			当前启动的MMC设备，启动时根据实际启动的MMC变更为2(sd)或者0(eMMC)
	sddev 			sd卡是MMC2设备
	sdkernelboff 	内核在sd卡上面的偏移(块)
	eMMCkernelboff 	内核在eMMC上面的偏移(块)
	kernelbsize 	内核(块)大小,uboot烧录内核镜像时需要￥改变其值￥
	bootargs		传递给内核的参数


	bootenv
	loadbootenv
	importbootenv
	以上3个环境变量并未使用到，这几个是与在文件系统读取镜像有关的参数，留待以后需要修改时使用。
 */

#define CONFIG_EXTRA_ENV_SETTINGS \
		"loadaddr=0x40007000\0" \
		"rdaddr=0x48000000\0" \
-       "kerneladdr=0x40007000\0" \
        "ramdiskaddr=0x48000000\0" \
        "console=ttySAC0,115200n8\0" \
        "mmcdev=0\0" \
+       "sddev=2\0" \
+       "bootargs=root=/dev/mmcblk0p2 rootfstype=ext4 console=ttySAC0,115200 init=/linuxrc\0" \
		"bootcmd=load mmc 2:1 0x40007000 zImage;load mmc 2:1 0x41000000 exynos4412-tiny4412.dtb;bootz 0x40007000 - 0x41000000;\0"\
		"bootenv=uEnv.txt\0" \




#define CONFIG_CLK_1000_400_200

/* MIU (Memory Interleaving Unit) */
#define CONFIG_MIU_2BIT_21_7_INTERLEAVED

#define RESERVE_BLOCK_SIZE		(512)
#define BL1_SIZE			(8 << 10) /*8 K reserved for BL1*/
#define BL2_SIZE			(16 << 10) /*16 K reserved for BL2*/
#define TINY4412_ENV_SIZE			(16 << 10) /*16 K reserved for ENV*/



//#ifdef CONFIG_SPL_BUILD
#define CONFIG_SYS_INIT_SP_ADDR		0x02040000
//#else
//#define CONFIG_SYS_INIT_SP_ADDR		((CONFIG_SYS_LOAD_ADDR) - 0x1000000)
//#define CONFIG_SYS_INIT_SP_ADDR		0x42E00000
//#endif

#define CONFIG_SPL_SIZE_LIMIT 0x4000
#define CONFIG_SPL_MAX_SIZE 0x4000

/* 
 * SD卡分区:
 *name：	RESERVE--------BL1--------BL2--------UBOOT-------ENV---------KERNEL
 *size：	512B-----------8KB--------16KB-------800KB-------16KB--------10MB
 *
 * eMMC分区:
 * 	boot1分区	mmc dev 0 1：
 *	name：	BL1--------BL2--------UBOOT--------ENV
 *	size：	8KB--------16KB-------800KB--------16KB
 *
 *	user分区	mmc dev 0 0：
 *	name:kernel
 *	size:10MB
 */

/* U-Boot copy size from boot Media to DRAM.*/
#define COPY_UBOOT_SIZE		(800 << 10) /*800 K reserved for UBOOT*/
#define SD_UBOOT_START_OFFSET	((RESERVE_BLOCK_SIZE + BL1_SIZE + BL2_SIZE) / 512)
#define UBOOT_SIZE_BLOC_COUNT	(COPY_UBOOT_SIZE / 512)

/* BL2 copy size from boot Media to DRAM.*/
#undef COPY_BL2_SIZE
#define COPY_BL2_SIZE		0x4000

#undef BL2_START_OFFSET
#define BL2_START_OFFSET	((RESERVE_BLOCK_SIZE + BL1_SIZE) /512)

#undef BL2_SIZE_BLOC_COUNT
#define BL2_SIZE_BLOC_COUNT	(COPY_BL2_SIZE /512)

/*#define CONFIG_MMC
#define CONFIG_GENERIC_MMC
#define CONFIG_MMC_SDHCI
#define CONFIG_MMC_SDHCI_S5P
#define CONFIG_MMC_SDHCI_SDMA
#define CONFIG_EXYNOS_MMC
#define CONFIG_MMC_DEFAULT_DEV	0
#define CONFIG_MMC_DEV		0
#define CONFIG_ENV_IS_IN_MMC
#define CONFIG_SYS_MMC_ENV_DEV	0
*/
/* SRAM */


/* iRAM */
#define CONFIG_SYS_SDRAM_BASE       0x40000000
#undef CONFIG_SPL_MAX_FOOTPRINT
#define CONFIG_SPL_MAX_FOOTPRINT        0x4000   /* 用于链接脚本的 .sram 长度 */

#undef CONFIG_SPL_MAX_SIZE
#define CONFIG_SPL_MAX_SIZE             0x4000   /* 可能被其他模块引用 */

#undef CONFIG_SPL_SIZE_LIMIT
#define CONFIG_SPL_SIZE_LIMIT           0x0      /* 设为 0 则 Makefile 跳过大小检查 */
#define CONFIG_ARCH_EXYNOS4412 1

/* 指定MMC启动设备为第0个MMC控制器 (即SD卡) */
#define CONFIG_SPL_MMC_DEVICE   0

/* 如果还缺少以下用于 spl_mmc.c 的设备枚举宏，可以添加： */
#define BOOT_DEVICE_MMC1        1
#define BOOT_DEVICE_MMC2        2
#define BOOT_DEVICE_MMC2_2      3



#define CONFIG_DEBUG_UART_BASE		0x13800000
#define CONFIG_DEBUG_UART_CLOCK		100000000
#define CONFIG_BAUDRATE			115200
#endif	/* __CONFIG_TINY4412_H */
