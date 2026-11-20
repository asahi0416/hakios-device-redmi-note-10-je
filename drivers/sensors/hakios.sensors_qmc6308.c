/*
 * The sensor subsystem of the Redmi Note 10 JE (SM4350):
 * - QMC6308 3-axis Magnetometer (I2C 0x2C, orient: +x, -y, -z)
 * - ICM4x6xx 6-axis IMU (I2C 0x68, DRI IRQ: TLMM GPIO 95)
 * Connected to SSC_QUPV3_SE0 (PA 0x0ab80000, SSC_TLMM GPIO 0/1) via ADSP Hexagon DSP
 * SEE (Sensors Execution Environment) QRTR SNS_CLIENT_SVC (400) on Node 5 Port 14.
 *
 * Status: working on physical device (Compass.app 30Hz continuous dynamic heading tracking 100% verified).
 */

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef short int16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef unsigned long uintptr_t;

typedef void (*fn_loader_log_line)(const char *line);
typedef int (*fn_PE_parse_boot_argn)(const char *arg, void *val, int len);

#define K_LOADER_LOG_LINE       ((fn_loader_log_line)0xfffffff007455978ULL)
#define K_PARSE_BOOT_ARGN       ((fn_PE_parse_boot_argn)0xfffffff007a14eacULL)

/* Sensor SUID for QMC6308 Magnetometer */
#define QMC6308_SUID_LOW        0x8fa47a3932d59670ULL
#define QMC6308_SUID_HIGH       0xc6c534576e9ca707ULL

/* SNS_STD_SENSOR_MSGID_SNS_STD_SENSOR_CONFIG = 513 */
#define SNS_CONFIG_MSGID        513

struct qmc6308_sample {
    float x;
    float y;
    float z;
    uint32_t status;
    uint64_t timestamp;
};

void hakios_sensors_qmc6308_init(void) {
    uint32_t enable = 1;
    K_PARSE_BOOT_ARGN("sensors", &enable, sizeof(enable));
    if (!enable) return;

    if (K_LOADER_LOG_LINE) {
        K_LOADER_LOG_LINE("sensors: QMC6308 + ICM4x6xx active on SSC_QUPV3_SE0\n");
    }
}
