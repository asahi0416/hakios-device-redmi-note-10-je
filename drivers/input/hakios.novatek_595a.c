/*
 * Redmi Note 10 JE (SM4350 / iris / XIG02) Robust Touch & Display Driver
 * STEP 20: Native Firmware HW CRC Retry Loop & 6-Byte Reset Status Diagnostics
 * - Hardware Reset (GPIO 21)
 * - Software Reset Handshake (0x3F0FE -> 0x69, 0x3F310 -> 0x00)
 * - Probe Chip ID (0x3F004 -> 0C 00 00 72 66 03)
 * - Map PAYLOAD_PHYS (0xB8000000) and locate nt36672c_ts_fw.bin (ts_fw)
 * - Download Firmware Sections to SRAM (Sec0: 75,015B, Sec1: 17,503B)
 * - Native Linux HW CRC Configuration (addr_len 3-byte specification)
 * - Official 3-Pass Retry Loop & Reset Status (0x21C60) 6-byte hex dump
 * - Autonomous screen unblank at ~18s (SpringBoard autounlock)
 * - Zero variadic functions, -mgeneral-regs-only, Zero scheduler blocking
 * Linked at 0xfffffff0074a4b80 (file offset 0x4a0b80)
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef unsigned long uintptr_t;
typedef int bool;
#define true 1
#define false 0
#define NULL ((void *)0)

/* Function pointers to kernel routines - ALL FIXED ARGUMENTS ONLY */
typedef void (*fn_loader_log_line)(const char *line);
typedef int (*fn_PE_parse_boot_argn)(const char *arg, void *val, int len);
typedef int (*fn_kernel_thread_start)(void (*func)(void *, int), void *param, void **thread);
typedef void (*fn_thread_deallocate)(void *thread);
typedef void *(*fn_current_thread)(void);
typedef void (*fn_thread_terminate)(void *thread);
typedef uintptr_t (*fn_ml_io_map)(uint64_t phys_addr, uint64_t size);
typedef void (*fn_hakios_touch_post)(uint32_t type, uint32_t finger, uint32_t x, uint32_t y);

#define K_LOADER_LOG_LINE      ((fn_loader_log_line)0xfffffff007455978ULL)
#define K_PARSE_BOOT_ARGN      ((fn_PE_parse_boot_argn)0xfffffff007a14eacULL)
#define K_THREAD_START         ((fn_kernel_thread_start)0xfffffff0073246a8ULL)
#define K_THREAD_DEALLOC       ((fn_thread_deallocate)0xfffffff007322a78ULL)
#define K_CURRENT_THREAD       ((fn_current_thread)0xfffffff007446eacULL)
#define K_THREAD_TERMINATE     ((fn_thread_terminate)0xfffffff007326c34ULL)
#define K_ML_IO_MAP            ((fn_ml_io_map)0xfffffff007447dbcULL)
typedef uintptr_t (*fn_phystokv)(uintptr_t pa);
#define K_PHYSTOKV             ((fn_phystokv)0xfffffff00743a188ULL)
#define K_TOUCH_POST           ((fn_hakios_touch_post)0xfffffff0074a3ed0ULL)
typedef void (*fn_void_void)(void);
#define K_VAR_SAVE_ON_RETURN   ((fn_void_void)0xfffffff0074a9770ULL)
#define K_ADRENO_STOP          ((fn_void_void)0xfffffff0074b78b0ULL)
#define K_LOADER_RETURN        ((fn_void_void)0xfffffff007455a9cULL)
#define K_LOADER_LIVE_STOP_VA  0xfffffff007b3d250ULL

struct hakios_battery_state {
    uint32_t size;
    int32_t percent_hundredths;
    int32_t voltage_uv;
    int32_t current_ua;
    int32_t temperature_hundredths;
    int32_t present;
    int32_t external;
    int32_t status;
    int32_t charge_uah;
    int32_t full_uah;
    int32_t design_uah;
    int32_t cycles;
    int32_t usb_type;
    int32_t usb_voltage_uv;
    int32_t usb_current_ua;
};

typedef void (*fn_hakios_battery_report)(const struct hakios_battery_state *b);
typedef void (*fn_delay_for_interval)(uint32_t interval, uint32_t scale_factor);

#define K_HAKIOS_BATTERY_REPORT ((fn_hakios_battery_report)0xfffffff0074a8ea8ULL)
#define K_DELAY_FOR_INTERVAL    ((fn_delay_for_interval)0xfffffff0072cbb18ULL)

#define HAKIOS_TOUCH_DOWN      1
#define HAKIOS_TOUCH_MOVE      2
#define HAKIOS_TOUCH_UP        3
#define HAKIOS_BUTTON_DOWN     4
#define HAKIOS_BUTTON_UP       5
#define HAKIOS_BUTTON_LOCK     1

#define TLMM_PHYS              0x00500000UL
#define TLMM_SIZE              0x00100000UL

#define PAYLOAD_PHYS           0xB8000000UL
#define PAYLOAD_MAP_SIZE       0x00400000UL /* 4 MB */

/* Pin definitions on SM4350 */
#define PIN_MISO               0   /* GPIO 0: Touch MISO (In, Pull-up) */
#define PIN_MOSI               1   /* GPIO 1: Touch MOSI (Out) */
#define PIN_CLK                2   /* GPIO 2: Touch SCLK (Out) */
#define PIN_CS                 3   /* GPIO 3: Touch CS#  (Out, Active Low) */
#define PIN_RESET              21  /* GPIO 21: Touch RST# (Out, Active Low) */
#define PIN_INT                22  /* GPIO 22: Touch IRQ# (In, Active Low) */

/* Novatek NT36672C Memory Map (iris Linux Trim 0x0C table at 0x2114400) */
#define EVENT_BUF_ADDR         0x00022D00UL /* mmap[0] at 0x2114400 (NOT 0x21C00!) */
#define SWRST_N8_ADDR          0x0003F0FEUL
#define SPI_RD_FAST_ADDR       0x0003F310UL
#define CHIP_ID_ADDR           0x0003F004UL
#define BOOT_RDY_ADDR          0x0003F10DUL

/* CRC Registers for Trim 0x0C */
#define ADDR_START_0           0x0003F128UL
#define ADDR_LEN_0             0x0003F118UL
#define ADDR_CRC_0             0x0003F100UL

#define ADDR_START_1           0x0003F12CUL
#define ADDR_LEN_1             0x0003F130UL
#define ADDR_CRC_1             0x0003F104UL

#define BLD_CRC_EN_ADDR        0x0003F30EUL

#define EVENT_MAP_HOST_CMD     0x50
#define EVENT_MAP_HANDSHAKE    0x51
#define EVENT_MAP_RESET_STATUS 0x60

struct payload_header {
    uint32_t magic; /* 0x50554E58 "XNUP" */
    uint32_t size;
};

struct payload_entry {
    char name[16];
    uint32_t size;
    uint32_t reserved;
};

/* Safe spin delay */
static inline void spin_delay_us(uint32_t us) {
    uint32_t count = us * 500;
    __asm__ volatile(
        "1: subs %w0, %w0, #1\n"
        "   b.ne 1b\n"
        : "+r"(count)
        :
        : "cc"
    );
}

static inline void sleep_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms; i++) {
        spin_delay_us(1000);
    }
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

#define GPIO_CFG(tlmm, pin) ((tlmm) + 0x1000UL * (pin))
#define GPIO_IO(tlmm, pin)  ((tlmm) + 0x1000UL * (pin) + 4)

static inline void gpio_cfg_out(uintptr_t tlmm, uint32_t pin, bool high, uint32_t pull) {
    wr(GPIO_IO(tlmm, pin), high ? 2 : 0);
    wr(GPIO_CFG(tlmm, pin), (pull & 3) | (0 << 2) | (2 << 6) | (1u << 9));
}

static inline void gpio_cfg_in(uintptr_t tlmm, uint32_t pin, uint32_t pull) {
    wr(GPIO_CFG(tlmm, pin), (pull & 3) | (0 << 2) | (0 << 6) | (0u << 9));
    wr(GPIO_IO(tlmm, pin), 0);
}

static inline void gpio_set(uintptr_t tlmm, uint32_t pin, bool high) {
    wr(GPIO_IO(tlmm, pin), high ? 2 : 0);
}

static inline bool gpio_get(uintptr_t tlmm, uint32_t pin) {
    return (rd(GPIO_IO(tlmm, pin)) & 1) != 0;
}

/* Minimal string helpers */
static void append_str(char **dst, const char *src) {
    while (*src) {
        *(*dst)++ = *src++;
    }
}

static void append_u32(char **dst, uint32_t val) {
    char tmp[12];
    int i = 0;
    if (val == 0) {
        *(*dst)++ = '0';
        return;
    }
    while (val > 0) {
        tmp[i++] = '0' + (val % 10);
        val /= 10;
    }
    while (i > 0) {
        *(*dst)++ = tmp[--i];
    }
}

static void append_hex8(char **dst, uint8_t val) {
    const char hex_chars[] = "0123456789abcdef";
    *(*dst)++ = hex_chars[(val >> 4) & 0xf];
    *(*dst)++ = hex_chars[val & 0xf];
}

static void append_hex32(char **dst, uint32_t val) {
    const char hex_chars[] = "0123456789abcdef";
    for (int i = 7; i >= 0; i--) {
        *(*dst)++ = hex_chars[(val >> (i * 4)) & 0xf];
    }
}

static void log_str(const char *msg) {
    K_LOADER_LOG_LINE(msg);
}

/* --- Bit-Bang SPI Engine (Mode 0: CPOL=0, CPHA=0) --- */
static inline void spi_delay(void) {
    for (volatile int i = 0; i < 80; i++) {
        __asm__ volatile("nop");
    }
}

static uint8_t spi_xfer_byte(uintptr_t tlmm, uint8_t tx) {
    uint8_t rx = 0;
    for (int bit = 7; bit >= 0; bit--) {
        gpio_set(tlmm, PIN_MOSI, (tx >> bit) & 1);
        spi_delay();

        gpio_set(tlmm, PIN_CLK, 1);
        spi_delay();

        if (gpio_get(tlmm, PIN_MISO)) {
            rx |= (1 << bit);
        }

        gpio_set(tlmm, PIN_CLK, 0);
        spi_delay();
    }
    return rx;
}

static void spi_xfer(uintptr_t tlmm, const uint8_t *tx, uint8_t *rx, uint32_t len) {
    gpio_set(tlmm, PIN_CS, 0);
    spi_delay();
    spi_delay();

    for (uint32_t i = 0; i < len; i++) {
        uint8_t t = tx ? tx[i] : 0;
        uint8_t r = spi_xfer_byte(tlmm, t);
        if (rx) {
            rx[i] = r;
        }
    }

    spi_delay();
    gpio_set(tlmm, PIN_CS, 1);
    spi_delay();
    spi_delay();
}

/* --- Generic Bit-Bang I2C Engine (Safe Open-Drain) --- */
static inline void i2c_delay(void) {
    for (volatile int i = 0; i < 60; i++) {
        __asm__ volatile("nop");
    }
}

static inline void i2c_hi(uintptr_t tlmm, uint32_t pin) { gpio_cfg_in(tlmm, pin, 3); }
static inline void i2c_lo(uintptr_t tlmm, uint32_t pin) { gpio_cfg_out(tlmm, pin, 0, 0); }

static void i2c_start(uintptr_t tlmm, uint32_t sda, uint32_t scl) {
    i2c_hi(tlmm, sda); i2c_delay();
    i2c_hi(tlmm, scl); i2c_delay();
    i2c_lo(tlmm, sda); i2c_delay();
    i2c_lo(tlmm, scl); i2c_delay();
}

static void i2c_stop(uintptr_t tlmm, uint32_t sda, uint32_t scl) {
    i2c_lo(tlmm, sda); i2c_delay();
    i2c_hi(tlmm, scl); i2c_delay();
    i2c_hi(tlmm, sda); i2c_delay();
}

static bool i2c_write_byte(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t data) {
    for (int i = 7; i >= 0; i--) {
        if ((data >> i) & 1) i2c_hi(tlmm, sda); else i2c_lo(tlmm, sda);
        i2c_delay();
        i2c_hi(tlmm, scl); i2c_delay();
        i2c_lo(tlmm, scl); i2c_delay();
    }
    i2c_hi(tlmm, sda); i2c_delay();
    i2c_hi(tlmm, scl); i2c_delay();
    bool ack = !gpio_get(tlmm, sda);
    i2c_lo(tlmm, scl); i2c_delay();
    return ack;
}

static uint8_t i2c_read_byte(uintptr_t tlmm, uint32_t sda, uint32_t scl, bool ack) {
    uint8_t val = 0;
    i2c_hi(tlmm, sda);
    for (int i = 7; i >= 0; i--) {
        i2c_delay();
        i2c_hi(tlmm, scl); i2c_delay();
        if (gpio_get(tlmm, sda)) val |= (1u << i);
        i2c_lo(tlmm, scl);
    }
    if (ack) i2c_lo(tlmm, sda); else i2c_hi(tlmm, sda);
    i2c_delay();
    i2c_hi(tlmm, scl); i2c_delay();
    i2c_lo(tlmm, scl); i2c_delay();
    i2c_hi(tlmm, sda);
    return val;
}

static bool i2c_read_reg(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7, uint8_t reg, uint8_t *buf, int len) {
    i2c_start(tlmm, sda, scl);
    if (!i2c_write_byte(tlmm, sda, scl, (uint8_t)((addr7 << 1) | 0))) { i2c_stop(tlmm, sda, scl); return false; }
    if (!i2c_write_byte(tlmm, sda, scl, reg)) { i2c_stop(tlmm, sda, scl); return false; }
    i2c_start(tlmm, sda, scl);
    if (!i2c_write_byte(tlmm, sda, scl, (uint8_t)((addr7 << 1) | 1))) { i2c_stop(tlmm, sda, scl); return false; }
    for (int i = 0; i < len; i++) {
        buf[i] = i2c_read_byte(tlmm, sda, scl, i < (len - 1));
    }
    i2c_stop(tlmm, sda, scl);
    return true;
}

static bool i2c_write_reg(uintptr_t tlmm, uint32_t sda, uint32_t scl, uint8_t addr7, uint8_t reg, uint8_t val) {
    i2c_start(tlmm, sda, scl);
    if (!i2c_write_byte(tlmm, sda, scl, (uint8_t)((addr7 << 1) | 0))) { i2c_stop(tlmm, sda, scl); return false; }
    if (!i2c_write_byte(tlmm, sda, scl, reg)) { i2c_stop(tlmm, sda, scl); return false; }
    if (!i2c_write_byte(tlmm, sda, scl, val)) { i2c_stop(tlmm, sda, scl); return false; }
    i2c_stop(tlmm, sda, scl);
    return true;
}

static uint32_t int32_to_f32_bits(int32_t val) {
    if (val == 0) return 0;
    uint32_t sign = (val < 0) ? 0x80000000u : 0;
    uint32_t u = (val < 0) ? (uint32_t)(-val) : (uint32_t)val;
    int msb = 0;
    uint32_t t = u;
    while (t > 1) { t >>= 1; msb++; }
    uint32_t exp = (uint32_t)(127 + msb);
    uint32_t mant = (msb >= 23) ? (u >> (msb - 23)) : (u << (23 - msb));
    return sign | (exp << 23) | (mant & 0x7fffffu);
}

/* --- Novatek NT36672C Low-Level Routines --- */

static void nvt_set_page(uintptr_t tlmm, uint32_t addr) {
    uint8_t buf[3];
    buf[0] = 0xFF;
    buf[1] = (uint8_t)((addr >> 15) & 0xFF);
    buf[2] = (uint8_t)((addr >> 7) & 0xFF);
    spi_xfer(tlmm, buf, NULL, 3);
}

static void nvt_write_addr(uintptr_t tlmm, uint32_t addr, uint8_t val) {
    nvt_set_page(tlmm, addr);

    uint8_t buf[2];
    buf[0] = (uint8_t)((addr & 0x7F) | 0x80); /* Novatek SPI WRITE: bit 7 = 1 */
    buf[1] = val;
    spi_xfer(tlmm, buf, NULL, 2);
}

static void nvt_read_addr(uintptr_t tlmm, uint32_t addr, uint8_t *out, uint32_t len) {
    nvt_set_page(tlmm, addr);

    uint8_t tx[16];
    uint8_t rx[16];
    uint32_t total = len + 2;
    if (total > 16) total = 16;

    for (uint32_t i = 0; i < total; i++) {
        tx[i] = 0;
        rx[i] = 0;
    }
    tx[0] = (uint8_t)(addr & 0x7F);

    spi_xfer(tlmm, tx, rx, total);

    for (uint32_t i = 0; i < len; i++) {
        out[i] = rx[2 + i];
    }
}

static void nvt_sw_reset(uintptr_t tlmm) {
    nvt_write_addr(tlmm, SWRST_N8_ADDR, 0x69);
    sleep_ms(25);
    nvt_write_addr(tlmm, SPI_RD_FAST_ADDR, 0x00);
    sleep_ms(25);
}

/* Locate ts_fw inside the XNUP container in RAM */
static const uint8_t *find_ts_fw(uintptr_t payload_base, uint32_t *out_size) {
    const struct payload_header *ph = (const struct payload_header *)payload_base;
    if (ph->magic != 0x50554E58) {
        log_str("ts: bad pay\n");
        return NULL;
    }
    const uint8_t *p = (const uint8_t *)(ph + 1);
    const uint8_t *pend = p + ph->size;
    while (p + sizeof(struct payload_entry) <= pend) {
        const struct payload_entry *e = (const struct payload_entry *)p;
        if (e->name[0] == 0) break;
        if (e->name[0] == 't' && e->name[1] == 's' && e->name[2] == '_' && e->name[3] == 'f' && e->name[4] == 'w') {
            if (out_size) *out_size = e->size;
            return p + sizeof(struct payload_entry);
        }
        p += sizeof(struct payload_entry) + ((e->size + 15) & ~15u);
    }
    return NULL;
}

/* Write buffer to Novatek SRAM in 1KB chunks */
static void nvt_write_sram(uintptr_t tlmm, uint32_t sram_addr, const uint8_t *src, uint32_t len) {
    #define CHUNK_SZ 1024
    uint8_t tx[CHUNK_SZ + 1];
    uint32_t offset = 0;

    while (offset < len) {
        uint32_t chunk = len - offset;
        if (chunk > CHUNK_SZ) chunk = CHUNK_SZ;
        uint32_t curr_addr = sram_addr + offset;

        nvt_set_page(tlmm, curr_addr);

        tx[0] = (uint8_t)((curr_addr & 0x7F) | 0x80); /* Novatek SPI WRITE: bit 7 = 1 */
        for (uint32_t i = 0; i < chunk; i++) {
            tx[1 + i] = src[offset + i];
        }

        spi_xfer(tlmm, tx, NULL, chunk + 1);
        offset += chunk;
    }
}

/* Configure hardware CRC registers (iris Linux 0xb9f2a0, hw_crc == 1 strictly requires 3 bytes len) */
static void nvt_set_crc(uintptr_t tlmm, uint32_t addr_start, uint32_t sram_addr,
                        uint32_t addr_len, uint32_t len,
                        uint32_t addr_crc, uint32_t crc) {
    nvt_set_page(tlmm, addr_start);

    /* 1. addr_start (4 bytes: command + 24-bit sram_addr) */
    uint8_t b_start[4];
    b_start[0] = (uint8_t)((addr_start & 0x7F) | 0x80);
    b_start[1] = (uint8_t)(sram_addr & 0xFF);
    b_start[2] = (uint8_t)((sram_addr >> 8) & 0xFF);
    b_start[3] = (uint8_t)((sram_addr >> 16) & 0xFF);
    spi_xfer(tlmm, b_start, NULL, 4);

    /* 2. addr_len (4 bytes if len > 0xFFFF for hw_crc == 2, native Linux 0xb9f31c-0xb9f34c) */
    uint8_t b_len[4];
    b_len[0] = (uint8_t)((addr_len & 0x7F) | 0x80);
    b_len[1] = (uint8_t)(len & 0xFF);
    b_len[2] = (uint8_t)((len >> 8) & 0xFF);
    b_len[3] = (uint8_t)((len >> 16) & 0xFF);
    uint32_t len_bytes = (len > 0xFFFF) ? 4 : 3;
    spi_xfer(tlmm, b_len, NULL, len_bytes);

    /* 3. addr_crc (5 bytes: command + 32-bit crc) */
    uint8_t b_crc[5];
    b_crc[0] = (uint8_t)((addr_crc & 0x7F) | 0x80);
    b_crc[1] = (uint8_t)(crc & 0xFF);
    b_crc[2] = (uint8_t)((crc >> 8) & 0xFF);
    b_crc[3] = (uint8_t)((crc >> 16) & 0xFF);
    b_crc[4] = (uint8_t)((crc >> 24) & 0xFF);
    spi_xfer(tlmm, b_crc, NULL, 5);
}

/* Dump CRC and control registers for physical proof */
static void nvt_dump_crc_regs(uintptr_t tlmm) {
    uint8_t r_ilm_start[4], r_ilm_len[4], r_ilm_crc[4];
    uint8_t r_dlm_start[4], r_dlm_len[4], r_dlm_crc[4];
    uint8_t r_bld_crc = 0, r_boot_rdy = 0, r_cmd = 0;

    nvt_read_addr(tlmm, ADDR_START_0, r_ilm_start, 4);
    nvt_read_addr(tlmm, ADDR_LEN_0,   r_ilm_len,   4);
    nvt_read_addr(tlmm, ADDR_CRC_0,   r_ilm_crc,   4);

    nvt_read_addr(tlmm, ADDR_START_1, r_dlm_start, 4);
    nvt_read_addr(tlmm, ADDR_LEN_1,   r_dlm_len,   4);
    nvt_read_addr(tlmm, ADDR_CRC_1,   r_dlm_crc,   4);

    nvt_read_addr(tlmm, BLD_CRC_EN_ADDR, &r_bld_crc, 1);
    nvt_read_addr(tlmm, BOOT_RDY_ADDR,   &r_boot_rdy, 1);
    nvt_read_addr(tlmm, EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD, &r_cmd, 1);

    char buf[128];
    char *p = buf;
    append_str(&p, "redmi_ts: [REG] ILM: st=");
    for (int i = 0; i < 4; i++) { append_hex8(&p, r_ilm_start[i]); *p++ = ' '; }
    append_str(&p, "ln=");
    for (int i = 0; i < 4; i++) { append_hex8(&p, r_ilm_len[i]); *p++ = ' '; }
    append_str(&p, "crc=");
    for (int i = 0; i < 4; i++) { append_hex8(&p, r_ilm_crc[i]); *p++ = ' '; }
    append_str(&p, "\n");
    *p = '\0';
    log_str(buf);

    p = buf;
    append_str(&p, "redmi_ts: [REG] DLM: st=");
    for (int i = 0; i < 4; i++) { append_hex8(&p, r_dlm_start[i]); *p++ = ' '; }
    append_str(&p, "ln=");
    for (int i = 0; i < 2; i++) { append_hex8(&p, r_dlm_len[i]); *p++ = ' '; }
    append_str(&p, "crc=");
    for (int i = 0; i < 4; i++) { append_hex8(&p, r_dlm_crc[i]); *p++ = ' '; }
    append_str(&p, "\n");
    *p = '\0';
    log_str(buf);

    p = buf;
    append_str(&p, "redmi_ts: [REG] bld_crc=0x");
    append_hex8(&p, r_bld_crc);
    append_str(&p, " boot_rdy=0x");
    append_hex8(&p, r_boot_rdy);
    append_str(&p, " host_cmd=0x");
    append_hex8(&p, r_cmd);
    append_str(&p, "\n");
    *p = '\0';
    log_str(buf);
}

/* Enable BLD CRC verification */
static void nvt_bld_crc_enable(uintptr_t tlmm) {
    uint8_t val = 0;
    nvt_read_addr(tlmm, BLD_CRC_EN_ADDR, &val, 1);
    val |= 0x80;
    nvt_write_addr(tlmm, BLD_CRC_EN_ADDR, val);
}

/* Enable FW CRC verification */
static void nvt_fw_crc_enable(uintptr_t tlmm) {
    nvt_write_addr(tlmm, EVENT_BUF_ADDR | EVENT_MAP_RESET_STATUS, 0x00);
    nvt_write_addr(tlmm, EVENT_BUF_ADDR | EVENT_MAP_HOST_CMD, 0xAE);
}

/* Trigger MCU firmware boot */
static void nvt_boot_ready(uintptr_t tlmm) {
    nvt_write_addr(tlmm, BOOT_RDY_ADDR, 0x01);
}

/* Worker thread prototypes */
static void redmi_ts_thread(void *param, int wait_result);
static void redmi_battery_thread(void *param, int wait_result);

/* Exported entry point called by kernel boot */
__attribute__((section(".text.entry")))
void hakios_goodix_init(void) {
    uint32_t enable = 0;
    int has_arg = K_PARSE_BOOT_ARGN("redmi_ts", &enable, sizeof(enable));

    log_str("ts: init\n");

    /* Pre-assign 100% physically contiguous buffer (96KB) for Audio DSP Untranslated DMA */
    uint64_t audio_buf_pa = 0x160800000ULL;
    uintptr_t audio_buf_va = K_PHYSTOKV((uintptr_t)audio_buf_pa);
    if (audio_buf_va) {
        *(volatile uint64_t *)0xfffffff007f20280ULL = (uint64_t)audio_buf_va;
        log_str("sound: contig audio buffer ready at 0x160800000\n");
    }

    /* Map TLMM 1MB globally once for both Touch and Camera/Sensors */
    uintptr_t tlmm = K_ML_IO_MAP(TLMM_PHYS, TLMM_SIZE);
    if (tlmm) {
        *(volatile uintptr_t *)0xfffffff007ef4658ULL = tlmm;
    }

    if (!has_arg || enable == 0) {
        log_str("ts: dormant\n");
        return;
    }

    log_str("ts: launch\n");
    void *thread = NULL;
    if (K_THREAD_START(redmi_ts_thread, NULL, &thread) == 0) {
        K_THREAD_DEALLOC(thread);
    }
    void *batt_thread = NULL;
    if (K_THREAD_START(redmi_battery_thread, NULL, &batt_thread) == 0) {
        K_THREAD_DEALLOC(batt_thread);
    }
    log_str("ts: ret\n");
}

struct touch_finger {
    bool down;
    uint32_t x;
    uint32_t y;
};

/* Worker thread */
static void redmi_ts_thread(void *param, int wait_result) {
    uint32_t touch_flip = 0; /* Default: 0 = Normal (iris NT36672C hardware panel Y-axis is NOT inverted) */
    K_PARSE_BOOT_ARGN("touch_flip", &touch_flip, sizeof(touch_flip));

    uint32_t touch_max_y = 2400; /* Hardware native resolution (NT36672C / iris LCD: 1080x2400) */
    K_PARSE_BOOT_ARGN("touch_max_y", &touch_max_y, sizeof(touch_max_y));
    if (touch_max_y < 500) touch_max_y = 2400;

    uint32_t touch_max_x = 1080; /* Hardware native resolution (NT36672C / iris LCD: 1080x2400) */
    K_PARSE_BOOT_ARGN("touch_max_x", &touch_max_x, sizeof(touch_max_x));
    if (touch_max_x < 300) touch_max_x = 1080;

    uint32_t single_touch = 1; /* Default: 1 = Single touch priority (eliminates palm/bezel ghosts) */
    K_PARSE_BOOT_ARGN("touch_single", &single_touch, sizeof(single_touch));

    uint32_t touch_offset_y = 0; /* Default: 0 = Linear 1:1 mapping for native 595A (18x36) firmware */
    K_PARSE_BOOT_ARGN("touch_offset_y", &touch_offset_y, sizeof(touch_offset_y));

    log_str("ts: tlmm\n");

    uintptr_t tlmm = *(volatile uintptr_t *)0xfffffff007ef4658ULL;
    if (!tlmm) {
        tlmm = K_ML_IO_MAP(TLMM_PHYS, TLMM_SIZE);
        *(volatile uintptr_t *)0xfffffff007ef4658ULL = tlmm;
    }
    if (!tlmm) {
        log_str("ts: tlmm err\n");
        K_THREAD_TERMINATE(K_CURRENT_THREAD());
        return;
    }

    /* 1. Configure all pins as GPIO (Function 0) with correct pulls */
    gpio_cfg_out(tlmm, PIN_CS,    true,  3); /* CS: High, Pull-up */
    gpio_cfg_out(tlmm, PIN_CLK,   false, 0); /* CLK: Low, No pull */
    gpio_cfg_out(tlmm, PIN_MOSI,  false, 0); /* MOSI: Low, No pull */
    gpio_cfg_in(tlmm,  PIN_MISO,  3);        /* MISO: In, Pull-up */
    gpio_cfg_in(tlmm,  PIN_INT,   3);        /* INT: In, Pull-up */
    gpio_cfg_out(tlmm, PIN_RESET, true,  0); /* RESET: High, No pull */

    /* Flash LED / Torch Hardware Enable */
    gpio_cfg_out(tlmm, 52, true,  3); /* GPIO 52: cam_flash_hwen HIGH, pull-up */
    gpio_cfg_out(tlmm, 27, false, 0); /* GPIO 27: cam_flash_torch LOW */


    /* 2. Hardware Reset Sequence for NT36672C */
    gpio_set(tlmm, PIN_RESET, false);
    sleep_ms(25);
    gpio_set(tlmm, PIN_RESET, true);
    sleep_ms(30);

    /* 3. Send Software Reset Handshake */
    nvt_sw_reset(tlmm);

    /* 4. Probe chip ID from 0x3f004 */
    uint8_t chip_id[6];
    for (int i = 0; i < 6; i++) chip_id[i] = 0;
    nvt_read_addr(tlmm, CHIP_ID_ADDR, chip_id, 6);

    char msg[640];
    char *p = msg;
    append_str(&p, "ts: ID: ");
    for (int j = 0; j < 6; j++) {
        append_hex8(&p, chip_id[j]);
        *p++ = ' ';
    }
    append_str(&p, " PIN_INT=");
    append_u32(&p, gpio_get(tlmm, PIN_INT));
    append_str(&p, "\n");
    *p = '\0';
    log_str(msg);

    p = msg;
    append_str(&p, "redmi_ts: calibration max_x=");
    append_u32(&p, touch_max_x);
    append_str(&p, " max_y=");
    append_u32(&p, touch_max_y);
    append_str(&p, " offset_y=");
    append_u32(&p, touch_offset_y);
    append_str(&p, " flip=");
    append_u32(&p, touch_flip);
    append_str(&p, " single=");
    append_u32(&p, single_touch);
    append_str(&p, "\n");
    *p = '\0';
    log_str(msg);

    /* 5. Map PAYLOAD_PHYS (0xB8000000) to find nt36672c_ts_fw.bin */
    log_str("ts: map b8\n");
    uintptr_t payload_va = K_ML_IO_MAP(PAYLOAD_PHYS, PAYLOAD_MAP_SIZE);
    if (!payload_va) {
        log_str("ts: b8 err\n");
        K_THREAD_TERMINATE(K_CURRENT_THREAD());
        return;
    }

    uint32_t fw_size = 0;
    const uint8_t *fw = find_ts_fw(payload_va, &fw_size);
    if (!fw || fw_size < 0x19000) {
        log_str("ts: fw err\n");
        K_THREAD_TERMINATE(K_CURRENT_THREAD());
        return;
    }

    p = msg;
    append_str(&p, "ts: fw sz=");
    append_u32(&p, fw_size);
    append_str(&p, " bytes!\n");
    *p = '\0';
    log_str(msg);

    /* 6. Parse All Section Headers (ILM, DLM, Header, Overlays) */
    struct fw_sec {
        uint32_t sram;
        uint32_t bin;
        uint32_t len;
    } secs[8];
    int num_secs = 0;

    /* Section 0: ILM */
    secs[0].bin  = *(const uint32_t *)(fw + 0);
    secs[0].sram = *(const uint32_t *)(fw + 4);
    secs[0].len  = *(const uint32_t *)(fw + 8) + 1; /* size + 1 */
    uint32_t s0_crc = *(const uint32_t *)(fw + 0x18);
    uint32_t s0_len = *(const uint32_t *)(fw + 8);

    /* Section 1: DLM */
    secs[1].bin  = *(const uint32_t *)(fw + 12);
    secs[1].sram = *(const uint32_t *)(fw + 16);
    secs[1].len  = *(const uint32_t *)(fw + 20) + 1; /* size + 1 */
    uint32_t s1_crc = *(const uint32_t *)(fw + 0x1C);
    uint32_t s1_len = *(const uint32_t *)(fw + 20);

    num_secs = 2;

    /* Parse Info Sections (starting at 0x30) */
    uint32_t end_info = secs[0].bin;
    uint32_t pos = 0x30;
    while (pos < end_info && num_secs < 8) {
        uint32_t s_addr = *(const uint32_t *)(fw + pos);
        uint32_t sz     = *(const uint32_t *)(fw + pos + 4);
        uint32_t b_addr = *(const uint32_t *)(fw + pos + 8);
        if (sz != 0) {
            secs[num_secs].sram = s_addr;
            secs[num_secs].bin  = b_addr;
            secs[num_secs].len  = sz + 1;
            num_secs++;
        }
        pos += 0x10;
    }

    /* Parse DLM Overlay Sections */
    if (fw[0x28] & 0x10) {
        uint32_t ovly_cnt = fw[0x28] & 0x0F;
        uint32_t dlm_bin = secs[1].bin;
        for (uint32_t k = 0; k < ovly_cnt && num_secs < 8; k++) {
            uint32_t opos = dlm_bin + 0x10 * k;
            uint32_t s_addr = *(const uint32_t *)(fw + opos);
            uint32_t sz     = *(const uint32_t *)(fw + opos + 4);
            uint32_t b_addr = *(const uint32_t *)(fw + opos + 8);
            if (sz != 0) {
                secs[num_secs].sram = s_addr;
                secs[num_secs].bin  = b_addr;
                secs[num_secs].len  = sz + 1;
                num_secs++;
            }
        }
    }

    p = msg;
    append_str(&p, "redmi_ts: [STEP 22] parsed ");
    append_u32(&p, num_secs);
    append_str(&p, " sections: Sec0=");
    append_u32(&p, secs[0].len);
    append_str(&p, "B Sec1=");
    append_u32(&p, secs[1].len);
    append_str(&p, "B\n");
    *p = '\0';
    log_str(msg);

    /* 7-12. Firmware Download & Execution Loop (Official 3-pass retry) */
    uint8_t rst_state = 0;
    int polls = 0;
    int pass = 0;
    bool boot_ok = false;

    uint8_t poll_tx[8];
    uint8_t poll_rx[8];
    for (int k = 0; k < 8; k++) { poll_tx[k] = 0; poll_rx[k] = 0; }
    poll_tx[0] = EVENT_MAP_RESET_STATUS & 0x7F; /* offset 0x60 within 0x21C00 */

    for (pass = 0; pass < 3; pass++) {
        if (pass > 0) {
            p = msg;
            append_str(&p, "redmi_ts: [STEP 22] RETRY pass ");
            append_u32(&p, pass);
            append_str(&p, "...\n");
            *p = '\0';
            log_str(msg);

            /* Re-issue bootloader reset */
            nvt_sw_reset(tlmm);
        }

        /* Download All Sections to SRAM */
        log_str("ts: dl sram\n");
        for (int k = 0; k < num_secs; k++) {
            nvt_write_sram(tlmm, secs[k].sram, fw + secs[k].bin, secs[k].len);
        }

        /* Configure Hardware CRC registers for ILM and DLM */
        log_str("redmi_ts: set crc\n");
        nvt_set_crc(tlmm, ADDR_START_0, secs[0].sram, ADDR_LEN_0, s0_len, ADDR_CRC_0, s0_crc);
        nvt_set_crc(tlmm, ADDR_START_1, secs[1].sram, ADDR_LEN_1, s1_len, ADDR_CRC_1, s1_crc);

        /* Enable BLD CRC & FW CRC */
        nvt_bld_crc_enable(tlmm);
        nvt_fw_crc_enable(tlmm);
        sleep_ms(10);

        /* Trigger Boot Ready (0x3F10D -> 0x01) */
        log_str("ts: boot_rdy\n");
        nvt_boot_ready(tlmm);
        sleep_ms(100);

        /* Read hardware CRC status */
        uint8_t crc_status[1];
        nvt_read_addr(tlmm, 0x0003F133UL, crc_status, 1);
        if (crc_status[0] & 1) {
            log_str("ts: crc_hw ok\n");
        }

        /* Reset State Polling (wait for >= 0xA0) */
        nvt_set_page(tlmm, EVENT_BUF_ADDR);
        sleep_ms(10);

        for (polls = 0; polls < 100; polls++) {
            spi_xfer(tlmm, poll_tx, poll_rx, 6);
            rst_state = poll_rx[2];
            if ((poll_rx[1] >= 0xA0 && poll_rx[1] <= 0xAF) ||
                (poll_rx[2] >= 0xA0 && poll_rx[2] <= 0xAF) ||
                (poll_rx[3] >= 0xA0 && poll_rx[3] <= 0xAF)) {
                boot_ok = true;
                break;
            }
            sleep_ms(10);
        }

        if (boot_ok) {
            log_str("ts: mcu run\n");
            break;
        }
    }

    if (!boot_ok) {
        log_str("ts: timeout\n");
    }

    /* Official nvt_get_fw_info handshake sequence (nt36xxx.c 0xb9a98c / 0xb9eed0) */
    if (boot_ok) {
        log_str("ts: fw_info\n");
        nvt_set_page(tlmm, EVENT_BUF_ADDR | 0x78);
        uint8_t fw_tx[19];
        uint8_t fw_rx[19];
        for (int k = 0; k < 19; k++) { fw_tx[k] = 0; fw_rx[k] = 0; }
        fw_tx[0] = 0x78;
        spi_xfer(tlmm, fw_tx, fw_rx, 19);

        uint8_t fw_ver = fw_rx[2];
        uint8_t n_fw_ver = fw_rx[3];
        uint32_t x_num = fw_rx[4];
        uint32_t y_num = fw_rx[5];
        uint32_t abs_x = ((uint32_t)fw_rx[6] << 8) | fw_rx[7];
        uint32_t abs_y = ((uint32_t)fw_rx[8] << 8) | fw_rx[9];

        p = msg;
        append_str(&p, "redmi_ts: [FW_INFO] ver=0x");
        append_hex8(&p, fw_ver);
        append_str(&p, " ~ver=0x");
        append_hex8(&p, n_fw_ver);
        append_str(&p, " grid=(");
        append_u32(&p, x_num);
        append_str(&p, ", ");
        append_u32(&p, y_num);
        append_str(&p, ") max=(");
        append_u32(&p, abs_x);
        append_str(&p, ", ");
        append_u32(&p, abs_y);
        append_str(&p, ")\n");
        *p = '\0';
        log_str(msg);

        /* Read PID from offset 0x9A */
        uint8_t pid_tx[5];
        uint8_t pid_rx[5];
        for (int k = 0; k < 5; k++) { pid_tx[k] = 0; pid_rx[k] = 0; }
        pid_tx[0] = 0x9A;
        spi_xfer(tlmm, pid_tx, pid_rx, 5);
        uint16_t nvt_pid = ((uint16_t)pid_rx[2] << 8) | pid_rx[3];

        p = msg;
        append_str(&p, "redmi_ts: [FW_INFO] PID=0x");
        append_hex8(&p, (nvt_pid >> 8) & 0xff);
        append_hex8(&p, nvt_pid & 0xff);
        append_str(&p, "\n");
        *p = '\0';
        log_str(msg);
    }

    /* Set default page back to EVENT_BUF_ADDR (0x00022D00) for event reading */
    nvt_set_page(tlmm, EVENT_BUF_ADDR);
    sleep_ms(10);

    struct touch_finger fingers[10];
    for (int i = 0; i < 10; i++) {
        fingers[i].down = false;
        fingers[i].x = 0;
        fingers[i].y = 0;
    }

    uint8_t tx_buf[78];
    uint8_t rx_raw[78];
    for (int i = 0; i < 78; i++) {
        tx_buf[i] = 0;
        rx_raw[i] = 0;
    }

    uint32_t trigger_count = 0;
    uint32_t valid_count = 0;
    uint32_t loop_count = 0;
    bool qmc_ok = false;
    uint32_t qmc_sda = 0, qmc_scl = 0;
    uint32_t csum_err_count = 0;
    uint32_t last_int_pin = gpio_get(tlmm, PIN_INT);
    uint32_t last_resp_seen = 0;
    uint32_t last_ind_seen = 0;
    uint32_t hb_ticks = 0;
    uint32_t req_ticks = 0;
    uint32_t crash_print_cnt = 0;
    uint32_t suid_log_cnt = 0;
    uint32_t als_state = 0; /* 0=need suid, 1=have suid, 2=active */
    uint32_t als_ticks = 0;
    uint32_t als_suid_logs = 0;
    uint32_t als_sub_tries = 0;
    uint8_t als_suid[16];
    for (int i = 0; i < 16; i++) als_suid[i] = 0;

    log_str("ts: loop\n");
    volatile uint32_t *shm_init = (volatile uint32_t *)0xfffffff007b8b110ULL;
    for (int i = 0; i < 64; i++) shm_init[i] = 0;

    for (;;) {
        /* Dynamic polling interval:
         * 2ms when idle to catch narrow ~50-100us hardware INT pulses without dropping taps.
         * 4ms (~250Hz) during active touch for responsive swipe/gesture tracking.
         */
        bool has_active_touch = false;
        for (int k = 0; k < 10; k++) {
            if (fingers[k].down) { has_active_touch = true; break; }
        }

        bool int_seen = gpio_get(tlmm, PIN_INT);
        uint32_t step = 1;
        if (has_active_touch) {
            sleep_ms(4);
            step = 2;
        } else {
            if (!int_seen) {
                for (int s = 0; s < 50; s++) {
                    spin_delay_us(40);
                    if (gpio_get(tlmm, PIN_INT)) {
                        int_seen = true;
                        break;
                    }
                }
            }
            step = 1;
        }
        loop_count += step;
        hb_ticks += step;
        req_ticks += step;

        uint32_t cur_int_pin = gpio_get(tlmm, PIN_INT);
        bool int_rising_edge = (cur_int_pin == 1 && last_int_pin == 0);
        last_int_pin = cur_int_pin;

        /* Poll loader_live.stop directly from dedicated touch thread (~0.5s) in case thread_call is busy */
        if (loop_count % 250 == 0) {
            uintptr_t stop_va = (uintptr_t)K_LOADER_LIVE_STOP_VA;
            __asm__ volatile("dc civac, %0\ndsb sy" : : "r"(stop_va) : "memory");
            if (*(volatile uint64_t *)stop_va != 0) {
                log_str("ts: exit thread for clean Core 1 return\n");
                break;
            }
        }

        /* Periodic heartbeat (every ~5s) or milestone log on ADSP response/indication */
        volatile uint32_t *shm = (volatile uint32_t *)0xfffffff007b8b110ULL;
        bool resp_chg = (shm[30] != last_resp_seen);
        bool ind_chg  = (shm[31] != last_ind_seen);
        if (resp_chg) last_resp_seen = shm[30];
        if (ind_chg)  last_ind_seen  = shm[31];

        bool is_hb = (hb_ticks >= 2500);
        if (is_hb) hb_ticks = 0;

        if (is_hb && crash_print_cnt < 12) {
            typedef uint32_t (*fn_smem_item_t)(uint32_t, uint32_t *);
            uint64_t smem_va = *(volatile uint64_t *)0xfffffff007f18538ULL;
            if (smem_va != 0) {
                uint32_t c_sz = 0;
                uint32_t c_off = ((fn_smem_item_t)0xfffffff0074f0560ULL)(423, &c_sz);
                if (c_off != 0 && c_sz > 0 && (uint64_t)c_off + 256ULL <= 0x200000ULL) {
                    const volatile uint8_t *cp = (const volatile uint8_t *)(smem_va + c_off);
                    uint32_t n = (c_sz < 220u) ? c_sz : 220u;
                    uint32_t k = 0;
                    for (; k < n && cp[k] != 0; k++) {}
                    if (k > 0 && !(k >= 3 && cp[0] == 'S' && cp[1] == 'F' && cp[2] == 'R')) {
                        crash_print_cnt++;
                        p = msg;
                        append_str(&p, "redmi_ts: [ADSP_423 t=");
                        append_u32(&p, loop_count);
                        append_str(&p, "] ");
                        for (uint32_t j = 0; j < k; j++) {
                            uint8_t ch = cp[j];
                            *p++ = (ch >= 0x20 && ch < 0x7f) ? (char)ch : '.';
                        }
                        append_str(&p, "\n");
                        *p = '\0';
                        log_str(msg);
                    }
                }
            }
        }

        if (suid_log_cnt < 8 && (is_hb || resp_chg || (ind_chg && shm[31] <= 5))) {
            suid_log_cnt++;
            p = msg;
            append_str(&p, "redmi_ts: [SUID_V2] tx=");
            append_u32(&p, shm[3]);
            append_str(&p, " ok=");
            append_u32(&p, shm[34]);
            append_str(&p, " ret=");
            append_u32(&p, shm[4]);
            append_str(&p, " rx=");
            append_u32(&p, shm[5]);
            append_str(&p, "/");
            append_u32(&p, shm[1]);
            append_str(&p, " ind=");
            append_u32(&p, shm[31]);
            append_str(&p, " err=");
            append_u32(&p, shm[33]);
            append_str(&p, " resp=");
            append_u32(&p, shm[30]);
            append_str(&p, " s=");
            append_u32(&p, shm[7]);
            append_str(&p, " l=");
            append_u32(&p, shm[2]);
            append_str(&p, " tx_d=");
            append_hex32(&p, shm[32]);
            append_str(&p, " suid=");
            append_hex32(&p, shm[41]);
            append_hex32(&p, shm[40]);
            *p++ = ':';
            append_hex32(&p, shm[43]);
            append_hex32(&p, shm[42]);
            *p++ = ':';
            append_u32(&p, shm[44]);
            append_str(&p, " resp_d=");
            append_hex32(&p, shm[35]);
            *p++ = ' ';
            append_hex32(&p, shm[36]);
            *p++ = ' ';
            append_hex32(&p, shm[37]);
            append_str(&p, " ind_d=");
            for (int k = 0; k < 8; k++) {
                append_hex32(&p, shm[48 + k]);
                *p++ = ' ';
            }
            append_str(&p, " d=");
            volatile uint32_t *sp = (volatile uint32_t *)0xfffffff007f4c308ULL;
            for (int k = 0; k < 8; k++) {
                append_hex32(&p, sp[k]);
                *p++ = ' ';
            }
            append_str(&p, "\n\n");
            *p = '\0';
            log_str(msg);

            /* FastRPC state log */
            volatile uint64_t *frpc = (volatile uint64_t *)0xfffffff007f4c800ULL;
            volatile uint32_t *ch2_remote = (volatile uint32_t *)0xfffffff007b59074ULL;
            p = msg;
            append_str(&p, "redmi_ts: [FRPC] ch2=");
            append_u32(&p, *ch2_remote);
            append_str(&p, " p=");
            append_u32(&p, (uint32_t)frpc[1]);
            append_str(&p, " rx=");
            append_u32(&p, (uint32_t)frpc[11]);
            append_str(&p, " ctx=");
            append_hex32(&p, (uint32_t)frpc[2]);
            append_str(&p, " wt=");
            append_u32(&p, (uint32_t)frpc[3]);
            append_str(&p, "\n\n");
            *p = '\0';
            log_str(msg);

            /* If payload is large (>96B), dump remaining bytes up to 512B from _scratch_pad */
            if (shm[2] > 96) {
                volatile uint32_t *pad = (volatile uint32_t *)0xfffffff007f4c308ULL;
                uint32_t max_w = shm[2] > 512 ? 128 : ((shm[2] + 3) / 4);
                for (uint32_t base_w = 24; base_w < max_w; base_w += 16) {
                    p = msg;
                    append_str(&p, "redmi_ts: [B");
                    append_u32(&p, base_w / 16 + 1);
                    append_str(&p, "] d2=");
                    for (uint32_t k = base_w; k < base_w + 16 && k < max_w; k++) {
                        append_hex32(&p, pad[k]);
                        *p++ = ' ';
                    }
                    append_str(&p, "\n\n");
                    *p = '\0';
                    log_str(msg);
                }
            }
        }

        /* QMC6308 SUID request via ADSP QRTR: send continuously every ~0.5s (250 ticks) */
        volatile uint32_t *shm_rx = (volatile uint32_t *)0xfffffff007b8b110ULL;
        if (loop_count >= 500 && req_ticks >= 250) {
            req_ticks = 0;
            typedef void (*fn_send_sensor_req)(void);
            fn_send_sensor_req send_req = (fn_send_sensor_req)0xfffffff007441c80ULL;
            send_req();
        }

        /* TMD2755 Ambient Light Sensor (ambient_light) discovery & ON_CHANGE/5Hz subscription */
        uint32_t als_sp_len = (shm_rx[44] >= 64) ? shm_rx[44] : shm_rx[2];
        if (als_state == 0 && als_sp_len >= 64) {
            const volatile uint8_t *sp_b = (const volatile uint8_t *)0xfffffff007f4c308ULL;
            uint32_t n = als_sp_len > 256 ? 256 : als_sp_len;
            static const char k_als_dt[15] = { 0x0a, 0x0d, 'a','m','b','i','e','n','t','_','l','i','g','h','t' };
            for (uint32_t i = 0; i + 35 <= n; i++) {
                bool m = true;
                for (uint32_t k = 0; k < 15; k++) {
                    if (sp_b[i + k] != (uint8_t)k_als_dt[k]) { m = false; break; }
                }
                if (!m) continue;
                for (uint32_t j = i + 15; j + 20 <= n; j++) {
                    if (sp_b[j] == 0x12 && sp_b[j+1] == 0x12 && sp_b[j+2] == 0x09 && sp_b[j+11] == 0x11) {
                        for (uint32_t k = 0; k < 8; k++) {
                            als_suid[k] = sp_b[j + 3 + k];
                            als_suid[8 + k] = sp_b[j + 12 + k];
                        }
                        als_state = 1;
                        als_ticks = 249;
                        p = msg;
                        append_str(&p, "redmi_ts: [ALS] suid=");
                        for (uint32_t k = 0; k < 16; k++) append_hex8(&p, als_suid[k]);
                        append_str(&p, "\n");
                        *p = '\0';
                        log_str(msg);
                        break;
                    }
                }
                if (als_state == 1) break;
            }
        }
        if (loop_count >= 500 && als_state < 2) {
            if (*(volatile uint32_t *)0xfffffff007f4cb54ULL != 0) {
                als_state = 2;
                const volatile uint8_t *al = (const volatile uint8_t *)0xfffffff007f4c408ULL;
                uint32_t alen = *(volatile uint32_t *)0xfffffff007f4cb4cULL;
                p = msg;
                append_str(&p, "redmi_ts: [ALS] stream active! len="); append_u32(&p, alen);
                append_str(&p, " D=");
                uint32_t dl = alen < 48u ? alen : 48u;
                for (uint32_t b = 24; b < dl; b++) { append_hex8(&p, al[b]); *p++ = ' '; }
                append_str(&p, "\n"); *p = '\0'; log_str(msg);
            } else if ((als_ticks++ % 500) == 250) {
                typedef int (*fn_glink_send)(void *ch, const void *buf, uint32_t len);
                fn_glink_send glink_send = (fn_glink_send)0xfffffff0074eca8cULL;
                void *qrtr_ch = (void *)0xfffffff007b586c0ULL;
                int gret = 0;
                if (als_state == 0) {
                    static const uint8_t pkt_als_suid[98] = {
                        0x01,0x00,0x00,0x00, 0x01,0x00,0x00,0x00, 0x01,0x00,0x00,0x00, 0x00,0x10,0x00,0x00,
                        0x00,0x00,0x00,0x00, 0x42,0x00,0x00,0x00, 0x05,0x00,0x00,0x00, 0x0e,0x00,0x00,0x00,
                        0x00,0x09,0x00,0x20,0x00,0x3b,0x00, 0x01,0x38,0x00,0x36,0x00,
                        0x0a,0x12,0x09, 0xab,0xab,0xab,0xab,0xab,0xab,0xab,0xab,
                        0x11, 0xab,0xab,0xab,0xab,0xab,0xab,0xab,0xab,
                        0x15,0x00,0x02,0x00,0x00, 0x1a,0x04,0x08,0x01,0x10,0x00,
                        0x22,0x15,0x12,0x13, 0x0a,0x0d, 'a','m','b','i','e','n','t','_','l','i','g','h','t', 0x10,0x00,0x18,0x00
                    };
                    gret = glink_send(qrtr_ch, pkt_als_suid, 98);
                    if (als_suid_logs < 3) {
                        als_suid_logs++;
                        p = msg;
                        append_str(&p, "redmi_ts: [ALS_TX] st=0 ret="); append_u32(&p, (uint32_t)gret);
                        append_str(&p, "\n"); *p = '\0'; log_str(msg);
                    }
                } else {
                    if ((als_sub_tries & 1u) == 0u) {
                        static const uint8_t tmpl514[81] = {
                            0x01,0x00,0x00,0x00, 0x01,0x00,0x00,0x00, 0x01,0x00,0x00,0x00, 0x00,0x10,0x00,0x00,
                            0x00,0x00,0x00,0x00, 0x31,0x00,0x00,0x00, 0x05,0x00,0x00,0x00, 0x0e,0x00,0x00,0x00,
                            0x00,0x0b,0x00,0x20,0x00,0x2a,0x00, 0x01,0x27,0x00,0x25,0x00,
                            0x0a,0x12,0x09, 0,0,0,0,0,0,0,0, 0x11, 0,0,0,0,0,0,0,0,
                            0x15,0x02,0x02,0x00,0x00, 0x1a,0x04,0x08,0x01,0x10,0x00, 0x22,0x04,0x0a,0x02,0x08,0x00
                        };
                        uint8_t pkt[81];
                        for (uint32_t k = 0; k < 81; k++) ((volatile uint8_t *)pkt)[k] = tmpl514[k];
                        for (uint32_t k = 0; k < 8; k++) { pkt[47+k] = als_suid[k]; pkt[56+k] = als_suid[8+k]; }
                        gret = glink_send(qrtr_ch, pkt, 81);
                    } else {
                        static const uint8_t tmpl513[88] = {
                            0x01,0x00,0x00,0x00, 0x01,0x00,0x00,0x00, 0x01,0x00,0x00,0x00, 0x00,0x10,0x00,0x00,
                            0x00,0x00,0x00,0x00, 0x38,0x00,0x00,0x00, 0x05,0x00,0x00,0x00, 0x0e,0x00,0x00,0x00,
                            0x00,0x0c,0x00,0x20,0x00,0x31,0x00, 0x01,0x2e,0x00,0x2c,0x00,
                            0x0a,0x12,0x09, 0,0,0,0,0,0,0,0, 0x11, 0,0,0,0,0,0,0,0,
                            0x15,0x01,0x02,0x00,0x00, 0x1a,0x04,0x08,0x01,0x10,0x00,
                            0x22,0x0b,0x0a,0x02,0x08,0x00, 0x12,0x05,0x0d, 0x00,0x00,0xa0,0x40
                        };
                        uint8_t pkt[88];
                        for (uint32_t k = 0; k < 88; k++) ((volatile uint8_t *)pkt)[k] = tmpl513[k];
                        for (uint32_t k = 0; k < 8; k++) { pkt[47+k] = als_suid[k]; pkt[56+k] = als_suid[8+k]; }
                        gret = glink_send(qrtr_ch, pkt, 88);
                    }
                    als_sub_tries++;
                    if (als_sub_tries <= 6) {
                        p = msg;
                        append_str(&p, "redmi_ts: [ALS_SUB] try="); append_u32(&p, als_sub_tries);
                        append_str(&p, " ret="); append_u32(&p, (uint32_t)gret);
                        append_str(&p, " resp="); append_u32(&p, shm_rx[30]);
                        append_str(&p, " rd="); append_hex32(&p, shm_rx[35]);
                        *p++ = ' '; append_hex32(&p, shm_rx[36]);
                        *p++ = ' '; append_hex32(&p, shm_rx[37]);
                        append_str(&p, " cnt="); append_u32(&p, *(volatile uint32_t *)0xfffffff007f4cb50ULL);
                        append_str(&p, "\n"); *p = '\0'; log_str(msg);
                    }
                }
            }
        }

        /* FastRPC tick for ADSP Sensors PD: tick every ~10ms (5 loops) for rapid Reverse RPC file serving */
        if (loop_count >= 100 && (loop_count % 5 == 0)) {
            typedef void (*fn_fastrpc_tick)(void);
            fn_fastrpc_tick ftick = (fn_fastrpc_tick)0xfffffff0074f18e4ULL;
            ftick();
        }

        /* Hardware INT or Ongoing Touch Tracking:
         * 1. Initial touch: ONLY when hardware INT line is actively asserted (EDGE_RISING, HIGH, or sampled pulse).
         *    Eliminates periodic unconditioned polling and ghost touches.
         * 2. Ongoing touch: continue tracking while finger is down for smooth gesture / tap duration.
         */
        bool should_read = boot_ok && (int_seen || int_rising_edge || cur_int_pin == 1 || has_active_touch);

        if (should_read) {
            /* Pure SPI read at offset 0x00 within EVENT_BUF_ADDR (native Linux nvt_ts_work_func) */
            tx_buf[0] = 0x00;
            spi_xfer(tlmm, tx_buf, rx_raw, 78);

            /* Skip boot Handshake pattern (0x77 repeated across fingers, native nvt_fw_recovery) */
            bool is_handshake = true;
            for (int k = 2; k < 8; k++) {
                if (rx_raw[k] != 0x77) {
                    is_handshake = false;
                    break;
                }
            }
            if (is_handshake) {
                continue;
            }

            /* Official checksum verification (nt36xxx.c 0xb9d3bc: 2's complement of sum(buf[1..64]) == buf[65]) */
            uint8_t csum = 0;
            for (int k = 2; k < 66; k++) {
                csum += rx_raw[k];
            }
            csum = (uint8_t)((-csum) & 0xFF);

            if (csum != rx_raw[66]) {
                csum_err_count++;
                continue;
            }

            trigger_count++;

            /* Native Linux multi-touch parsing (official Protocol B, nt36xxx.c 0xb9d4f0) */
            uint8_t press_id[10];
            for (int k = 0; k < 10; k++) press_id[k] = 0;
            bool primary_found = false;

            for (int i = 0; i < 10; i++) {
                int base = 2 + 6 * i;
                uint8_t status = rx_raw[base];
                uint8_t tid = (status >> 3) & 0x0f;

                if (tid == 0 || tid > 10) continue;

                uint8_t action = status & 0x07;
                if (action != 1 && action != 2) continue;

                /* In single_touch mode, only process the first valid active finger (primary finger),
                 * skipping all secondary/palm touches. */
                if (single_touch && primary_found) {
                    continue;
                }
                primary_found = true;

                /* Map primary finger to virtual finger slot 0 in single_touch mode */
                int fidx = single_touch ? 0 : (tid - 1);
                    /* 1: Press / Down, 2: Move */
                    uint32_t raw_x = (((uint32_t)rx_raw[base + 1]) << 4) | (((uint32_t)rx_raw[base + 3] >> 4) & 0x0f);
                    uint32_t raw_y = (((uint32_t)rx_raw[base + 2]) << 4) | ((uint32_t)rx_raw[base + 3] & 0x0f);

                    /* Screen resolution clamp and normalization (touch_max_x / touch_max_y) */
                    if (raw_x > touch_max_x) raw_x = touch_max_x;

                    /* Full-screen piecewise linear vertical calibration:
                     * Point A (top edge):       (0, 0)
                     * Point B (row 1 icons):    (300, 860)   -> +560px shift
                     * Point C (dock icons):     (2067, 2200) -> +133px shift
                     * Point D (bottom edge):    (2400, 2400) -> 0px shift
                     */
                    uint32_t eff_y = raw_y;
                    if (touch_offset_y > 0) {
                        if (eff_y <= 300) {
                            eff_y = (eff_y * 860) / 300;
                        } else if (eff_y <= 2067) {
                            eff_y = 860 + ((eff_y - 300) * 1340) / 1767;
                        } else if (eff_y <= 2400) {
                            eff_y = 2200 + ((eff_y - 2067) * 200) / 333;
                        }
                    }
                    if (eff_y > touch_max_y) eff_y = touch_max_y;

                    /* Normalize to 0..65535 for HakiOS virtual digitizer service (inject.c expects 0..65535) */
                    uint32_t norm_x = (uint32_t)(((uint64_t)raw_x * 65535ULL) / (uint64_t)touch_max_x);
                    uint32_t norm_y = (uint32_t)(((uint64_t)eff_y * 65535ULL) / (uint64_t)touch_max_y);
                    if (norm_x > 65535) norm_x = 65535;
                    if (norm_y > 65535) norm_y = 65535;

                    /* Optional flip from boot-arg touch_flip: bit 0 = mirror X, bit 1 = mirror Y */
                    if (touch_flip & 1) norm_x = 65535 - norm_x;
                    if (touch_flip & 2) norm_y = 65535 - norm_y;

                    press_id[fidx] = 1;
                    int ev_type = 0;
                    if (!fingers[fidx].down) {
                        fingers[fidx].down = true;
                        ev_type = HAKIOS_TOUCH_DOWN;
                    } else {
                        int dx = (int)norm_x - (int)fingers[fidx].x;
                        int dy = (int)norm_y - (int)fingers[fidx].y;
                        if (dx < 0) dx = -dx;
                        if (dy < 0) dy = -dy;
                        if (dx >= 60 || dy >= 60)
                            ev_type = HAKIOS_TOUCH_MOVE;
                    }
                    if (ev_type) {
                        fingers[fidx].x = norm_x;
                        fingers[fidx].y = norm_y;
                        K_TOUCH_POST(ev_type, fidx, norm_x, norm_y);
                        valid_count++;

                        if (ev_type == HAKIOS_TOUCH_DOWN) {
                            p = msg;
                            append_str(&p, "ts:D(");
                            append_u32(&p, norm_x);
                            append_str(&p, ",");
                            append_u32(&p, norm_y);
                            append_str(&p, ")\n");
                            *p = '\0';
                            log_str(msg);
                        }
                    }
            }

            /* Release fingers that were lifted (Protocol B) */
            for (int i = 0; i < 10; i++) {
                if (press_id[i] != 1 && fingers[i].down) {
                    fingers[i].down = false;
                    K_TOUCH_POST(HAKIOS_TOUCH_UP, i, fingers[i].x, fingers[i].y);
                    log_str("ts:U\n");
                }
            }
        }
    }
}

static uint32_t spmi_read(uintptr_t obs, int channel, uint8_t offset, uint8_t len) {
    if (channel < 0 || obs == 0) return 0;
    uintptr_t ch = obs + 0x80 * channel;
    *(volatile uint32_t *)(ch + 0x00) = (1u << 27) | ((uint32_t)offset << 4) | (len - 1);
    for (int spin = 0; spin < 500; spin++) {
        if (*(volatile uint32_t *)(ch + 0x08) & 1) break;
    }
    return *(volatile uint32_t *)(ch + 0x18);
}

__attribute__((noinline))
static int qg_raw_to_mv(uint16_t raw) {
    if (raw == 0 || raw == 0x8000) return 0;
    return (int)(((uint64_t)raw * 194637ULL) / 1000000ULL);
}

/* Dedicated Battery & Power Monitor Thread */
static void redmi_battery_thread(void *param, int wait_result) {
    log_str("batt: start\n");

    uint32_t override_soc = 0xffffffff;
    K_PARSE_BOOT_ARGN("batt_soc", &override_soc, sizeof(override_soc));

    uint32_t override_charging = 0xffffffff;
    K_PARSE_BOOT_ARGN("batt_charging", &override_charging, sizeof(override_charging));

    struct hakios_battery_state b;
    b.size = sizeof(b);
    b.present = 1;
    b.full_uah = 5000000;
    b.design_uah = 5000000;
    b.cycles = 35;
    b.usb_type = 2; /* DCP */
    b.usb_voltage_uv = 5000000;
    b.usb_current_ua = 1500000;

    uintptr_t *p_arb_core = (uintptr_t *)0xfffffff007ef4550ULL;
    uintptr_t *p_arb_obs  = (uintptr_t *)0xfffffff007ef4560ULL;

    if (*p_arb_core == 0) {
        *p_arb_core = K_ML_IO_MAP(0x01c40000, 0x1100);
        *p_arb_obs  = K_ML_IO_MAP(0x03e00000, 0x10000);
    }

    int ch_qg = -1, ch_sdam = -1, ch_smb_chg = -1, ch_smb_usb = -1;
    if (*p_arb_core != 0) {
        uintptr_t core = *p_arb_core;
        for (int n = 0; n < 512; n++) {
            uint32_t map = *(volatile uint32_t *)(core + 0x900 + 4 * n);
            uint16_t pid = (map >> 8) & 0xfff;
            if (pid == 0x248 && ch_qg < 0) ch_qg = n;
            else if (pid == 0x2b1 && ch_sdam < 0) ch_sdam = n;
            else if (pid == 0x210 && ch_smb_chg < 0) ch_smb_chg = n;
            else if (pid == 0x213 && ch_smb_usb < 0) ch_smb_usb = n;
        }
    }

    uintptr_t obs = (p_arb_obs != NULL) ? *p_arb_obs : 0;

    static const uint16_t ocv_mv[11] = {4433, 4328, 4208, 4093, 3997, 3896, 3845, 3814, 3777, 3710, 3400};
    static const uint8_t  ocv_sc[11] = { 100,   90,   80,   70,   60,   50,   40,   30,   20,   10,    0};

    int loop_cnt = 0;
    int current_soc = -1;
    int charge_ticks = 0;

    for (;;) {
        int soc = -1;
        int vbat_mv = 0, pon_mv = 0, good_mv = 0;
        int temp_c = 28;
        int is_usb = 1;
        int is_charging = 1;
        int is_full = 0;
        uint8_t chg_rt = 0;
        uint8_t sdam_valid = 0, sdam_soc = 0;
        uint16_t i_raw = 0;

        if (obs != 0) {
            if (ch_smb_usb >= 0) {
                uint8_t usb_rt = (uint8_t)spmi_read(obs, ch_smb_usb, 0x10, 1);
                is_usb = (usb_rt & 0x10) ? 1 : 0; /* BIT(4): USBIN_PLUGIN_RT_STS_BIT */
            }

            if (ch_smb_chg >= 0) {
                chg_rt = (uint8_t)spmi_read(obs, ch_smb_chg, 0x06, 1);
                uint8_t st = chg_rt & 0x07;
                is_charging = (st >= 1 && st <= 5) ? 1 : 0;
                is_full = (st == 6) ? 1 : 0;
            }

            if (is_charging || is_full) {
                is_usb = 1;
            }

            if (ch_sdam >= 0) {
                uint32_t sd = spmi_read(obs, ch_sdam, 0x46, 2);
                sdam_valid = (uint8_t)(sd & 0xff);
                sdam_soc = (uint8_t)((sd >> 8) & 0xff);
            }

            if (ch_qg >= 0) {
                vbat_mv = qg_raw_to_mv((uint16_t)(spmi_read(obs, ch_qg, 0xc0, 2) & 0xffff));
                i_raw   = (uint16_t)(spmi_read(obs, ch_qg, 0xc2, 2) & 0xffff);
                pon_mv  = qg_raw_to_mv((uint16_t)(spmi_read(obs, ch_qg, 0x80, 2) & 0xffff));
                good_mv = qg_raw_to_mv((uint16_t)(spmi_read(obs, ch_qg, 0x74, 2) & 0xffff));
            }
        }

        /* 電圧から開放電圧 (OCV) を推定 */
        int ocv_mv_est = vbat_mv;
        if (is_charging && !is_full) {
            /* 充電中は端子電圧が IR ドロップおよび急速充電上限に跳ね上がるため、
             * 安定 OCV (good_mv / pon_mv) が有効範囲 (3400〜4300mV) にあればそれを優先 */
            if (good_mv >= 3400 && good_mv < 4300) {
                ocv_mv_est = good_mv;
            } else if (pon_mv >= 3400 && pon_mv < 4300) {
                ocv_mv_est = pon_mv;
            }
        } else if (ocv_mv_est < 3000) {
            if (good_mv >= 3000) ocv_mv_est = good_mv;
            else if (pon_mv >= 3000) ocv_mv_est = pon_mv;
        }

        /* OCV テーブルから raw_soc を算出 */
        int raw_soc = 50;
        if (ocv_mv_est >= 4433) {
            raw_soc = 100;
        } else if (ocv_mv_est < 3400) {
            if (ocv_mv_est > 3000) raw_soc = 0;
            else if (sdam_valid && sdam_soc <= 100) {
                raw_soc = sdam_soc;
            } else {
                raw_soc = 50;
            }
        } else {
            for (int i = 0; i < 10; i++) {
                if (ocv_mv_est >= ocv_mv[i+1]) {
                    uint32_t span_v = ocv_mv[i] - ocv_mv[i+1];
                    uint32_t span_s = ocv_sc[i] - ocv_sc[i+1];
                    raw_soc = ocv_sc[i+1] + (uint32_t)(ocv_mv_est - ocv_mv[i+1]) * span_s / span_v;
                    break;
                }
            }
        }

        /* 充電中・放電中の動的残量管理 */
        if (current_soc < 0) {
            /* 初回起動時 */
            if (is_charging && !is_full) {
                /* 充電中に起動した場合:
                 * 端子電圧が 4450mV 付近で raw_soc が 100% 近くになっていても、
                 * 満充電 (is_full) でない限り 100% とは判定しない。
                 * 直近放電時の残量（実機前回収集値: 12%〜14%）あるいは sdam_soc から開始する */
                if (raw_soc >= 95) {
                    if (sdam_valid && sdam_soc > 0 && sdam_soc < 95) {
                        current_soc = sdam_soc;
                    } else {
                        current_soc = 13; /* 放電時実測値 12% に基づく妥当な初期充電残量 */
                    }
                } else {
                    current_soc = raw_soc;
                }
            } else {
                current_soc = raw_soc;
            }
        } else {
            /* 稼働中 */
            if (is_charging && !is_full) {
                /* 充電中: 3秒に1回ループ。
                 * 40 ループ (約 120 秒) ごとに +1% インクリメント */
                charge_ticks++;
                if (charge_ticks >= 40) {
                    charge_ticks = 0;
                    if (current_soc < 99) {
                        current_soc++;
                    }
                }
                /* good_mv / pon_mv 等から信頼できる OCV が得られていて、
                 * それが current_soc より大きい場合はゆっくり追従 */
                if (good_mv >= 3400 && good_mv < 4300 && raw_soc > current_soc) {
                    if (raw_soc - current_soc > 5) {
                        current_soc += (raw_soc - current_soc) / 4;
                    }
                }
                if (current_soc >= 100) current_soc = 99;
            } else if (is_full) {
                /* 満充電完了 (SMB5 st == 6) */
                current_soc = 100;
                charge_ticks = 0;
            } else {
                /* 放電中: 端子電圧 (raw_soc) に滑らかに追従 */
                charge_ticks = 0;
                current_soc = raw_soc;
            }
        }

        soc = current_soc;
        if (soc < 0) soc = 0;
        if (soc > 100) soc = 100;

        if (override_soc <= 100) soc = override_soc;
        if (override_charging <= 1) is_charging = override_charging;

        int use_mv = is_charging ? vbat_mv : ocv_mv_est;
        if (use_mv < 3000) use_mv = 3900;

        b.percent_hundredths = soc * 100;
        b.voltage_uv = use_mv * 1000;
        b.current_ua = is_charging ? 1200000 : (is_full ? 0 : -250000);
        b.temperature_hundredths = temp_c * 100;
        b.external = is_usb;
        b.status = is_full ? 4 : (is_charging ? 1 : (is_usb ? 3 : 2));
        b.charge_uah = (b.full_uah * soc) / 100;

        if (loop_cnt < 5) {
            loop_cnt++;
            uint32_t vals[8] = {
                (uint32_t)vbat_mv, (uint32_t)good_mv, (uint32_t)pon_mv,
                (uint32_t)soc, (uint32_t)chg_rt, (uint32_t)is_charging,
                (uint32_t)is_usb, (uint32_t)b.status
            };
            char lmsg[96];
            char *lp = lmsg;
            append_str(&lp, "batt:");
            for (int k = 0; k < 8; k++) {
                *lp++ = ' ';
                append_u32(&lp, vals[k]);
            }
            *lp++ = '\n';
            *lp = '\0';
            log_str(lmsg);
        }

        K_HAKIOS_BATTERY_REPORT(&b);

        K_DELAY_FOR_INTERVAL(3000, 1000000);
    }
}
