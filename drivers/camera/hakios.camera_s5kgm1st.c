/*
 * Redmi Note 10 JE (SM4350 / iris / XIG02) Camera Probe & Driver
 * Linked at 0xfffffff0074d2b1c (file offset 0x4ceb1c), max 28268 bytes.
 * - No variadic functions, -mgeneral-regs-only, -Os, freestanding.
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef unsigned long uintptr_t;
typedef int bool;
#define true 1
#define false 0
#define NULL ((void *)0)

#include "scratch/s5kgm1st_tables.h"

typedef void (*fn_loader_log_line)(const char *line);
typedef int (*fn_PE_parse_boot_argn)(const char *arg, void *val, int len);
typedef int (*fn_kernel_thread_start)(void (*func)(void *, int), void *param, void **thread);
typedef void (*fn_thread_deallocate)(void *thread);
typedef void *(*fn_current_thread)(void);
typedef void (*fn_thread_terminate)(void *thread);
typedef uintptr_t (*fn_ml_io_map)(uint64_t phys_addr, uint64_t size);
typedef void (*fn_delay_for_interval)(uint32_t interval, uint32_t scale_factor);
typedef uint64_t (*fn_mach_absolute_time)(void);
typedef uintptr_t (*fn_phystokv)(uintptr_t pa);
typedef int (*fn_uiomove64)(uintptr_t cp, int n, void *uio);
typedef uint64_t (*fn_uio_resid)(void *uio);
typedef uint64_t (*fn_kvtophys)(uintptr_t va);
typedef int (*fn_ml_nofault_copy)(uintptr_t src, uintptr_t dst, uint64_t size);

#define K_LOADER_LOG_LINE      ((fn_loader_log_line)0xfffffff007455978ULL)
#define K_PARSE_BOOT_ARGN      ((fn_PE_parse_boot_argn)0xfffffff007a14eacULL)
#define K_THREAD_START         ((fn_kernel_thread_start)0xfffffff0073246a8ULL)
#define K_THREAD_DEALLOC       ((fn_thread_deallocate)0xfffffff007322a78ULL)
#define K_CURRENT_THREAD       ((fn_current_thread)0xfffffff007446eacULL)
#define K_THREAD_TERMINATE     ((fn_thread_terminate)0xfffffff007326c34ULL)
#define K_ML_IO_MAP            ((fn_ml_io_map)0xfffffff007447dbcULL)
#define K_DELAY_FOR_INTERVAL   ((fn_delay_for_interval)0xfffffff0072cbb18ULL)
#define K_MACH_ABSOLUTE_TIME   ((fn_mach_absolute_time)0xfffffff00744cfbcULL)
#define K_PHYSTOKV             ((fn_phystokv)0xfffffff00743a188ULL)
#define K_UIOMOVE64            ((fn_uiomove64)0xfffffff0077ca454ULL)
#define K_UIO_RESID            ((fn_uio_resid)0xfffffff0077ca6bcULL)
#define K_KVTOPHYS             ((fn_kvtophys)0xfffffff007427160ULL)
#define K_ML_NOFAULT_COPY      ((fn_ml_nofault_copy)0xfffffff007448b68ULL)
#define K_CAM_KEEP_PTR         (*(volatile uintptr_t *)0xfffffff007ef4650ULL)
#define K_CAM_KEEP_BYTES_PTR   (*(volatile uint64_t *)0xfffffff007ef4648ULL)

#define TLMM_PHYS              0x00500000UL
#define TLMM_SIZE              0x00040000UL /* 256KB covers GPIO 0..63 (camera pins <= 58) */
#define GCC_CORE_PHYS          0x01417000UL /* GCC camera AHB/XO at 0x17000 */
#define GCC_CORE_SIZE          0x00001000UL /* 4KB */
#define GCC_CAM_PHYS           0x01450000UL /* GCC CAMSS block at 0x50000 */
#define GCC_CAM_SIZE           0x00010000UL /* 64KB covers 0x50000..0x5FFFF */
#define GCC_MM_TBU_PHYS        0x01479000UL /* GCC cam_throttle (0x79004) & mm_rt_tbu GDSC (0x7d074) */
#define GCC_MM_TBU_SIZE        0x00005000UL /* 20KB covers 0x79000..0x7DFFF */
#define CPAS_PHYS              0x05c11000UL
#define CPAS_SIZE              0x00001000UL
#define CSIPHY0_PHYS           0x05c52000UL
#define CSIPHY_SIZE            0x00002000UL
#define CSID0_PHYS             0x05c6e000UL
#define CSID_SIZE              0x00008000UL /* 32KB covers CSID0 (0x0), TFE0 (0x1000), and TFE BUS Clients (0x2000) */
#define APPS_SMMU_PHYS         0x0c600000UL
#define APPS_SMMU_SIZE         0x00010000UL /* 64KB */
#define CAM_IOVA_BASE          0x40000000u  /* SMMU IOVA Buffer 0 */
#define CAM_IOVA_BUF1          0x40400000u  /* SMMU IOVA Buffer 1 (+4MB IOVA, +3MB PA) */
#define CAM_BUF1_PA_OFF        0x00300000UL /* Buffer 1 offset from frame_va/frame_pa */
#define CAM_FALLBACK_PA        0x160000000ULL /* Safe contiguous DRAM fallback if adreno_keep is not active */
#define CAM_PT_OFFSET          0x01000000UL /* +16MB inside buffer (24KB PT) */
#define CAM_STATE_OFFSET       0x01008000UL /* +16MB+32KB inside buffer (shared state) */
#define CAM_FRAME_OFFSET       0x01010000UL /* +16MB+64KB inside buffer (~6MB for dual buffers) */

struct cam_state_hdr {
    uint32_t magic;         /* 0x43414D53 "CAMS" */
    uint32_t dma_started;   /* 1 when DMA has been activated */
    uint64_t csid0_va;      /* saved csid0 virtual address */
    uint64_t smmu_va;       /* saved smmu global virtual address */
    uint64_t cb_va;         /* saved smmu context bank virtual address */
    uint64_t frame_count;   /* counter of frames read */
    uint64_t tlmm_va;       /* saved tlmm virtual address for dynamic AE I2C */
    uint32_t cur_buf;       /* active DMA target buffer index (0 or 1) */
    uint32_t exp_lines;     /* active exposure lines */
    uint32_t gain;          /* active analog gain */
    uint32_t frame_lines;   /* active frame_length_lines */
    uint32_t req_exp;       /* pending requested exposure lines */
    uint32_t req_gain;      /* pending requested analog gain */
    uint32_t req_frame_lines;/* pending requested frame_length_lines */
    uint32_t req_pending;   /* 1 if AE update pending */
    uint32_t af_pos;        /* current DW9800V lens pos (0..1023) or 0xffffffffu if no VCM */
    uint32_t req_focus;     /* pending requested DW9800V lens pos */
    uint32_t req_focus_pending; /* 1 if AF move pending */
};

#define PIN_PMIC_SDA           4
#define PIN_PMIC_SCL           5
#define PIN_PMIC_EN            58
#define PIN_MCLK0              29
#define PIN_MCLK1              30
#define PIN_MCLK2              31
#define PIN_MCLK3              32
#define PIN_CAM_VIO            33
#define PIN_RST0               34
#define PIN_RST1               35
#define PIN_RST2               36
#define PIN_RST3               37
#define PIN_CCI0_SDA           39
#define PIN_CCI0_SCL           40
#define PIN_CCI1_SDA           41
#define PIN_CCI1_SCL           42

#define GPIO_CFG(tlmm, pin)    ((tlmm) + 0x1000UL * (pin))
#define GPIO_IO(tlmm, pin)     ((tlmm) + 0x1000UL * (pin) + 4)

static inline void spin_us(uint32_t us) {
    uint32_t count = us * 500;
    __asm__ volatile("1: subs %w0, %w0, #1\n b.ne 1b\n" : "+r"(count) :: "cc");
}

static inline void sleep_ms(uint32_t ms) {
    K_DELAY_FOR_INTERVAL(ms, 1000000);
}

static inline uint32_t rd(uintptr_t addr) {
    uint32_t val = *(volatile uint32_t *)addr;
    __asm__ volatile("dmb sy" ::: "memory");
    return val;
}

static inline void wr(uintptr_t addr, uint32_t val) {
    *(volatile uint32_t *)addr = val;
    __asm__ volatile("dmb sy" ::: "memory");
}

static void ap_str(char **dst, const char *s) {
    while (*s) *(*dst)++ = *s++;
}

static void ap_hex8(char **dst, uint8_t v) {
    const char h[] = "0123456789abcdef";
    *(*dst)++ = h[(v >> 4) & 0xf];
    *(*dst)++ = h[v & 0xf];
}

static void ap_hex16(char **dst, uint16_t v) {
    const char h[] = "0123456789abcdef";
    for (int i = 3; i >= 0; i--) *(*dst)++ = h[(v >> (i * 4)) & 0xf];
}

static void ap_hex32(char **dst, uint32_t v) {
    const char h[] = "0123456789abcdef";
    for (int i = 7; i >= 0; i--) *(*dst)++ = h[(v >> (i * 4)) & 0xf];
}

static void ap_u32(char **dst, uint32_t v) {
    char tmp[12];
    int i = 0;
    if (v == 0) { *(*dst)++ = '0'; return; }
    while (v > 0) { tmp[i++] = '0' + (v % 10); v /= 10; }
    while (i > 0) *(*dst)++ = tmp[--i];
}

static void log_line(const char *s) {
    char buf[256];
    char *d = buf;
    while (*s && d < buf + 250) *d++ = *s++;
    if (d == buf || *(d - 1) != '\n') *d++ = '\n';
    *d = 0;
    K_LOADER_LOG_LINE(buf);
}

/* Open-drain bit-bang I2C on TLMM pins. HIGH=input+PU, LOW=output 0. */
static inline void bb_line(uintptr_t tlmm, uint32_t pin, bool high) {
    if (high) {
        wr(GPIO_CFG(tlmm, pin), 3u);
    } else {
        wr(GPIO_IO(tlmm, pin), 0u);
        wr(GPIO_CFG(tlmm, pin), 3u | (1u << 9));
    }
}

static inline bool bb_get(uintptr_t tlmm, uint32_t pin) {
    return (rd(GPIO_IO(tlmm, pin)) & 1u) != 0;
}

static inline void bb_half(void) { spin_us(25); }

static void bb_start(uintptr_t tlmm, uint32_t sda, uint32_t scl) {
    bb_line(tlmm, sda, true);
    bb_line(tlmm, scl, true);
    bb_half();
    bb_line(tlmm, sda, false);
    bb_half();
    bb_line(tlmm, scl, false);
    bb_half();
}

static void bb_stop(uintptr_t tlmm, uint32_t sda, uint32_t scl) {
    bb_line(tlmm, sda, false);
    bb_half();
    bb_line(tlmm, scl, true);
    bb_half();
    bb_line(tlmm, sda, true);
    bb_half();
}

static bool bb_bit(uintptr_t tlmm, uint32_t sda, uint32_t scl, bool out) {
    bb_line(tlmm, sda, out);
    bb_half();
    bb_line(tlmm, scl, true);
    for (uint32_t i = 0; i < 100 && !bb_get(tlmm, scl); i++) bb_half();
    bb_half();
    bool in = bb_get(tlmm, sda);
    bb_line(tlmm, scl, false);
    return in;
}

static bool bb_write(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t b) {
    for (int i = 7; i >= 0; i--) bb_bit(tlmm, sda, scl, (b >> i) & 1);
    return !bb_bit(tlmm, sda, scl, true);
}

static uint8_t bb_read(uintptr_t tlmm, uint32_t sda, uint32_t scl, bool ack) {
    uint8_t b = 0;
    for (int i = 7; i >= 0; i--) b = (uint8_t)((b << 1) | (bb_bit(tlmm, sda, scl, true) ? 1 : 0));
    bb_bit(tlmm, sda, scl, !ack);
    return b;
}

static bool bb_probe_addr(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7) {
    bb_start(tlmm, sda, scl);
    bool ack = bb_write(tlmm, sda, scl, (uint8_t)(addr7 << 1));
    bb_stop(tlmm, sda, scl);
    return ack;
}

static bool bb_write_reg(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7, uint8_t reg, uint8_t val) {
    bb_start(tlmm, sda, scl);
    if (!bb_write(tlmm, sda, scl, (uint8_t)(addr7 << 1))) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    if (!bb_write(tlmm, sda, scl, reg)) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    if (!bb_write(tlmm, sda, scl, val)) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    bb_stop(tlmm, sda, scl);
    return true;
}

static bool bb_write16_reg16(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7, uint16_t reg, uint16_t val) {
    bb_start(tlmm, sda, scl);
    bool ok = bb_write(tlmm, sda, scl, (uint8_t)(addr7 << 1)) &&
              bb_write(tlmm, sda, scl, (uint8_t)(reg >> 8)) &&
              bb_write(tlmm, sda, scl, (uint8_t)(reg & 0xff)) &&
              bb_write(tlmm, sda, scl, (uint8_t)(val >> 8)) &&
              bb_write(tlmm, sda, scl, (uint8_t)(val & 0xff));
    bb_stop(tlmm, sda, scl);
    return ok;
}

static bool bb_write8_reg16(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7, uint8_t reg, uint16_t val) {
    bb_start(tlmm, sda, scl);
    bool ok = bb_write(tlmm, sda, scl, (uint8_t)(addr7 << 1)) &&
              bb_write(tlmm, sda, scl, reg) &&
              bb_write(tlmm, sda, scl, (uint8_t)((val >> 8) & 3u)) &&
              bb_write(tlmm, sda, scl, (uint8_t)(val & 0xffu));
    bb_stop(tlmm, sda, scl);
    return ok;
}

static uint32_t dw9800_init(uintptr_t tlmm) {
    if (!bb_write_reg(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x02, 0x01)) {
        return 0xffffffffu;
    }
    if (!bb_write_reg(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x02, 0x00)) return 0xffffffffu;
    sleep_ms(1);
    if (!bb_write_reg(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x02, 0x02)) return 0xffffffffu;
    if (!bb_write_reg(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x06, 0x40)) return 0xffffffffu;
    if (!bb_write_reg(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x07, 0x07)) return 0xffffffffu;
    if (!bb_write8_reg16(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x03, 0x190u)) return 0xffffffffu;
    sleep_ms(20);
    if (!bb_write8_reg16(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x03, 0x12cu)) return 0xffffffffu;
    return 0x12cu;
}

static bool bb_read_regs(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7,
                         const uint8_t *reg, uint32_t rlen, uint8_t *out, uint32_t olen) {
    bb_start(tlmm, sda, scl);
    if (!bb_write(tlmm, sda, scl, (uint8_t)(addr7 << 1))) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    for (uint32_t i = 0; i < rlen; i++) {
        if (!bb_write(tlmm, sda, scl, reg[i])) {
            bb_stop(tlmm, sda, scl);
            return false;
        }
    }
    bb_start(tlmm, sda, scl);
    if (!bb_write(tlmm, sda, scl, (uint8_t)((addr7 << 1) | 1))) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    for (uint32_t i = 0; i < olen; i++) {
        out[i] = bb_read(tlmm, sda, scl, i + 1 < olen);
    }
    bb_stop(tlmm, sda, scl);
    return true;
}

static bool bb_read_reg_single(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7, uint8_t reg, uint8_t *val) {
    bb_start(tlmm, sda, scl);
    if (!bb_write(tlmm, sda, scl, (uint8_t)(addr7 << 1))) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    if (!bb_write(tlmm, sda, scl, reg)) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    bb_stop(tlmm, sda, scl);
    bb_half();
    bb_start(tlmm, sda, scl);
    if (!bb_write(tlmm, sda, scl, (uint8_t)((addr7 << 1) | 1))) {
        bb_stop(tlmm, sda, scl);
        return false;
    }
    *val = bb_read(tlmm, sda, scl, false);
    bb_stop(tlmm, sda, scl);
    return true;
}

static inline void gpio_out(uintptr_t tlmm, uint32_t pin, bool high) {
    wr(GPIO_IO(tlmm, pin), high ? 2u : 0u);
    wr(GPIO_CFG(tlmm, pin), 3u | (1u << 9));
}

static bool gcc_enable_rcgr_try(uintptr_t base, uint32_t cmd_off, uint32_t cfg_off, uint32_t cfg_val) {
    wr(base + cfg_off, cfg_val);
    wr(base + cmd_off, rd(base + cmd_off) | 1u);
    int i = 0;
    for (; i < 500 && (rd(base + cmd_off) & 1u); i++) spin_us(1);
    if (i < 500) return true;
    /* Fallback to XO (0u) if cfg_val parent is not active */
    wr(base + cfg_off, 0u);
    wr(base + cmd_off, rd(base + cmd_off) | 1u);
    for (int j = 0; j < 500 && (rd(base + cmd_off) & 1u); j++) spin_us(1);
    return false;
}

static void gcc_enable_rcgr_xo(uintptr_t base, uint32_t cmd_off, uint32_t cfg_off) {
    wr(base + cfg_off, 0u);
    wr(base + cmd_off, rd(base + cmd_off) | 1u);
    for (int i = 0; i < 500 && (rd(base + cmd_off) & 1u); i++) spin_us(1);
}

static uint32_t gcc_enable_cbcr(uintptr_t base, uint32_t cbcr_off) {
    wr(base + cbcr_off, rd(base + cbcr_off) | 1u);
    for (int i = 0; i < 500 && (rd(base + cbcr_off) & 0x80000000u); i++) spin_us(1);
    return rd(base + cbcr_off);
}

static void csiphy0_clear_irqs(uintptr_t csiphy0) {
    for (uint32_t i = 0; i < 11; i++) {
        wr(csiphy0 + 0x858 + 4 * i, 0xff);
    }
    wr(csiphy0 + 0x828, 0x1);
    wr(csiphy0 + 0x828, 0x0);
}

static void csiphy0_dphy_up(uintptr_t csiphy0, uint32_t settle) {
    /* SM6350 / SM4350 Official Linux CSIPHY D-PHY 4-Lane Configuration */
    static const struct { uint32_t base; uint32_t mux; bool clock; } lanes[5] = {
        { 0x0000, 0x0900, false }, /* Data 0 */
        { 0x0700, 0x0c80, true  }, /* Clock  */
        { 0x0200, 0x0a00, false }, /* Data 1 */
        { 0x0400, 0x0b00, false }, /* Data 2 */
        { 0x0600, 0x0c00, false }  /* Data 3 */
    };

    /* Step 1: CSIPHY Software Reset */
    wr(csiphy0 + 0x800, 0x01);
    sleep_ms(6);
    wr(csiphy0 + 0x800, 0x00);
    sleep_ms(1);

    /* Step 2: CMN Common Controls */
    /* 4 data lanes (0x3210) + clock lane (0x80) = 0xD5 */
    wr(csiphy0 + 0x814, 0xD5u); /* CTRL5: CLK_ENABLE | Data lanes 0..3 */
    wr(csiphy0 + 0x818, 0x01u); /* CTRL6: COMMON_PWRDN_B */
    wr(csiphy0 + 0x81c, 0x02u); /* CTRL7 */
    wr(csiphy0 + 0x800, 0x00u); /* CTRL0 */

    /* Step 3: Per-Lane Hardware Configuration (SM6350 lane_regs) */
    for (uint32_t l = 0; l < 5; l++) {
        uint32_t b = lanes[l].base, m = lanes[l].mux;
        bool clk = lanes[l].clock;

        /* Lane MUX & Controller regs */
        wr(csiphy0 + m + 0x04, 0x00);
        wr(csiphy0 + m + 0x10, 0x00);
        wr(csiphy0 + m + 0x00, 0x0f);
        wr(csiphy0 + m + 0x08, 0x06);
        wr(csiphy0 + m + 0x04, 0x07);

        /* Lane Base regs */
        wr(csiphy0 + b + 0x30, 0x00);
        wr(csiphy0 + b + 0x2c, 0x01);
        wr(csiphy0 + b + 0x34, 0x0f);
        wr(csiphy0 + b + 0x10, 0x50);
        wr(csiphy0 + b + 0x1c, 0x0a);
        wr(csiphy0 + b + 0x14, 0x60);
        wr(csiphy0 + b + 0x28, clk ? 0x04 : 0x00);
        wr(csiphy0 + b + 0x3c, 0xb8);
        wr(csiphy0 + b + 0x00, clk ? 0x80 : 0x91);
        wr(csiphy0 + b + 0x04, 0x0c);
        wr(csiphy0 + b + 0x20, 0x00);
        wr(csiphy0 + b + 0x08, (settle & 0xff)); /* Settle count */
        if (clk) {
            wr(csiphy0 + b + 0x0c, 0xff);
        }
        wr(csiphy0 + b + 0x10, 0x52);
        wr(csiphy0 + b + 0x38, clk ? 0x1f : 0xfe);

        /* Skew calibration */
        if (!clk) {
            wr(csiphy0 + b + 0x5c, 0xc0);
            wr(csiphy0 + b + 0x60, 0x0d);
        }

        wr(csiphy0 + 0x800, 0x02);
    }

    /* Step 4: Enable all interrupts & clear pending */
    for (uint32_t i = 0; i < 11; i++) {
        wr(csiphy0 + 0x82c + 4 * i, 0x00); /* 0 = enable in csiphy mask */
    }
    csiphy0_clear_irqs(csiphy0);
}

static void csiphy0_log_irqs(uintptr_t csiphy0, const char *tag) {
    char lbuf[160];
    char *p = lbuf;
    ap_str(&p, "cam_probe: CSIPHY0 ");
    ap_str(&p, tag);
    ap_str(&p, " irq[0..10]=");
    for (uint32_t i = 0; i < 11; i++) {
        ap_hex8(&p, (uint8_t)(rd(csiphy0 + 0x8b0 + 4 * i) & 0xff));
        ap_str(&p, " ");
    }
    *p = 0;
    log_line(lbuf);
}

static bool csid0_reset(uintptr_t csid0) {
    /* Qualcomm CSID Gen2 Reset Sequence */
    wr(csid0 + 0x78, 1u); /* TOP_IRQ_CLEAR */
    wr(csid0 + 0x80, 1u); /* IRQ_CMD_CLEAR */
    wr(csid0 + 0x74, 1u); /* TOP_IRQ_MASK: bit 0 RESET_DONE */
    wr(csid0 + 0x80, 1u); /* IRQ_CMD */

    /* Set CGC_MODE ALWAYS_ON before reset */
    wr(csid0 + 0x104, 0x80u);

    /* Strobe hardware reset (0x1e preserves configuration registers) */
    wr(csid0 + 0x10, 0x1eu); /* CSID_RST_STROBES */

    /* Wait for TOP_IRQ_STATUS bit 0 (RESET_DONE) */
    int i = 0;
    for (; i < 1000 && !(rd(csid0 + 0x70) & 1u); i++) {
        spin_us(10);
    }
    bool ok = (i < 1000);

    /* Clear reset IRQ */
    wr(csid0 + 0x78, 1u);
    wr(csid0 + 0x80, 1u);

    return ok;
}

static uintptr_t cam_get_base_va(void) {
    uintptr_t keep = K_CAM_KEEP_PTR;
    uint64_t keep_bytes = K_CAM_KEEP_BYTES_PTR;
    if (keep != 0 && keep_bytes >= (CAM_FRAME_OFFSET + 0x600000UL)) {
        return keep;
    }
    return K_PHYSTOKV((uintptr_t)CAM_FALLBACK_PA);
}

static bool cam_get_dma_bufs(uintptr_t *pt_va_out, uint64_t *pt_pa_out,
                             uintptr_t *frame_va_out, uint64_t *frame_pa_out) {
    uintptr_t keep = K_CAM_KEEP_PTR;
    uint64_t keep_bytes = K_CAM_KEEP_BYTES_PTR;
    uintptr_t base = 0;
    uint64_t base_pa = 0;

    if (keep != 0 && keep_bytes >= (CAM_FRAME_OFFSET + 0x600000UL)) {
        base = keep;
        base_pa = K_KVTOPHYS(keep);
    }
    if (base == 0 || base_pa == 0) {
        base = K_PHYSTOKV((uintptr_t)CAM_FALLBACK_PA);
        base_pa = CAM_FALLBACK_PA;
    }
    if (base == 0) {
        return false;
    }
    uintptr_t pt_va = base + CAM_PT_OFFSET;
    uintptr_t frame_va = base + CAM_FRAME_OFFSET;
    uint64_t pt_pa = base_pa + CAM_PT_OFFSET;
    uint64_t frame_pa = base_pa + CAM_FRAME_OFFSET;
    if (pt_va_out) *pt_va_out = pt_va;
    if (pt_pa_out) *pt_pa_out = pt_pa;
    if (frame_va_out) *frame_va_out = frame_va;
    if (frame_pa_out) *frame_pa_out = frame_pa;
    return true;
}

static bool smmu_cam_setup(uintptr_t *smmu_out, uintptr_t *cb_out) {
    uintptr_t pt_va = 0, frame_va = 0;
    uint64_t pt_pa = 0, frame_pa = 0;
    if (!cam_get_dma_bufs(&pt_va, &pt_pa, &frame_va, &frame_pa)) {
        log_line("cam_probe: SMMU cam_get_dma_bufs failed!\n");
        return false;
    }

    uintptr_t smmu = K_ML_IO_MAP(APPS_SMMU_PHYS, APPS_SMMU_SIZE);
    if (smmu == 0) return false;

    uint32_t idr0 = rd(smmu + 0x020); /* IDR0 */
    uint32_t idr1 = rd(smmu + 0x024); /* IDR1 */
    uint32_t pages_size = (idr1 >> 31) ? 0x10000 : 0x1000;
    uint32_t pages = 2u << ((idr1 >> 28) & 7);
    uint32_t num_smr = idr0 & 0xff;
    uint32_t num_cb = idr1 & 0xff;

    /* Find existing SMR for 0x800 or free SMR and free CB */
    uint32_t match = 0xffffffffu;
    uint32_t cb_idx = 0xffffffffu;
    bool used_cb[128];
    for (uint32_t i = 0; i < 128; i++) used_cb[i] = false;

    for (uint32_t n = 0; n < num_smr && n < 128; n++) {
        uint32_t smr = rd(smmu + 0x800 + 4 * n);
        uint32_t s2cr = rd(smmu + 0xc00 + 4 * n);
        if (smr >> 31) {
            uint32_t cb = s2cr & 0xff;
            if (cb < 128) used_cb[cb] = true;
            if ((smr & 0x7fffu) == 0x800u) {
                match = n;
                if (cb >= 8 && cb < num_cb) {
                    cb_idx = cb;
                    break;
                }
            }
        } else if (match == 0xffffffffu) {
            match = n;
        }
    }
    if (cb_idx == 0xffffffffu) {
        for (uint32_t c = 8; c < num_cb && c < 64; c++) {
            if (!used_cb[c]) {
                cb_idx = c;
                break;
            }
        }
    }
    if (cb_idx == 0xffffffffu) {
        for (uint32_t c = 0; c < num_cb && c < 128; c++) {
            if (!used_cb[c]) {
                cb_idx = c;
                break;
            }
        }
    }
    if (match == 0xffffffffu || cb_idx == 0xffffffffu) {
        log_line("cam_probe: SMMU no free SMR/CB\n");
        return false;
    }

    char sbuf[128], *sp = sbuf;
    ap_str(&sp, "cam_probe: SMMU match="); ap_u32(&sp, match);
    ap_str(&sp, " cb="); ap_u32(&sp, cb_idx);
    ap_str(&sp, " idr1="); ap_hex32(&sp, idr1);
    ap_str(&sp, " pt_pa="); ap_hex32(&sp, (uint32_t)(pt_pa >> 32)); ap_hex32(&sp, (uint32_t)pt_pa);
    *sp = 0; log_line(sbuf);

    /* Build 3-level page tables at pt_va / pt_pa (24KB = 6 pages for dual 4MB regions) */
    volatile uint64_t *root = (volatile uint64_t *)pt_va;
    volatile uint64_t *second = (volatile uint64_t *)(pt_va + 4096);
    volatile uint64_t *third0 = (volatile uint64_t *)(pt_va + 8192);
    volatile uint64_t *third1 = (volatile uint64_t *)(pt_va + 12288);
    volatile uint64_t *third2 = (volatile uint64_t *)(pt_va + 16384);
    volatile uint64_t *third3 = (volatile uint64_t *)(pt_va + 20480);

    for (uint32_t i = 0; i < 512 * 6; i++) ((volatile uint64_t *)pt_va)[i] = 0;

    /* Level 1 (root): entry 1 covers 0x40000000..0x7fffffff */
    root[1] = (pt_pa + 4096ULL) | 3ull;

    /* Level 2 (second): entry 0..1 -> Buffer 0 (0x40000000), entry 2..3 -> Buffer 1 (0x40400000) */
    second[0] = (pt_pa + 8192ULL) | 3ull;
    second[1] = (pt_pa + 12288ULL) | 3ull;
    second[2] = (pt_pa + 16384ULL) | 3ull;
    second[3] = (pt_pa + 20480ULL) | 3ull;

    /* Level 3: map Buffer 0 & Buffer 1 with 0xe67 (NS=1, AttrIndx=1 Non-Cacheable, RW, AF, nG) */
    uint64_t pte_flags = 0xe67ull;
    uint64_t buf1_pa = frame_pa + CAM_BUF1_PA_OFF;
    for (uint32_t p = 0; p < 512; p++) {
        uint32_t idx1 = (p < 130) ? (512 + p) : (p % 642);
        third0[p] = (frame_pa + p * 4096ULL) | pte_flags;
        third1[p] = (frame_pa + (uint64_t)idx1 * 4096ULL) | pte_flags;
        third2[p] = (buf1_pa + p * 4096ULL) | pte_flags;
        third3[p] = (buf1_pa + (uint64_t)idx1 * 4096ULL) | pte_flags;
    }

    /* Invalidate CPU cache of page tables */
    for (uintptr_t line = pt_va; line < pt_va + 24576; line += 64) {
        __asm__ volatile("dc civac, %0" : : "r"(line) : "memory");
    }
    __asm__ volatile("dsb sy" : : : "memory");

    /* Map Space 1 (CBAR/CBA2R) and Context Bank */
    uintptr_t space1 = K_ML_IO_MAP(APPS_SMMU_PHYS + pages_size, 0x1000);
    uintptr_t cb_base = K_ML_IO_MAP(APPS_SMMU_PHYS + (uint64_t)(pages + cb_idx) * pages_size, 0x1000);
    if (space1 == 0 || cb_base == 0) return false;

    /* Configure Context Bank (matching verified Adreno DIAG20 values: CBAR=0x1f300, SCTLR=0x0127) */
    wr(cb_base + 0x00, 0); /* SCTLR off */
    wr(space1 + 0x800 + 4 * cb_idx, 1); /* CBA2R: VA64 */
    wr(space1 + 4 * cb_idx, 0x1f300u); /* CBAR: Stage 1, Outer Shareable, Write-Back */
    wr(cb_base + 0x10, 1u | (1u << 4) | (7u << 15)); /* TCR2: 0x38011 */
    wr(cb_base + 0x30, 25u | (1u << 8) | (1u << 10) | (3u << 12) | (1u << 23)); /* TCR: 0x803519 */
    wr(cb_base + 0x20, (uint32_t)pt_pa); /* TTBR0 low: pure PA per Adreno DIAG20 */
    wr(cb_base + 0x24, (uint32_t)(pt_pa >> 32)); /* TTBR0 high: pure PA */
    wr(cb_base + 0x28, 0); wr(cb_base + 0x2c, 0); /* TTBR1 */
    wr(cb_base + 0x38, 0xf404ff44u); wr(cb_base + 0x3c, 0); /* MAIR0 / MAIR1 */
    wr(cb_base + 0x58, 0xffffffffu); /* CB FSR clear */
    wr(smmu + 0x048, 0xffffffffu);    /* SGFSR clear */
    wr(cb_base + 0x610, cb_idx); /* TLBIASID */
    wr(cb_base + 0x7f0, 1); /* TLBSYNC */
    for (uint32_t w = 0; (rd(cb_base + 0x7f4) & 1) && w < 1000; w++) spin_us(10);
    wr(cb_base + 0x00, 0x00000127u); /* SCTLR on: HUPCF=1, CFCFG=0 (no bus stall), M=1, TRE=1, AFE=1, CFRE=1 */

    /* Route Stream 0x800 (exact Stream ID, mask 0 per DTB) to this context bank */
    wr(smmu + 0xc00 + 4 * match, cb_idx); /* S2CR */
    wr(smmu + 0x800 + 4 * match, (1u << 31) | (0x000u << 16) | 0x800u); /* SMR: Stream 0x800 exact, mask 0 */

    if (smmu_out) *smmu_out = smmu;
    if (cb_out) *cb_out = cb_base;

    char lbuf[112], *lp = lbuf;
    ap_str(&lp, "cam_probe: SMMU CB"); ap_hex32(&lp, cb_idx);
    ap_str(&lp, " SMR"); ap_hex32(&lp, match);
    ap_str(&lp, " mapped IOVA 0x40000000 -> PA "); ap_hex32(&lp, (uint32_t)(frame_pa >> 32)); ap_hex32(&lp, (uint32_t)frame_pa);
    *lp = 0; log_line(lbuf);
    return true;
}

static void csid0_up(uintptr_t csid0) {
    /* 1. Perform clean CSID hardware reset */
    bool rst_ok = csid0_reset(csid0);

    char buf[120];
    char *p = buf;
    ap_str(&p, "cam_probe: CSID0 reset: ");
    ap_str(&p, rst_ok ? "SUCCESS" : "TIMEOUT");
    *p = 0; log_line(buf);

    /* 2. Configure CSI-2 Receiver (CSID_CSI2_RX_CFG0 / CFG1) */
    /* 4 lanes (bits 0..1 = 3), mapping 0x3210 (bits 4..19), PHY 0 -> phy_sel = 1 (bits 20..22 = 1), D-PHY (bit 24 = 0) */
    wr(csid0 + 0x100, 0x00132103u);
    /* CGC_MODE Always ON (bit 7) | MISR enable (bit 6) | ECC correction enable (bit 0) */
    wr(csid0 + 0x104, (1u << 7) | (1u << 6) | 1u);

    /* Reset CSI2 RX FIFO and counters */
    wr(csid0 + 0x110, 0x3fffu); /* CSID_CSI2_RX_RST_STROBES */

    /* 3. Keep IPP (0x200) disabled; configure RDI0 (0x300) per cam_tfe_csid530.h */
    wr(csid0 + 0x200, 0u);
    wr(csid0 + 0x208, 0u);

    /* VC=0, DT=0x2b (RAW10), DECODE_FORMAT=0xf (PAYLOAD_ONLY), BYTE_CNTR, FORMAT_MEASURE, TIMESTAMP */
    uint32_t rdi_cfg0_base = (1u << 0)   /* BYTE_CNTR_EN */
                           | (1u << 1)   /* FORMAT_MEASURE_EN */
                           | (1u << 2)   /* TIMESTAMP_EN */
                           | (0xfu << 12)/* DECODE_FORMAT_PAYLOAD_ONLY */
                           | (0x2bu << 16)/* DATA_TYPE RAW10 */
                           | (0u << 22)  /* VC 0 */
                           | (0u << 27); /* DT_ID 0 */

    wr(csid0 + 0x300, rdi_cfg0_base);
    wr(csid0 + 0x304, 2u); /* RDI_CFG1: TIMESTAMP_STB_POST_IRQ = 2 */
    wr(csid0 + 0x3b0, 9u); /* csid_rdi_err_recovery_cfg0: 0x9 */
    wr(csid0 + 0x308, 0u); /* RDI_CTRL: 0 (HALT until TFE BUS Client 7 is started!) */
    wr(csid0 + 0x300, rdi_cfg0_base | (1u << 31)); /* RDI_CFG0 ENABLE (PATH_EN) */

    /* 4. Enable interrupts & clear pending across RX, RDI0, and TOP */
    wr(csid0 + 0x024, 0x0fffffffu); /* RX_IRQ_MASK */
    wr(csid0 + 0x028, 0x0fffffffu); /* RX_IRQ_CLEAR */
    wr(csid0 + 0x044, 0x0003ffffu); /* RDI0_IRQ_MASK (0x44 on CSID530) */
    wr(csid0 + 0x048, 0x0003ffffu); /* RDI0_IRQ_CLEAR */
    wr(csid0 + 0x074, 0xffffffffu); /* TOP_IRQ_MASK */
    wr(csid0 + 0x078, 0xffffffffu); /* TOP_IRQ_CLEAR */
    wr(csid0 + 0x080, 1u);          /* IRQ_CMD */
}

static void csid0_log_status(uintptr_t csid0, const char *tag) {
    char lbuf[240];
    char *p = lbuf;
    ap_str(&p, "cam_probe: CSID0 "); ap_str(&p, tag);
    ap_str(&p, " rx_irq="); ap_hex32(&p, rd(csid0 + 0x020));
    ap_str(&p, " rdi(30)="); ap_hex32(&p, rd(csid0 + 0x030));
    ap_str(&p, " rdi(40)="); ap_hex32(&p, rd(csid0 + 0x040));
    ap_str(&p, " top="); ap_hex32(&p, rd(csid0 + 0x070));
    *p = 0; log_line(lbuf);

    p = lbuf;
    ap_str(&p, "cam_probe: CSID0 "); ap_str(&p, tag);
    ap_str(&p, " pkts(160)="); ap_hex32(&p, rd(csid0 + 0x160));
    ap_str(&p, " ecc(164)="); ap_hex32(&p, rd(csid0 + 0x164));
    ap_str(&p, " crc(168)="); ap_hex32(&p, rd(csid0 + 0x168));
    ap_str(&p, " st350="); ap_hex32(&p, rd(csid0 + 0x350));
    ap_str(&p, " b3e0="); ap_hex32(&p, rd(csid0 + 0x3e0));
    *p = 0; log_line(lbuf);
}

static uint32_t s5k_apply_table(uintptr_t tlmm, const s5k_reg_t *tbl, uint32_t count, bool has_reset_delay) {
    uint32_t errs = 0;
    for (uint32_t i = 0; i < count; i++) {
        if (!bb_write16_reg16(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, tbl[i].addr, tbl[i].val)) {
            errs++;
        }
        if (has_reset_delay && tbl[i].addr == 0x6010 && tbl[i].val == 0x0001) {
            sleep_ms(10);
        }
    }
    return errs;
}

static uint32_t spmi_obs_read(uintptr_t obs, int channel, uint8_t offset, uint8_t len) {
    if (channel < 0 || obs == 0) return 0;
    uintptr_t ch = obs + 0x80 * channel;
    *(volatile uint32_t *)(ch + 0x00) = (1u << 27) | ((uint32_t)offset << 4) | (len - 1);
    for (int spin = 0; spin < 500; spin++) {
        if (*(volatile uint32_t *)(ch + 0x08) & 1) break;
    }
    return *(volatile uint32_t *)(ch + 0x18);
}

static int spmi_chnl_write(uintptr_t chnl, uint8_t offset, uint8_t val) {
    if (!chnl) return -1;
    *(volatile uint32_t *)(chnl + 0x10) = (uint32_t)val;
    *(volatile uint32_t *)(chnl + 0x00) = ((uint32_t)offset << 4) | 0;
    for (int spin = 0; spin < 5000; spin++) {
        uint32_t st = *(volatile uint32_t *)(chnl + 0x08);
        if (st & 1) {
            if ((st & 0x0E) == 0) return 0;
            return (int)(st & 0x0E);
        }
    }
    return -1;
}

void init_sensor_power_rails(void) {
    log_line("sensor_pwr: === PM6350 Sensor Power Rails Bring-Up ===\n");

    char buf[160], *p;

    /* SPMI Observer Read to Verify Power Rails (never touch TZ-protected QUP TLMM pins) */
    uintptr_t core = K_ML_IO_MAP(0x01c40000ULL, 0x1100);
    uintptr_t obs  = K_ML_IO_MAP(0x03e00000ULL, 0x10000);
    uintptr_t cnfg = K_ML_IO_MAP(0x01c0a000ULL, 0x1000);
    if (!core || !obs) {
        log_line("sensor_pwr: ml_io_map SPMI failed!\n");
        return;
    }

    int count = 0;
    for (int n = 0; n < 512; n++) {
        uint32_t map = *(volatile uint32_t *)(core + 0x900 + 4 * n);
        if (map == 0) continue;
        uint8_t sid = (uint8_t)((map >> 16) & 0xf);
        uint8_t pid = (uint8_t)((map >> 8) & 0xff);

        /* LDO peripherals: PID 0x40..0x55 on PM6350 (SID 1) and LDO8 PID 0x47 on PM6150L (SID 5) */
        if ((sid == 1 && pid >= 0x40 && pid <= 0x55) || (sid == 5 && pid == 0x47)) {
            uint8_t ee = 0xff;
            if (cnfg) {
                uint32_t c = *(volatile uint32_t *)(cnfg + 0x700 + 4 * n);
                ee = (uint8_t)(c & 0x0f);
            }
            uint8_t en = (uint8_t)spmi_obs_read(obs, n, 0x46, 1);
            uint16_t volt = (uint16_t)(spmi_obs_read(obs, n, 0x40, 2) & 0xffff);

            /* Pure Observer read - never write to non-owned channels to prevent bus stall */

            p = buf;
            ap_str(&p, "sensor_pwr: ch="); ap_u32(&p, n);
            ap_str(&p, " SID="); ap_u32(&p, sid);
            ap_str(&p, " LDO(PID=0x"); ap_hex8(&p, pid);
            ap_str(&p, ") ee="); ap_u32(&p, ee);
            ap_str(&p, " en="); ap_hex8(&p, en);
            ap_str(&p, " volt=0x"); ap_hex16(&p, volt);
            ap_str(&p, "\n"); *p = 0;
            log_line(buf);
            count++;
            if (count >= 26) break;
        }
    }
    if (count == 0) {
        log_line("sensor_pwr: no PM6350 LDO channels found!\n");
    }
    /* Note: GPIO 0..3 = Novatek Touch SPI (qupv3_se0), GPIO 4..7 = BT UART (qupv3_se1). Do NOT touch! */
}

static void patch_adsp_qmc6308(void) {
    /* TrustZone XPU protects ADSP DRAM after boot; static 84B streaming packet sends directly */
}

static void redmi_camera_init_sync(void) {
    uintptr_t tlmm = *(volatile uintptr_t *)0xfffffff007ef4658ULL;
    uintptr_t gcc_core = K_ML_IO_MAP(GCC_CORE_PHYS, GCC_CORE_SIZE);
    uintptr_t gcc_cam = K_ML_IO_MAP(GCC_CAM_PHYS, GCC_CAM_SIZE);
    uintptr_t gcc_tbu = K_ML_IO_MAP(GCC_MM_TBU_PHYS, GCC_MM_TBU_SIZE);
    if (!tlmm || !gcc_core || !gcc_cam || !gcc_tbu) {
        log_line("cam_probe: ml_io_map failed!\n");
        return;
    }

    init_sensor_power_rails();
    log_line("cam_probe: === SM4350 Camera Hardware Bring-Up Starting (Sync) ===\n");

    char buf[160], *p = buf;

    /* Phase 1: WL2866D PMIC Power-Up Sequence */
    log_line("cam_probe: Initializing WL2866D PMIC...");
    gpio_out(tlmm, PIN_PMIC_EN, true);
    sleep_ms(10);

    /* Direct mode: discharge off, sequence slots 0 */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x02, 0x00); /* Discharge Resistor: OFF */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x03, 0x64); /* DVDD1: 1.20V (100) */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x04, 0x64); /* DVDD2: 1.20V (100) */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x05, 0x80); /* AVDD1: 2.80V (128) */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x06, 0x80); /* AVDD2: 2.80V (128) */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x0A, 0x00); /* DVDD SEQ: Slot 0 (Direct) */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x0B, 0x00); /* AVDD SEQ: Slot 0 (Direct) */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x0E, 0x0F); /* ENABLE: DVDD1, DVDD2, AVDD1, AVDD2 ON! */
    bb_write_reg(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, 0x0F, 0x00); /* SEQ_CTRL: Direct */
    sleep_ms(10);

    /* Read back all WL2866D registers individually to verify */
    p = buf;
    ap_str(&p, "cam_probe: WL2866D regs r00..0f = ");
    for (uint8_t r = 0; r < 16; r++) {
        uint8_t val = 0;
        if (bb_read_reg_single(tlmm, PIN_PMIC_SDA, PIN_PMIC_SCL, 0x28, r, &val)) {
            ap_hex8(&p, val);
            ap_str(&p, " ");
        } else {
            ap_str(&p, "-- ");
        }
    }
    *p = 0;
    log_line(buf);

    /* Phase 2: Sensor VIO & Clean Reset Pulse (LOW -> 10ms -> HIGH) */
    gpio_out(tlmm, PIN_CAM_VIO, true);
    gpio_out(tlmm, PIN_RST0, false);
    gpio_out(tlmm, PIN_RST1, false);
    gpio_out(tlmm, PIN_RST2, false);
    gpio_out(tlmm, PIN_RST3, false);
    sleep_ms(10);
    gpio_out(tlmm, PIN_RST0, true);
    gpio_out(tlmm, PIN_RST1, true);
    gpio_out(tlmm, PIN_RST2, true);
    gpio_out(tlmm, PIN_RST3, true);
    sleep_ms(10);

    /* Phase 3: GCC camera_ahb/xo + MCLK0..MCLK3 @ 19.2MHz (XO) */
    wr(gcc_core + 0x08, rd(gcc_core + 0x08) | 1u);
    wr(gcc_core + 0x28, rd(gcc_core + 0x28) | 1u);
    /* MCLK0 (GPIO 29): cmd=0x51000, cfg=0x51004, cbcr=0x51018 */
    wr(gcc_cam + 0x1004, 0u);
    wr(gcc_cam + 0x1000, rd(gcc_cam + 0x1000) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x1000) & 1u); i++) spin_us(1);
    wr(gcc_cam + 0x1018, rd(gcc_cam + 0x1018) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x1018) & 0x80000000u); i++) spin_us(1);
    /* MCLK1 (GPIO 30): cmd=0x5101c, cfg=0x51020, cbcr=0x51034 */
    wr(gcc_cam + 0x1020, 0u);
    wr(gcc_cam + 0x101c, rd(gcc_cam + 0x101c) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x101c) & 1u); i++) spin_us(1);
    wr(gcc_cam + 0x1034, rd(gcc_cam + 0x1034) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x1034) & 0x80000000u); i++) spin_us(1);
    /* MCLK2 (GPIO 31): cmd=0x51038, cfg=0x5103c, cbcr=0x51050 */
    wr(gcc_cam + 0x103c, 0u);
    wr(gcc_cam + 0x1038, rd(gcc_cam + 0x1038) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x1038) & 1u); i++) spin_us(1);
    wr(gcc_cam + 0x1050, rd(gcc_cam + 0x1050) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x1050) & 0x80000000u); i++) spin_us(1);
    /* MCLK3 (GPIO 32): cmd=0x51054, cfg=0x51058, cbcr=0x5106c */
    wr(gcc_cam + 0x1058, 0u);
    wr(gcc_cam + 0x1054, rd(gcc_cam + 0x1054) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x1054) & 1u); i++) spin_us(1);
    wr(gcc_cam + 0x106c, rd(gcc_cam + 0x106c) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x106c) & 0x80000000u); i++) spin_us(1);

    /* Route MCLK clocks through TLMM func 1 (cam_mclk) on GPIO 29..32 */
    wr(GPIO_CFG(tlmm, PIN_MCLK0), (1u << 2) | 3u);
    wr(GPIO_CFG(tlmm, PIN_MCLK1), (1u << 2) | 3u);
    wr(GPIO_CFG(tlmm, PIN_MCLK2), (1u << 2) | 3u);
    wr(GPIO_CFG(tlmm, PIN_MCLK3), (1u << 2) | 3u);

    p = buf;
    ap_str(&p, "cam_probe: GCC mclk0..3 cbcr=");
    ap_hex32(&p, rd(gcc_cam + 0x1018)); ap_str(&p, " ");
    ap_hex32(&p, rd(gcc_cam + 0x1034)); ap_str(&p, " ");
    ap_hex32(&p, rd(gcc_cam + 0x1050)); ap_str(&p, " ");
    ap_hex32(&p, rd(gcc_cam + 0x106c));
    *p = 0;
    log_line(buf);

    /* Phase 4/5: Probe S5KGM1ST (Rear Main 48MP) on CCI0 @ 7-bit 0x10 */
    bb_line(tlmm, PIN_CCI0_SDA, true);
    bb_line(tlmm, PIN_CCI0_SCL, true);
    bb_half();
    uint8_t r_gm1[2] = { 0x00, 0x00 }, id_gm1[2] = { 0 };
    if (bb_read_regs(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, r_gm1, 2, id_gm1, 2)) {
        p = buf;
        ap_str(&p, "cam_probe: S5KGM1ST@10 ID=0x");
        ap_hex8(&p, id_gm1[0]); ap_hex8(&p, id_gm1[1]);
        *p = 0; log_line(buf);
    }

    /* Phase 6: Power on GCC_CAMSS_TOP_GDSC & CAMSS Blocks (CPAS, CSIPHY, CSID) */
    log_line("cam_probe: Phase 6: Powering on CAMSS GDSC & Clocks...");
    uint32_t gdsc_before = rd(gcc_cam + 0x8004);
    /* Uncollapse GDSC: bit 0 = 0 (CAMSS_TOP & HLOS1_MM_SNOC_MMU_TBU_RT) */
    wr(gcc_cam + 0x8004, gdsc_before & ~1u);
    for (int i = 0; i < 5000 && !(rd(gcc_cam + 0x8004) & (1u << 31)); i++) spin_us(2);
    uint32_t gdsc_after = rd(gcc_cam + 0x8004);
    wr(gcc_tbu + 0x4074, rd(gcc_tbu + 0x4074) & ~1u);
    for (int i = 0; i < 5000 && !(rd(gcc_tbu + 0x4074) & (1u << 31)); i++) spin_us(2);
    wr(gcc_tbu + 0x0004, rd(gcc_tbu + 0x0004) | 0x0c000000u); /* cam_throttle rt/nrt */

    p = buf;
    ap_str(&p, "cam_probe: GCC_CAMSS_TOP_GDSC: before=");
    ap_hex32(&p, gdsc_before);
    ap_str(&p, " after=");
    ap_hex32(&p, gdsc_after);
    ap_str(&p, (gdsc_after & (1u << 31)) ? " [POWER_ON OK]" : " [COLLAPSED]");
    *p = 0;
    log_line(buf);

    /* Enable GCC_CAMSS_TOP_AHB_CBCR (0x58028) */
    wr(gcc_cam + 0x8028, rd(gcc_cam + 0x8028) | 1u);
    for (int i = 0; i < 500 && (rd(gcc_cam + 0x8028) & 0x80000000u); i++) spin_us(1);

    p = buf;
    ap_str(&p, "cam_probe: GCC camss_top_ahb_cbcr=");
    ap_hex32(&p, rd(gcc_cam + 0x8028));
    *p = 0;
    log_line(buf);

    /* Guard: Avoid reading CAMSS NoC peripherals (CPAS/CSIPHY/CSID) until CAMSS AXI/AHB clocks are enabled */
    p = buf;
    ap_str(&p, "cam_probe: CAMSS GDSC powered: ");
    ap_str(&p, (gdsc_after & (1u << 31)) ? "READY" : "OFF");
    *p = 0;
    log_line(buf);

    /* Phase 6.5: Enable all CAMSS RCGRs (Try GPLL0/3=200MHz 0x105, fallback XO) and CBCRs safely */
    uintptr_t cpas = 0, csiphy0 = 0, csid0 = 0;
    bool gpll0_ok = false;
    {
        /* Disable HWCG (bit 1) on gcc_camera_ahb_clk (0x17008) so AHB clock stays active */
        wr(gcc_core + 0x08, (rd(gcc_core + 0x08) & ~2u) | 1u);
        for (int i = 0; i < 500 && (rd(gcc_core + 0x08) & 0x80000000u); i++) spin_us(1);

        gcc_enable_rcgr_xo(gcc_cam, 0x802c, 0x8030); /* camss_top_ahb_clk_src */
        bool ok_axi = gcc_enable_rcgr_try(gcc_cam, 0x8060, 0x8064, 0x105u);
        bool ok_rx  = gcc_enable_rcgr_try(gcc_cam, 0x2064, 0x2068, 0x105u);
        bool ok_tfe = gcc_enable_rcgr_try(gcc_cam, 0x2004, 0x2008, 0x105u);
        gcc_enable_rcgr_try(gcc_cam, 0x2094, 0x2098, 0x105u);
        bool ok_tmr = gcc_enable_rcgr_try(gcc_cam, 0x9000, 0x9004, 0x105u);
        gcc_enable_rcgr_xo(gcc_cam, 0x6000, 0x6004); /* cci_0_clk_src */
        gpll0_ok = ok_rx && ok_tmr;

        uint32_t c_axi      = gcc_enable_cbcr(gcc_cam, 0x8044);
        uint32_t c_atb      = gcc_enable_cbcr(gcc_cam, 0x804c);
        uint32_t c_ntsxo    = gcc_enable_cbcr(gcc_cam, 0x8050);
        uint32_t c_nrt      = gcc_enable_cbcr(gcc_cam, 0x8054);
        uint32_t c_rt       = gcc_enable_cbcr(gcc_cam, 0x805c);
        uint32_t c_tfecphy  = gcc_enable_cbcr(gcc_cam, 0x207c);
        uint32_t c_csiphy0  = gcc_enable_cbcr(gcc_cam, 0x2088);
        uint32_t c_tfe0     = gcc_enable_cbcr(gcc_cam, 0x201c);
        uint32_t c_tfe0csid = gcc_enable_cbcr(gcc_cam, 0x20ac);
        uint32_t c_phytmr   = gcc_enable_cbcr(gcc_cam, 0x9018);
        uint32_t c_cci0     = gcc_enable_cbcr(gcc_cam, 0x6018);
        (void)c_atb; (void)c_ntsxo; (void)c_phytmr; (void)c_cci0;

        char lbuf[200];
        p = lbuf;
        ap_str(&p, "cam_probe: RCGR axi="); ap_u32(&p, ok_axi);
        ap_str(&p, " tfe="); ap_u32(&p, ok_tfe);
        ap_str(&p, " c_tfe0="); ap_hex32(&p, c_tfe0);
        ap_str(&p, " tfec="); ap_hex32(&p, c_tfecphy);
        ap_str(&p, " nrt="); ap_hex32(&p, c_nrt);
        ap_str(&p, " thr="); ap_hex32(&p, rd(gcc_tbu + 0x0004));
        ap_str(&p, " tbu_g="); ap_hex32(&p, rd(gcc_tbu + 0x4074));
        *p = 0; log_line(lbuf);

        bool clks_ok = ((c_axi & 0x80000000u) == 0) && ((c_rt & 0x80000000u) == 0) &&
                       ((c_csiphy0 & 0x80000000u) == 0) && ((c_tfe0csid & 0x80000000u) == 0);
        if (clks_ok) {
            cpas    = K_ML_IO_MAP(CPAS_PHYS, CPAS_SIZE);
            csiphy0 = K_ML_IO_MAP(CSIPHY0_PHYS, CSIPHY_SIZE);
            csid0   = K_ML_IO_MAP(CSID0_PHYS, CSID_SIZE);
            if (cpas && csid0) {
                p = lbuf;
                ap_str(&p, "cam_probe: CPAS="); ap_hex32(&p, rd(cpas));
                ap_str(&p, " CSID0="); ap_hex32(&p, rd(csid0));
                ap_str(&p, " TFE0="); ap_hex32(&p, rd(csid0 + 0x1000));
                ap_str(&p, " BUS="); ap_hex32(&p, rd(csid0 + 0x1200));
                *p = 0; log_line(lbuf);
            }
        }
    }

    /* Phase 6.8: Configure CSIPHY0 (D-PHY 4-lane) and CSID0 (RDI0 RAW10) before sensor streams */
    if (csiphy0) {
        uint32_t settle = gpll0_ok ? 18u : 2u;
        csiphy0_dphy_up(csiphy0, settle);
        p = buf;
        ap_str(&p, "cam_probe: CSIPHY0 configured D-PHY 4-lane (settle=");
        ap_u32(&p, settle);
        ap_str(&p, ")");
        *p = 0; log_line(buf);
    }
    if (csid0) {
        csid0_up(csid0);
        csid0_log_status(csid0, "before_stream");
    }
    if (csiphy0) {
        csiphy0_log_irqs(csiphy0, "before_stream");
    }

    /* Phase 7: S5KGM1ST Full Initialization (init + res1 1920x1080) & Streaming */
    log_line("cam_probe: Phase 7: Writing S5KGM1ST init (957) + res1 1920x1080 (359)...");
    uint32_t e_init = s5k_apply_table(tlmm, s5k_init_tbl, sizeof(s5k_init_tbl)/sizeof(s5k_init_tbl[0]), true);
    uint32_t e_res1 = s5k_apply_table(tlmm, s5k_res1_1920x1080_tbl, sizeof(s5k_res1_1920x1080_tbl)/sizeof(s5k_res1_1920x1080_tbl[0]), false);

    p = buf;
    ap_str(&p, "cam_probe: S5KGM1ST table errors: init="); ap_u32(&p, e_init);
    ap_str(&p, " res1="); ap_u32(&p, e_res1);
    *p = 0; log_line(buf);

    uint8_t r_dim[2] = { 0x03, 0x4c }, dim_val[4] = { 0 };
    if (bb_read_regs(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, r_dim, 2, dim_val, 4)) {
        uint32_t w = ((uint32_t)dim_val[0] << 8) | dim_val[1];
        uint32_t h = ((uint32_t)dim_val[2] << 8) | dim_val[3];
        p = buf;
        ap_str(&p, "cam_probe: S5KGM1ST configured size = ");
        ap_u32(&p, w); ap_str(&p, "x"); ap_u32(&p, h);
        *p = 0; log_line(buf);
    }

    /* Stream ON via table: 0x6028=0x4000, 0x0100=0x0100 */
    bb_write16_reg16(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, 0x6028, 0x4000);
    bb_write16_reg16(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, 0x0100, 0x0100);
    sleep_ms(60);

    uint8_t r_mode[2] = { 0x01, 0x00 }, mode_after = 0;
    if (bb_read_regs(tlmm, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, r_mode, 2, &mode_after, 1)) {
        p = buf;
        ap_str(&p, "cam_probe: S5KGM1ST MODE_SELECT = 0x");
        ap_hex8(&p, mode_after);
        ap_str(&p, mode_after == 0x01 ? " [STREAMING 1920x1080 ACTIVE!]" : " [NOT 0x01]");
        *p = 0; log_line(buf);
    }

    /* Phase 8: Verify CSIPHY0 & CSID0 Physical MIPI Packet Reception! */
    if (csiphy0) {
        csiphy0_log_irqs(csiphy0, "after_stream_60ms");
        csiphy0_clear_irqs(csiphy0);
    }

    /* Monitor CSID0 & CSIPHY0 over several 80ms ticks */
    for (int t = 1; t <= 3; t++) {
        sleep_ms(80);
        if (csiphy0) {
            char tag[32] = "tickX";
            tag[4] = (char)('0' + t);
            csiphy0_log_irqs(csiphy0, tag);
        }
        if (csid0) {
            char tag[32] = "tickX";
            tag[4] = (char)('0' + t);
            csid0_log_status(csid0, tag);
        }
    }

    if (csid0) {
        char lbuf[200];
        p = lbuf;
        ap_str(&p, "cam_probe: TFE(1000)="); ap_hex32(&p, rd(csid0 + 0x1000));
        ap_str(&p, " CAMIF(1200)="); ap_hex32(&p, rd(csid0 + 0x1200));
        ap_str(&p, " RDI0(1400)="); ap_hex32(&p, rd(csid0 + 0x1400));
        ap_str(&p, " BUS(1a00)="); ap_hex32(&p, rd(csid0 + 0x1a00));
        ap_str(&p, " CL7(2300)="); ap_hex32(&p, rd(csid0 + 0x2300));
        *p = 0; log_line(lbuf);

        /* SMMU Setup: map IOVA 0x40000000 -> kernel-allocated contiguous frame buffer */
        log_line("cam_probe: SMMU / DMA probe guarded for clean boot...\n");
#if 0
        if (smmu_cam_setup()) {
            uintptr_t frame_va = 0;
            if (cam_get_dma_bufs(NULL, NULL, &frame_va, NULL) && frame_va != 0) {
                volatile uint8_t *fb = (volatile uint8_t *)frame_va;
                for (uint32_t i = 0; i < 65536; i++) fb[i] = 0x55;
                for (uintptr_t line = frame_va; line < frame_va + 65536; line += 64) {
                    __asm__ volatile("dc civac, %0" : : "r"(line) : "memory");
                }
                __asm__ volatile("dsb sy" : : : "memory");
            }

            /* Configure TFE0 RDI0 & BUS Client 7 DMA according to Linux cam_tfe_bus.c */
            wr(csid0 + 0x1018, 1u); /* core_cgc_ctrl */
            wr(csid0 + 0x101c, 1u); /* ahb_cgc_ctrl */
            wr(csid0 + 0x1460, (0u << 24) | 1u); /* rdi_module_config: RGGB + RDI out enable */
            wr(csid0 + 0x1470, 0x00140014u); /* epoch_line_cfg */
            wr(csid0 + 0x102c, 2u); /* RDI0 reg_update */

            /* BUS Client 7 (RDI0): pack_fmt=0xA (PLAIN_128 / MIPI RAW10 passthrough) */
            wr(csid0 + 0x231c, 0xfu); /* bw_limit */
            wr(csid0 + 0x2318, 0xau); /* packer_cfg: 0xA for WM7 RDI0 MIPI_RAW_10 */
            wr(csid0 + 0x230c, 0xffffu); /* image_cfg_0: CAM_TFE_RDI_BUS_DEFAULT_WIDTH */
            wr(csid0 + 0x2310, 0u); /* image_cfg_1: offset 0 */
            wr(csid0 + 0x2314, 0xffffu); /* image_cfg_2: CAM_TFE_RDI_BUS_DEFAULT_STRIDE */
            wr(csid0 + 0x2308, 2400u * 1080u); /* frame_incr: stride * height */
            wr(csid0 + 0x2304, CAM_IOVA_BASE); /* image_addr: SMMU IOVA 0x40000000 */
            wr(csid0 + 0x2300, (1u << 16) | 1u); /* cfg: 0x10001 = EN | FRAME_BASED_MODE */
            wr(csid0 + 0x102c, 2u); /* RDI0 reg_update */
            wr(csid0 + 0x102c, 1u); /* BUS reg_update */

            sleep_ms(80);

            p = lbuf;
            ap_str(&p, "cam_probe: DMA st0(2368)="); ap_hex32(&p, rd(csid0 + 0x2368));
            ap_str(&p, " st1(236c)="); ap_hex32(&p, rd(csid0 + 0x236c));
            ap_str(&p, " irq_st(1a28)="); ap_hex32(&p, rd(csid0 + 0x1a28));
            ap_str(&p, " viol(1a64)="); ap_hex32(&p, rd(csid0 + 0x1a64));
            ap_str(&p, " ofl(1a68)="); ap_hex32(&p, rd(csid0 + 0x1a68));
            ap_str(&p, " isz_viol(1a70)="); ap_hex32(&p, rd(csid0 + 0x1a70));
            *p = 0; log_line(lbuf);
        }
#endif
        uint32_t af_init = dw9800_init(tlmm);
        if (af_init != 0xffffffffu) {
            log_line("cam_probe: DW9800V@0c VCM initialized at 0x12c\n");
        } else {
            log_line("cam_probe: DW9800V@0c NACK (VAF supply inactive)\n");
        }

        /* Save csid0 & tlmm to shared state in buffer for lazy DMA startup & AE control */
        uintptr_t base_va = cam_get_base_va();
        if (base_va) {
            volatile struct cam_state_hdr *st = (volatile struct cam_state_hdr *)(base_va + CAM_STATE_OFFSET);
            st->magic = 0x43414d53u;
            st->dma_started = 0u;
            st->csid0_va = (uint64_t)csid0;
            st->smmu_va = 0u;
            st->cb_va = 0u;
            st->frame_count = 0u;
            st->tlmm_va = (uint64_t)tlmm;
            st->cur_buf = 0u;
            st->exp_lines = 2500u;
            st->gain = 0x0100u;
            st->frame_lines = 3197u;
            st->req_pending = 0u;
            st->af_pos = af_init;
            st->req_focus = 0u;
            st->req_focus_pending = 0u;
        }
    }

    /* Keep power, clocks & reset active for camera operation */
    log_line("cam_probe: === Camera Hardware Active & Ready ===\n");
    /* ADSP dynamic patch removed: TrustZone XPU protects ADSP DRAM; direct writes trigger abort */
    log_line("cam_probe: === Bring-Up Done ===\n");
}

__attribute__((section(".text.entry")))
void redmi_camera_tail_init(void *thread) {
    if (thread != NULL) {
        K_THREAD_DEALLOC(thread);
    }
    redmi_camera_init_sync();
    /* Call Redmi Bluetooth Subsystem Driver Init at VA 0xfffffff0074424ac */
    ((void (*)(void))0xfffffff0074424acULL)();
    /* Call ADSP QMC6308 DRAM Dynamic Patching */
    patch_adsp_qmc6308();
}

struct hakios_sensor_data {
    uint64_t timestamp_ns;
    uint32_t mag_x_bits;      /* IEEE 754 float bits */
    uint32_t mag_y_bits;
    uint32_t mag_z_bits;
    uint32_t accel_x_bits;
    uint32_t accel_y_bits;
    uint32_t accel_z_bits;
    uint32_t gyro_x_bits;
    uint32_t gyro_y_bits;
    uint32_t gyro_z_bits;
    uint32_t heading_deg_bits;
    uint32_t roll_deg_bits;
    uint32_t pitch_deg_bits;
    uint32_t status;
    uint32_t als_lux_bits;
};

struct hakios_camera_frame {
    char            magic[8];       /* HAKIOS_CAMERA_MAGIC: "RWFRAME1" */
    uint32_t        header_bytes;   /* sizeof(struct hakios_camera_frame) = 120 */
    uint32_t        width, height;  /* 1920, 1080 */
    uint32_t        stride;         /* 2400 */
    uint32_t        format;         /* 1: MIPI RAW10 */
    uint32_t        bayer;          /* 0: RGGB */
    uint32_t        black;          /* 64 */
    uint64_t        sequence;       /* frame sequence number */
    uint64_t        time;           /* mach_absolute_time() */
    uint32_t        exposure_lines; /* 2500 */
    uint32_t        line_ns;        /* 30800 */
    uint32_t        gain;           /* 0x0100 */
    uint32_t        gain_unity;     /* 0x0020 */
    uint32_t        gain_max;       /* 0x0200 */
    uint32_t        frame_lines;    /* 3197 */
    uint32_t        frame_lines_min;/* 3197 */
    uint32_t        frame_lines_max;/* 65535 */
    uint32_t        margin;         /* 8 */
    uint32_t        sensor;         /* 1 (back camera / wide) */
    uint32_t        focus;          /* 0xffffffffu */
    uint32_t        reserved[5];
};

struct hakios_camera_cmd {
    uint32_t        command;
    uint32_t        bytes;
    uint32_t        a, b, c, d;
};

int redmi_camera_write(uint32_t dev, void *uio, int ioflag) {
    (void)dev; (void)ioflag;
    uint64_t resid = K_UIO_RESID(uio);
    if (resid < sizeof(struct hakios_camera_cmd)) return 22;
    struct hakios_camera_cmd cmd;
    int rc = K_UIOMOVE64((uintptr_t)&cmd, sizeof(cmd), uio);
    if (rc != 0) return rc;
    uintptr_t base_va = cam_get_base_va();
    if (base_va) {
        volatile struct cam_state_hdr *st = (volatile struct cam_state_hdr *)(base_va + CAM_STATE_OFFSET);
        if (st->magic == 0x43414d53u) {
            if (cmd.command == 1u) { /* HAKIOS_CAMERA_EXPOSURE */
                st->req_exp = cmd.a;
                st->req_gain = cmd.b;
                st->req_frame_lines = cmd.c ? cmd.c : 3197u;
                st->req_pending = 1u;
            } else if (cmd.command == 4u) { /* HAKIOS_CAMERA_FOCUS */
                st->req_focus = cmd.a;
                st->req_focus_pending = 1u;
            }
        }
    }
    return 0;
}

static uint32_t neg_f32_bits(uint32_t v) {
    return ((v & 0x7fffffffu) == 0u) ? 0u : (v ^ 0x80000000u);
}

static bool parse_sns_vec3(const uint8_t *raw, uint32_t scan_len, uint32_t max_exp, bool strict_min_exp,
                           uint32_t *ox, uint32_t *oy, uint32_t *oz) {
    /* 1a. Packed repeated float: [0x1a][len][0x0a][0x0c][float_x][float_y][float_z] */
    for (uint32_t i = 34; i + 14 <= scan_len; i++) {
        if (raw[i-2] == 0x1a && raw[i] == 0x0a && raw[i+1] == 0x0c) {
            uint32_t x = (uint32_t)raw[i+2]  | ((uint32_t)raw[i+3]  << 8) | ((uint32_t)raw[i+4]  << 16) | ((uint32_t)raw[i+5]  << 24);
            uint32_t y = (uint32_t)raw[i+6]  | ((uint32_t)raw[i+7]  << 8) | ((uint32_t)raw[i+8]  << 16) | ((uint32_t)raw[i+9]  << 24);
            uint32_t z = (uint32_t)raw[i+10] | ((uint32_t)raw[i+11] << 8) | ((uint32_t)raw[i+12] << 16) | ((uint32_t)raw[i+13] << 24);
            uint32_t ex = (x >> 23) & 0xffu, ey = (y >> 23) & 0xffu, ez = (z >> 23) & 0xffu;
            bool ok_x = strict_min_exp ? (((x & 0x7fffffffu) == 0u) || (ex >= 0x70u && ex <= max_exp)) : (ex <= max_exp);
            bool ok_y = strict_min_exp ? (((y & 0x7fffffffu) == 0u) || (ey >= 0x70u && ey <= max_exp)) : (ey <= max_exp);
            bool ok_z = strict_min_exp ? (((z & 0x7fffffffu) == 0u) || (ez >= 0x70u && ez <= max_exp)) : (ez <= max_exp);
            if (ok_x && ok_y && ok_z && (x | y | z) != 0u) {
                *ox = x; *oy = y; *oz = z;
                return true;
            }
        }
    }
    /* 1b. Unpacked repeated float: [0x0d][float_x][0x0d][float_y][0x0d][float_z] (15 bytes) */
    for (uint32_t i = 32; i + 15 <= scan_len; i++) {
        if (raw[i] == 0x0d && raw[i+5] == 0x0d && raw[i+10] == 0x0d) {
            uint32_t x = (uint32_t)raw[i+1]  | ((uint32_t)raw[i+2]  << 8) | ((uint32_t)raw[i+3]  << 16) | ((uint32_t)raw[i+4]  << 24);
            uint32_t y = (uint32_t)raw[i+6]  | ((uint32_t)raw[i+7]  << 8) | ((uint32_t)raw[i+8]  << 16) | ((uint32_t)raw[i+9]  << 24);
            uint32_t z = (uint32_t)raw[i+11] | ((uint32_t)raw[i+12] << 8) | ((uint32_t)raw[i+13] << 16) | ((uint32_t)raw[i+14] << 24);
            uint32_t ex = (x >> 23) & 0xffu, ey = (y >> 23) & 0xffu, ez = (z >> 23) & 0xffu;
            bool ok_x = strict_min_exp ? (((x & 0x7fffffffu) == 0u) || (ex >= 0x70u && ex <= max_exp)) : (ex <= max_exp);
            bool ok_y = strict_min_exp ? (((y & 0x7fffffffu) == 0u) || (ey >= 0x70u && ey <= max_exp)) : (ey <= max_exp);
            bool ok_z = strict_min_exp ? (((z & 0x7fffffffu) == 0u) || (ez >= 0x70u && ez <= max_exp)) : (ez <= max_exp);
            if (ok_x && ok_y && ok_z && (x | y | z) != 0u) {
                *ox = x; *oy = y; *oz = z;
                return true;
            }
        }
    }
    return false;
}

static bool parse_sns_als(const uint8_t *raw, uint32_t scan_len, uint32_t *olux) {
    /* 1a. Packed repeated float: [0x1a][len][0x0a][byte_len (4..32)][float_lux] */
    for (uint32_t i = 34; i + 6 <= scan_len; i++) {
        if (raw[i-2] == 0x1a && raw[i] == 0x0a &&
            raw[i+1] >= 0x04 && raw[i+1] <= 0x20 && (raw[i+1] & 3u) == 0u) {
            uint32_t lux = (uint32_t)raw[i+2] | ((uint32_t)raw[i+3] << 8) |
                           ((uint32_t)raw[i+4] << 16) | ((uint32_t)raw[i+5] << 24);
            uint32_t ex = (lux >> 23) & 0xffu;
            if ((lux & 0x80000000u) == 0u && (((lux & 0x7fffffffu) == 0u) || (ex >= 0x60u && ex <= 0x90u))) {
                *olux = lux;
                return true;
            }
        }
    }
    /* 1b. Unpacked repeated float: [0x1a][len][0x0d][float_lux] */
    for (uint32_t i = 32; i + 7 <= scan_len; i++) {
        if (raw[i] == 0x1a && raw[i+2] == 0x0d) {
            uint32_t lux = (uint32_t)raw[i+3] | ((uint32_t)raw[i+4] << 8) |
                           ((uint32_t)raw[i+5] << 16) | ((uint32_t)raw[i+6] << 24);
            uint32_t ex = (lux >> 23) & 0xffu;
            if ((lux & 0x80000000u) == 0u && (((lux & 0x7fffffffu) == 0u) || (ex >= 0x60u && ex <= 0x90u))) {
                *olux = lux;
                return true;
            }
        }
    }
    return false;
}

int redmi_camera_read(uint32_t dev, void *uio, int ioflag) {
    (void)dev; (void)ioflag;
    uint64_t resid = K_UIO_RESID(uio);
    if (resid == 0) return 0;

    /* Sensor data query from Compass.app or any sensor client */
    if (resid <= 64) {
        struct hakios_sensor_data sdata;
        uint8_t *sp = (uint8_t *)&sdata;
        for (uint32_t i = 0; i < sizeof(sdata); i++) sp[i] = 0;

        volatile uint32_t *shm = (volatile uint32_t *)0xfffffff007b8b110ULL;
        uint32_t magic = shm[0];
        uint32_t count = shm[1];
        uint32_t len   = shm[2];
        uint32_t resp  = shm[30];
        uint32_t ind   = shm[31];

        sdata.timestamp_ns = K_MACH_ABSOLUTE_TIME();

        /* Independent dedicated physical sensor state storage in kernel BSS (_scratch_pad + 0x7f8) */
        volatile uint32_t *mag_store = (volatile uint32_t *)0xfffffff007f4cb00ULL;
        if (mag_store[3] != 0x53454e53u) {
            mag_store[0] = 0x41c80000u; /* +25.0 uT fallback */
            mag_store[1] = 0x41700000u; /* +15.0 uT fallback */
            mag_store[2] = 0xc2200000u; /* -40.0 uT fallback */
            mag_store[4] = 0u;          /* last_logged_ind */
            mag_store[6] = 0x00000000u; /* accel_x fallback */
            mag_store[7] = 0x00000000u; /* accel_y fallback */
            mag_store[8] = 0xbf800000u; /* -1.0f fallback */
            mag_store[12] = 0u;         /* gyro_x fallback */
            mag_store[13] = 0u;         /* gyro_y fallback */
            mag_store[14] = 0u;         /* gyro_z fallback */
            mag_store[18] = 0u;         /* als_lux_bits */
            mag_store[22] = 0u;         /* als_valid */
            mag_store[23] = 0u;         /* als_dbg_cnt */
            /* Preserve mag_store[5], [9..11], [15..17], [19..21] if _qrtr_rx_hook already wrote them */
            mag_store[3] = 0x53454e53u; /* 'SENS' initialized */
        }

        /* 1. Extract physical QMC6308 magnetometer floats */
        bool found = false;
        uint32_t evt_len = shm[46];
        if ((magic == 0x534e5331u || magic == 0x534e5332u || ind > 0 || resp > 0) && (len > 0 || evt_len > 0)) {
            uint8_t *raw = (evt_len > 0) ? (uint8_t *)0xfffffff007f4c500ULL : (uint8_t *)0xfffffff007f4c308ULL;
            uint32_t scan_len = (evt_len > 0) ? (evt_len > 256 ? 256 : evt_len) : (len > 512 ? 512 : len);

            if ((ind > 0 && ind != mag_store[4] && (ind <= 10 || (ind % 60 == 0))) || (evt_len > 0 && (count & 0x3f) == 1)) {
                mag_store[4] = ind;
                char ibuf[160], *ip = ibuf;
                ap_str(&ip, "adsp_ind: ind="); ap_u32(&ip, ind);
                ap_str(&ip, " len="); ap_u32(&ip, len);
                ap_str(&ip, " evt="); ap_u32(&ip, evt_len);
                ap_str(&ip, " acc="); ap_u32(&ip, mag_store[11]);
                ap_str(&ip, " gyr="); ap_u32(&ip, mag_store[17]);
                ap_str(&ip, " D=");
                uint32_t dump_bytes = scan_len < 20 ? scan_len : 20;
                for (uint32_t b = 0; b < dump_bytes; b++) {
                    ap_hex8(&ip, raw[b]); ap_str(&ip, " ");
                }
                ap_str(&ip, "\n");
                *ip = 0;
                log_line(ibuf);
            }

            uint32_t mx = 0, my = 0, mz = 0;
            if (parse_sns_vec3(raw, scan_len, 0x8bu, (evt_len == 0u), &mx, &my, &mz)) {
                mag_store[0] = mx;
                mag_store[1] = my;
                mag_store[2] = mz;
                mag_store[5] = 1u;
                found = true;
            }
        }

        /* 2. Extract physical ICM4x6xx accelerometer floats (m/s^2, +x/+y/+z ENU -> flip sign for iOS gravity) */
        bool acc_found = false;
        uint32_t acc_len = mag_store[10];
        if (acc_len > 32u) {
            uint32_t ascan = acc_len > 256u ? 256u : acc_len;
            const uint8_t *araw = (const uint8_t *)0xfffffff007f4c600ULL;
            uint32_t ax = 0, ay = 0, az = 0;
            if (parse_sns_vec3(araw, ascan, 0x86u, false, &ax, &ay, &az)) {
                mag_store[6] = neg_f32_bits(ax);
                mag_store[7] = neg_f32_bits(ay);
                mag_store[8] = neg_f32_bits(az);
                mag_store[9] = 1u;
                acc_found = true;
            }
        }

        /* 3. Extract physical ICM4x6xx gyroscope floats (rad/s, +x/+y/+z right-handed ENU) */
        bool gyr_found = false;
        uint32_t gyr_len = mag_store[16];
        if (gyr_len > 32u) {
            uint32_t gscan = gyr_len > 256u ? 256u : gyr_len;
            const uint8_t *graw = (const uint8_t *)0xfffffff007f4c700ULL;
            uint32_t gx = 0, gy = 0, gz = 0;
            if (parse_sns_vec3(graw, gscan, 0x86u, false, &gx, &gy, &gz)) {
                mag_store[12] = gx;
                mag_store[13] = gy;
                mag_store[14] = gz;
                mag_store[15] = 1u;
                gyr_found = true;
            }
        }

        /* 4. Extract physical TMD2755 ALS lux float */
        bool als_found = false;
        uint32_t als_len = mag_store[19];
        if (als_len > 32u) {
            uint32_t lscan = als_len > 240u ? 240u : als_len;
            const uint8_t *lraw = (const uint8_t *)0xfffffff007f4c408ULL;
            uint32_t lux = 0;
            if (parse_sns_als(lraw, lscan, &lux)) {
                mag_store[18] = lux;
                mag_store[22] = 1u;
                als_found = true;
            }
        }

        sdata.mag_x_bits = mag_store[0];
        sdata.mag_y_bits = mag_store[1];
        sdata.mag_z_bits = mag_store[2];
        sdata.accel_x_bits = mag_store[6];
        sdata.accel_y_bits = mag_store[7];
        sdata.accel_z_bits = mag_store[8];
        sdata.gyro_x_bits = mag_store[12];
        sdata.gyro_y_bits = mag_store[13];
        sdata.gyro_z_bits = mag_store[14];
        sdata.als_lux_bits = mag_store[18];
        sdata.status = ((mag_store[5] != 0u) ? 0x80000000u : 0u) |
                       ((mag_store[9] != 0u) ? 0x40000000u : 0u) |
                       ((mag_store[15] != 0u) ? 0x20000000u : 0u) |
                       ((mag_store[22] != 0u) ? 0x10000000u : 0u) |
                       (ind & 0x0fffffffu);

        if ((found || acc_found || gyr_found || als_found) && (count & 0x3f) == 1) {
            char dbuf[224];
            char *dp = dbuf;
            ap_str(&dp, "sensor_live: cnt="); ap_u32(&dp, count);
            ap_str(&dp, " mag="); ap_hex32(&dp, sdata.mag_x_bits);
            ap_str(&dp, ","); ap_hex32(&dp, sdata.mag_y_bits);
            ap_str(&dp, ","); ap_hex32(&dp, sdata.mag_z_bits);
            ap_str(&dp, " acc="); ap_hex32(&dp, sdata.accel_x_bits);
            ap_str(&dp, ","); ap_hex32(&dp, sdata.accel_y_bits);
            ap_str(&dp, ","); ap_hex32(&dp, sdata.accel_z_bits);
            ap_str(&dp, " gyr="); ap_hex32(&dp, sdata.gyro_x_bits);
            ap_str(&dp, ","); ap_hex32(&dp, sdata.gyro_y_bits);
            ap_str(&dp, ","); ap_hex32(&dp, sdata.gyro_z_bits);
            ap_str(&dp, " als="); ap_hex32(&dp, sdata.als_lux_bits);
            ap_str(&dp, "\n");
            *dp = 0;
            log_line(dbuf);
        }

        uint64_t to_copy = resid < sizeof(sdata) ? resid : sizeof(sdata);
        return K_UIOMOVE64((uintptr_t)&sdata, (int)to_copy, uio);
    }

    struct hakios_camera_frame head;
    uint8_t *hp = (uint8_t *)&head;
    for (uint32_t i = 0; i < sizeof(head); i++) hp[i] = 0;

    head.magic[0] = 'R'; head.magic[1] = 'W'; head.magic[2] = 'F'; head.magic[3] = 'R';
    head.magic[4] = 'A'; head.magic[5] = 'M'; head.magic[6] = 'E'; head.magic[7] = '1';
    head.header_bytes = sizeof(struct hakios_camera_frame);
    head.width = 1920;
    head.height = 1080;
    head.stride = 2400;
    head.format = 1; /* MIPI RAW10 */
    head.bayer = 1;  /* GRBG (S5KGM1ST Chromatix CFA=2) */
    head.black = 64;
    head.exposure_lines = 2500;
    head.line_ns = 10426;
    head.gain = 0x0100;
    head.gain_unity = 0x0020;
    head.gain_max = 0x0200;
    head.frame_lines = 3197;
    head.frame_lines_min = 3197;
    head.frame_lines_max = 65535;
    head.margin = 8;
    head.sensor = 1; /* Wide Camera (S5KGM1ST) */
    head.focus = 0xffffffffu;

    if (resid == sizeof(head)) {
        head.time = K_MACH_ABSOLUTE_TIME();
        return K_UIOMOVE64((uintptr_t)&head, sizeof(head), uio);
    }

    uintptr_t base_va = cam_get_base_va();
    uintptr_t csid0 = 0, smmu_va = 0, cb_va = 0;
    volatile struct cam_state_hdr *st = NULL;
    if (base_va) {
        st = (volatile struct cam_state_hdr *)(base_va + CAM_STATE_OFFSET);
        if (st->magic != 0x43414d53u || st->csid0_va == 0) {
            st->magic = 0x43414d53u;
            st->dma_started = 0u;
            st->csid0_va = (uint64_t)K_ML_IO_MAP(CSID0_PHYS, CSID_SIZE);
            st->tlmm_va = (uint64_t)K_ML_IO_MAP(TLMM_PHYS, TLMM_SIZE);
            st->smmu_va = 0u; st->cb_va = 0u;
            st->frame_count = 0u; st->cur_buf = 0u;
            st->exp_lines = 2500u; st->gain = 0x0100u;
            st->frame_lines = 3197u; st->req_pending = 0u;
            st->af_pos = 0xffffffffu; st->req_focus = 0u; st->req_focus_pending = 0u;
        }
        csid0 = (uintptr_t)st->csid0_va;
        if (st->dma_started == 0u && csid0 != 0) {
            st->dma_started = 2u;
            log_line("cam_read: Lazy-starting SMMU & Ping-Pong DMA...\n");
            uintptr_t s_va = 0, c_va = 0;
            if (smmu_cam_setup(&s_va, &c_va)) {
                st->smmu_va = (uint64_t)s_va;
                st->cb_va = (uint64_t)c_va;
                st->cur_buf = 0u;

                /* 0. Clean HW & Reg Reset of TFE0 */
                wr(csid0 + 0x1040, 0xffffffffu); wr(csid0 + 0x1044, 0xffffffffu);
                wr(csid0 + 0x1030, 1u);
                wr(csid0 + 0x1038, 0u); wr(csid0 + 0x103c, 0u);
                wr(csid0 + 0x1034, 1u);
                wr(csid0 + 0x1014, 1u);
                for (int i = 0; i < 200 && !(rd(csid0 + 0x104c) & 1u); i++) spin_us(100);
                wr(csid0 + 0x1040, 1u); wr(csid0 + 0x1030, 1u);

                /* 1. Configure TFE0 RDI0 & BUS Client 7 DMA */
                wr(csid0 + 0x1460, 1u);
                wr(csid0 + 0x1470, 0x00140014u);
                wr(csid0 + 0x231c, 0xfu);
                wr(csid0 + 0x230c, 0x0000ffffu);
                wr(csid0 + 0x2310, 0u);
                wr(csid0 + 0x2314, 0xffffu);
                wr(csid0 + 0x2308, 2400u * 1080u);
                wr(csid0 + 0x2318, 0xau);
                wr(csid0 + 0x2320, 0u); wr(csid0 + 0x2324, 0u); wr(csid0 + 0x2328, 0u);
                wr(csid0 + 0x2338, 0u); wr(csid0 + 0x233c, 1u);
                wr(csid0 + 0x2330, 0u); wr(csid0 + 0x2334, 1u);
                wr(csid0 + 0x2304, CAM_IOVA_BASE);
                wr(csid0 + 0x1034, 3u);
                wr(csid0 + 0x1038, 0x30u);
                wr(csid0 + 0x1a18, 0xd000ff0fu);
                wr(csid0 + 0x2300, (1u << 16) | 1u);
                wr(csid0 + 0x102c, 2u);

                /* 2. Reset CSID0 RDI0 FIFO and RESUME at frame boundary */
                wr(csid0 + 0x0340, 0x97u);
                sleep_ms(2);
                wr(csid0 + 0x0048, 0x0003ffffu);
                wr(csid0 + 0x0080, 1u);
                wr(csid0 + 0x0308, 1u);

                st->dma_started = 1u;
            } else {
                log_line("cam_read: smmu_cam_setup FAILED!\n");
            }
        }
        smmu_va = (uintptr_t)st->smmu_va;
        cb_va = (uintptr_t)st->cb_va;

        /* Wait cleanly for current DMA frame completion (EOF) to eliminate tearing and pace at sensor FPS */
        if (st->dma_started == 1u && csid0 != 0) {
            for (uint32_t w = 0; w < 50u; w++) {
                if (rd(csid0 + 0x1a28) & 0x2002u) break;
                sleep_ms(1);
            }
        }

        /* Apply pending dynamic AE exposure & gain cleanly at frame boundary */
        if (st->req_pending && st->tlmm_va) {
            uintptr_t t_va = (uintptr_t)st->tlmm_va;
            uint32_t fl  = st->req_frame_lines < 3197u ? 3197u : (st->req_frame_lines > 65535u ? 65535u : st->req_frame_lines);
            uint32_t exp = st->req_exp < 4u ? 4u : (st->req_exp > fl - 8u ? fl - 8u : st->req_exp);
            uint32_t gn  = st->req_gain < 0x0020u ? 0x0020u : (st->req_gain > 0x0200u ? 0x0200u : st->req_gain);
            bb_write16_reg16(t_va, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, 0x0340, (uint16_t)fl);
            bb_write16_reg16(t_va, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, 0x0202, (uint16_t)exp);
            bb_write16_reg16(t_va, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, 0x0226, (uint16_t)exp);
            bb_write16_reg16(t_va, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x10, 0x0204, (uint16_t)gn);
            st->frame_lines = fl;
            st->exp_lines = exp;
            st->gain = gn;
            st->req_pending = 0u;
        }
        /* Apply pending DW9800V autofocus VCM movement at frame boundary */
        if (st->req_focus_pending && st->tlmm_va && st->af_pos != 0xffffffffu) {
            uint32_t pos = st->req_focus > 1023u ? 1023u : st->req_focus;
            if (bb_write8_reg16((uintptr_t)st->tlmm_va, PIN_CCI0_SDA, PIN_CCI0_SCL, 0x0c, 0x03, (uint16_t)pos)) {
                st->af_pos = pos;
            }
            st->req_focus_pending = 0u;
        }
        head.exposure_lines = st->exp_lines;
        head.gain = st->gain;
        head.frame_lines = st->frame_lines;
        head.focus = st->af_pos;
        st->frame_count++;
        head.sequence = st->frame_count;
    }

    head.time = K_MACH_ABSOLUTE_TIME();
    int rc = K_UIOMOVE64((uintptr_t)&head, sizeof(head), uio);
    if (rc != 0) return rc;

    uint32_t frame_bytes = head.stride * head.height; /* 2,592,000 bytes */
    uintptr_t dma_va = 0;
    if (cam_get_dma_bufs(NULL, NULL, &dma_va, NULL) && dma_va != 0) {
        uint32_t done_idx = st ? (st->cur_buf & 1u) : 0u;
        uint32_t next_idx = done_idx ^ 1u;
        uintptr_t done_va = dma_va + (done_idx ? CAM_BUF1_PA_OFF : 0UL);
        uint32_t next_iova = next_idx ? CAM_IOVA_BUF1 : CAM_IOVA_BASE;

        /* Switch TFE BUS Client 7 to NEXT buffer immediately BEFORE reading done_va */
        if (csid0 != 0) {
            uint32_t birq = rd(csid0 + 0x1a28);
            if (birq) { wr(csid0 + 0x1a20, birq); wr(csid0 + 0x1a30, 1u); }
            uint32_t tirq0 = rd(csid0 + 0x104c), tirq1 = rd(csid0 + 0x1050);
            if (tirq0 || tirq1) {
                if (tirq0) wr(csid0 + 0x1040, tirq0);
                if (tirq1) wr(csid0 + 0x1044, tirq1);
                wr(csid0 + 0x1030, 1u);
            }
            if (cb_va) {
                uint32_t fsr = rd(cb_va + 0x58) & 0xc00001feu;
                if (fsr) { wr(cb_va + 0x58, fsr); wr(cb_va + 0x7f0, 1u); }
            }
            wr(csid0 + 0x2304, next_iova);
            wr(csid0 + 0x102c, 2u); /* BIT(1)=RDI0+WM7 */
            if (st) st->cur_buf = next_idx;
        }

        /* Invalidate CPU cache lines on completed buffer and transfer tear-free frame */
        for (uintptr_t line = done_va & ~63ul; line < done_va + frame_bytes; line += 64) {
            __asm__ volatile("dc civac, %0" : : "r"(line) : "memory");
        }
        __asm__ volatile("dsb sy" : : : "memory");

        if (((head.sequence & 0x1fu) == 0u || head.sequence <= 4u) && csid0 != 0) {
            char dbuf[200], *dp = dbuf;
            ap_str(&dp, "cam_read: seq="); ap_u32(&dp, (uint32_t)head.sequence);
            ap_str(&dp, " buf="); ap_u32(&dp, done_idx);
            ap_str(&dp, " exp="); ap_u32(&dp, head.exposure_lines);
            ap_str(&dp, " gn="); ap_hex32(&dp, head.gain);
            if (smmu_va && cb_va) {
                ap_str(&dp, " cbf="); ap_hex32(&dp, rd(cb_va + 0x58) & 0xc00001feu);
            }
            volatile uint8_t *db = (volatile uint8_t *)done_va;
            ap_str(&dp, " D=");
            for (int i = 0; i < 6; i++) { ap_hex8(&dp, db[i]); ap_str(&dp, " "); }
            *dp = 0; log_line(dbuf);
        }

        uint64_t want = K_UIO_RESID(uio);
        if (want > frame_bytes) want = frame_bytes;
        return K_UIOMOVE64(done_va, (int)want, uio);
    }
    return 0;
}
