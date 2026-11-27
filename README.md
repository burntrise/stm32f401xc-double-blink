# STM32F401CC double blink

The onboard active-low LED on PC13 flashes twice, then pauses. It is on for the first 100 ms and again from 200 to 300 ms. The pattern repeats every second.

TIM2 generates one update every 100 ms with a 16 MHz timer clock. The main loop polls the update flag and advances the pattern by one interval.

## Build

Install the Arm bare-metal toolchain (`arm-none-eabi-gcc` and `arm-none-eabi-objcopy`). Run from the project directory:

```sh
mkdir -p deps
git clone --depth 1 --branch v2.6.12 https://github.com/STMicroelectronics/cmsis-device-f4.git deps/cmsis-device-f4
git clone --depth 1 --branch 5.9.0 https://github.com/ARM-software/CMSIS_5.git deps/CMSIS_5
sh build.sh
```

The firmware binary is `build/double_blink.bin`.

## Flash

Enter USB DFU with BOOT0 and RESET. With `dfu-util` installed, run:

```sh
sudo dfu-util -d 0483:df11 -a 0 -s 0x08000000 -D build/double_blink.bin
```

Reset the board with BOOT0 released. The firmware builds for STM32F401CC. Testing the pattern on hardware is pending.
