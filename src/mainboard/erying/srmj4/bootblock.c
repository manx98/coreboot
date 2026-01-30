/* SPDX-License-Identifier: GPL-2.0-only */

#include <bootblock_common.h>
#include <device/pnp_ops.h>
#include <device/pnp_type.h>
#include <superio/nuvoton/common/nuvoton.h>
#include <superio/nuvoton/nct6796d/nct6796d.h>

#define SIO_DEV(ldn)		PNP_DEV(0x2e, ldn)
#define GLOBAL_DEV		SIO_DEV(0)
#define GPIO678_DEV		SIO_DEV(NCT6796D_GPIO678)
#define GPIO2345_DEV		SIO_DEV(NCT6796D_GPIO2345)
#define ACPI_DEV		SIO_DEV(NCT6796D_ACPI)
#define HWM_FPLED_DEV		SIO_DEV(NCT6796D_HWM_FPLED)
#define GPIO_PP_OD_DEV		SIO_DEV(NCT6796D_GPIO_PP_OD)
#define PGPIO_RI_PSOUT_DEV	SIO_DEV(NCT6796D_PGPIO_RI_PSOUT)
#define LED_DEV			SIO_DEV(NCT6796D_LED)
#define DEEP_SLEEP_DEV		SIO_DEV(NCT6796D_DS)
#define SERIAL_DEV		SIO_DEV(NCT6796D_SP1)
#define UART_DEV		SIO_DEV(NCT6796D_PORT80)

void bootblock_mainboard_early_init(void)
{
	nuvoton_pnp_enter_conf_state(GLOBAL_DEV);

	/* Global config */
	pnp_write_config(GLOBAL_DEV, 0x26, 0x10);   /* CR26: Enable writes to CR10/11/13/14 */
	pnp_write_config(GLOBAL_DEV, 0x13, 0xff);   /* CR13: IRQ channel 15:8, level trigger */
	pnp_write_config(GLOBAL_DEV, 0x14, 0xff);   /* CR14: IRQ channel 7:0, level trigger */
	pnp_write_config(GLOBAL_DEV, 0x1b, 0x00);   /* CR1B: Pin51=MSDA */
	pnp_write_config(GLOBAL_DEV, 0x27, 0x00);   /* CR27: Pin11/12=SINB/SOUTB */
	pnp_write_config(GLOBAL_DEV, 0x2a, 0x02);   /* CR2A: OVT# disabled; Pin56/57=GP23/GP22, 58/59=KCLK/KDAT; COM A/B = UART pins */
	pnp_write_config(GLOBAL_DEV, 0x2b, 0x0c);   /* CR2B: Pin77/78/79 = RSTOUT2#/RSTOUT1#/RSTOUT0# (all active) */
	pnp_write_config(GLOBAL_DEV, 0x2c, 0x20);   /* CR2C: Pin71=LATCH_BKFD_CUT#, 98=GP27, 118/120=GP26/PECI */
	pnp_write_config(GLOBAL_DEV, 0x2d, 0x30);   /* CR2D: Pin92/90=GP51; bits 4-5 = 0x30 (see datasheet) */

	/* LDN 0x07: GPIO 6/7/8 */
	pnp_set_logical_device(GPIO678_DEV);
	pnp_write_config(GPIO678_DEV, 0x30, 0x0a);   /* CR30: GPIO7 active */
	pnp_write_config(GPIO678_DEV, 0xe0, 0xfe);   /* CRE0: GPIO7 I/O. GP70 output, GP71-GP76 input */
	pnp_write_config(GPIO678_DEV, 0xe1, 0x97);   /* CRE1: GPIO7 data. GP70 driven high; GP71-GP76 are input */

	/* LDN 0x09: GPIO 2/3/4/5 */
	pnp_set_logical_device(GPIO2345_DEV);
	pnp_write_config(GPIO2345_DEV, 0x30, 0x03);   /* CR30: enable GPIO2/GPIO3 */
	pnp_write_config(GPIO2345_DEV, 0xe0, 0xdf);   /* CRE0: GPIO2 I/O - GP25 output, GP20-GP24/GP26-GP27 input */
	pnp_write_config(GPIO2345_DEV, 0xe1, 0xf0);   /* CRE1: GPIO2 data - GP25 driven low; input bits ignored */
	pnp_write_config(GPIO2345_DEV, 0xe4, 0xf3);   /* CRE4: GPIO3 I/O - GP32/GP33 output, GP30/31/34/35/36 input */
	pnp_write_config(GPIO2345_DEV, 0xe5, 0x78);   /* CRE5: GPIO3 data - GP32 low, GP33 high */
	pnp_write_config(GPIO2345_DEV, 0xea, 0x08);   /* CREA: GPIO3 alt - GP33 = WDTO (watchdog timeout output) */
	pnp_write_config(GPIO2345_DEV, 0xeb, 0xff);   /* CREB: */

	/* LDN 0x0a: ACPI */
	pnp_set_logical_device(ACPI_DEV);
	pnp_write_config(ACPI_DEV, 0xe0, 0x65);   /* CRE0: PSIN->PSOUT; KBC+MS wake enable; KB/Mouse swap; any key wake (KBXKEY=1) */
	pnp_write_config(ACPI_DEV, 0xe5, 0x00);   /* CRE5: GP8X/7X/6X reset by RSMRST#; PWROK from PSON#; ATXPGD controls PWROK */
	pnp_write_config(ACPI_DEV, 0xe6, 0x0a);   /* CRE6: power-loss last state OFF; PWROK_DEL 150ms; PWROK normal */
	pnp_write_config(ACPI_DEV, 0xec, 0x80);   /* CREC: ACPI control/status; 0x80 = restore dump (bits 7-4 reserved) */
	pnp_write_config(ACPI_DEV, 0xee, 0x40);   /* CREE: RIA (UARTA Ring Indicator) wake-up enable */
	pnp_write_config(ACPI_DEV, 0xf2, 0xdf);   /* CRF2: Block SLP_S3#->PSON#; RSTOUT2/1/0# enable; EN_PME */
	pnp_write_config(ACPI_DEV, 0xf3, 0x30);   /* CRF3: PME status W1C - clear Mouse and KBC PME status */
	pnp_write_config(ACPI_DEV, 0xf6, 0x30);   /* CRF6: PME enable for Mouse and KBC events only (PRT/URA/URB disabled) */

	/* LDN 0x0b: HWM, Front Panel LED */
	pnp_set_logical_device(HWM_FPLED_DEV);
	pnp_write_config(HWM_FPLED_DEV, 0x30, 0x01);   /* CR30: activate */
	pnp_write_config(HWM_FPLED_DEV, 0x60, 0x0a);   /* CR60/61: IO base 0 = 0x0a20 */
	pnp_write_config(HWM_FPLED_DEV, 0x61, 0x20);
	pnp_write_config(HWM_FPLED_DEV, 0x62, 0x0a);   /* CR62/63: IO base 1 = 0x0a40 */
	pnp_write_config(HWM_FPLED_DEV, 0x63, 0x40);
	pnp_write_config(HWM_FPLED_DEV, 0xe6, 0x04);   /* CRE6: Config (pin mux Pin88/91/93, OVP/UVP block, CR2A reset source) */
	pnp_write_config(HWM_FPLED_DEV, 0xed, 0x24);   /* CRED: THERMTRIP flag (bit4 W1C), THERMTRIP Deep S5 enable (bit3) */
	pnp_write_config(HWM_FPLED_DEV, 0xf5, 0xff);   /* CRF5: SMBus/debug de-bouncer (debug port, antisurge, SDA/SCL 160ns de-bouncer) */
	pnp_write_config(HWM_FPLED_DEV, 0xf7, 0xc8);   /* CRF7: GRN_LED (AUTO_EN, GRN_LED_RST#, GRN_BLK_FREQ) */
	pnp_write_config(HWM_FPLED_DEV, 0xf8, 0x4f);   /* CRF8: YLW_LED (YLW_LED_RST#, YLW_BLK_FREQ) */

	/* LDN 0x0f: GPIO Push-Pull / Open-Drain */
	pnp_set_logical_device(GPIO_PP_OD_DEV);
	pnp_write_config(GPIO_PP_OD_DEV, 0xe1, 0xdf);   /* CRE1: GP1 PP/OD - GP10-14,16 Open-Drain; GP15,17 Push-Pull (0=PP, 1=OD) */
	pnp_write_config(GPIO_PP_OD_DEV, 0xe6, 0xfe);   /* CRE6: GP7 PP/OD - GP70 Push-Pull; GP71-73 Open-Drain (bits 3-0 only) */

	/* LDN 0x11: PGPIO / RI PSOUT Wake-Up */
	pnp_set_logical_device(PGPIO_RI_PSOUT_DEV);
	pnp_write_config(PGPIO_RI_PSOUT_DEV, 0xe2, 0x02);   /* CRE2: GPIO+RI PSOUT wake-up group (bit1=1), Sleep mode (bit0=0) */

	/* LDN 0x12: LED control */
	pnp_set_logical_device(LED_DEV);
	pnp_write_config(LED_DEV, 0xe0, 0x10);   /* CRE0: Pin76=AUXFANOUT2 */
	pnp_write_config(LED_DEV, 0xe6, 0x80);   /* CRE6: FDLED4 control; 0x80 = FDLED4 always high (bits 3-0=0000) */
	pnp_write_config(LED_DEV, 0xe7, 0x20);   /* CRE7: KBC Short Detection (bit0=enable); 0x20 = disable */
	pnp_write_config(LED_DEV, 0xea, 0x00);   /* CREA: Extend PSON time 0 sec (default 10h / 2 sec) */
	pnp_write_config(LED_DEV, 0xeb, 0x3c);   /* CREB: Pin83/59/58/57/56/82 function select */
	pnp_write_config(LED_DEV, 0xef, 0x00);   /* CREF: RSMRST#, DPWROK# inactive timing 00 (90-130ms) */

	/* LDN 0x16: Deep Sleep */
	pnp_set_logical_device(DEEP_SLEEP_DEV);
	pnp_write_config(DEEP_SLEEP_DEV, 0xf8, 0x60);   /* CRF8: EN_PLL (bit5)=1 enable oscillator free */

	nuvoton_pnp_exit_conf_state(GLOBAL_DEV);

	if (CONFIG(CONSOLE_SERIAL))
		nuvoton_enable_serial(SERIAL_DEV, CONFIG_TTYS0_BASE);
}
