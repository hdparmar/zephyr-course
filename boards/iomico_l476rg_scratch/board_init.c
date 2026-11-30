/* SPDX-License-Identifier: Apache-2.0 */

#include <zephyr/init.h>
#include <zephyr/sys/printk.h>

static int iomico_l476rg_board_init(void)
{
	printk("Board Initialized\n");
	return 0;
}

SYS_INIT(iomico_l476rg_board_init, APPLICATION, 0);
