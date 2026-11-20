# Device: Redmi Note 10 JE (camellia / iris)

Everything in HakiOS that belongs to the Redmi Note 10 JE is here. The kernel, loader and user space
know nothing about the phone: addresses, interrupts, power rails and firmware come from its device
tree and its Android. A port to another Qualcomm phone is another directory like this one.

| What | Where |
|---|---|
| SoC | Qualcomm Snapdragon 480 5G (SM4350, "holi" / "camellia" in the device tree) |
| Maintainer | asahi0416 (asahibi0416@gmail.com) |
| Display | 6.5" FHD+ LCD (1080x2400 @60Hz), Novatek NT36672C (PID `0x595A`) |
| GPU | Adreno 619 (Hardware Metal via Mesa AIR->NIR->ir3 JIT @600MHz) |
| Sensors | QMC6308 (Magnetometer), ICM4x6xx (6-axis IMU) on `SSC_QUPV3_SE0` (I2C `0x2C`/`0x68`) |
| Battery | PM7250B QG (Fuel Gauge: PID `0x248`) with dynamic SOC calculation |
| Camera | Samsung S5KGM1ST (48MP RAW10) + OmniVision OV02B10 + WL2866D PMIC |
| Flashlight | PM6150L flash/torch (`0x05d3`) with 4-step gamma current curve (25..250mA) |
| UEFI for the phone | `uefi/`: Port of Mu-Silicium / LinuxLoader |
| Prebuilt images | `prebuilt/`: `device-tree.dtb`, `soc.args`, Fastboot recovery |
| Firmware | **not in the repository**: `pull-firmware.sh` pulls it off your phone over `adb` into `fw-*/` |

## Hardware Status Overview

See `device.conf` for the official status mapping:
- **Display**: Working (1080x2400 @60Hz, UEFI framebuffer & Metal zero-copy `IOMobileFramebuffer`)
- **Touch**: Working (Novatek NT36672C PID `595A`, SPI 4-byte CRC2 protocol, normalized 0..65535, `touch_flip=0`)
- **GPU**: Working (Adreno 619, Hardware Metal, QuartzCore / CoreAnimation acceleration @600MHz)
- **Battery**: Working (PM7250B QG raw ADC + DTB LUT dynamic SOC, Apple `powerd` and `_UIBatteryView` low battery red `#FF3B30` / charging green `#34C759` ⚡ display)
- **Camera**: Working (Samsung S5KGM1ST 48MP raw Bayer streaming, live preview in Camera.app)
- **Flashlight / Torch**: Working (PM6150L 4-step regulation 25..250mA, `AVCaptureDevice` torch sync)
- **Sensors**: Working (QMC6308 magnetometer, 30Hz continuous dynamic Compass.app dial rotation)
- **USB**: Working (USB DWC3 SuperSpeed, Fastboot protocol with zero-stall log & screenshot capture)

## Firmware

```sh
devices/redmi-note-10-je/pull-firmware.sh      # with the phone in Android, on adb
```

Pulls the GPU (`fw-gpu/`), Wi-Fi (`fw-wifi/`), the audio DSP (`fw-audio/`, battery and charging
come through it), the vibration motor (`fw-haptic/`), the modem (`fw-modem/`, with `image/` for its
TFTP) and the cameras (`fw-camera/`). All of it is the vendor's and stays out of git.

## Running

```sh
# Staging and booting kernel on Slot A
python xl.py stage payload.bin
python xl.py run
```

## SoC Addresses: SM4350 vs Reference (SM7325)

The kernel reads SoC addresses from `devices/redmi-note-10-je/soc.args`:

| Argument | Device-tree source | SM4350 (Redmi Note 10 JE) | POCO X5 Pro (SM7325) |
|---|---|---|---|
| `soc_ipa_base` | `qcom,ipa` reg `ipa-base` + 0x40000 | `0x5840000` | `0x1e40000` |
| `soc_gsi_base` | `qcom,ipa` reg `gsi-base` | `0x5804000` | `0x1e04000` |
| `soc_ipcc` | `qcom,ipcc` reg | `0x208000` | `0x408000` |
| `soc_apps_smmu` | `apps-smmu` reg | `0xc600000` | `0x15000000` |
| `soc_smem` | reserved-memory `qcom,smem` | `0x80900000` | `0x80900000` |
| `soc_imem` | `qcom,msm-imem` | `0xc000000` | `0x14600000` |
| `soc_ipa_stream` | `ipa_smmu_ap` iommus stream | `0x4a0` | `0x480` |
| `soc_ipa_stream_uc` | `ipa_smmu_uc` iommus stream | `0x4a2` | `0x482` |
| `soc_pas_mpss` | `qcom,mss` `qcom,pas-id` | `0x4` | `0x4` |
| `soc_pas_ipa` | `qcom,ipa_fws` `qcom,pas-id` | `0xf` | `0xf` |
| `soc_ipa_fw` | `qcom,ipa_fws` `qcom,firmware-name` | `ipa_fws` | `yupik_ipa_fws` |
