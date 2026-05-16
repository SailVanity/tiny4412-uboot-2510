// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2011 Samsung Electronics
 */

#include <asm/io.h>
#include <asm/gpio.h>
#include <asm/arch/cpu.h>
#include <asm/arch/mmc.h>
#include <asm/arch/periph.h>
#include <asm/arch/pinmux.h>
#include <usb.h>
#include <spl.h>
#include <serial.h>
int board_usb_init(int index, enum usb_init_type init)
{
	return 0;
}

#ifdef CONFIG_BOARD_EARLY_INIT_F
int exynos_early_init_f(void)
{
	return 0;
}
#endif

/* 提供一个简单的串口设备描述，仅用于链接通过 */
static struct serial_device tiny4412_serial = {
	.name = "ttySAC0",
};

struct serial_device *default_serial_console(void)
{
	return &tiny4412_serial;
}