# SPDX-License-Identifier: Apache-2.0

# keep first
#board_runner_args(stm32cubeprogrammer "--port=swd" "--reset-mode=hw" "--extload=CLIVEONE-W25Q128_STM32U545-PB10-PA4-PB1-PB0-PA7-PA6.stldr")
#board_runner_args(stm32cubeprogrammer "--erase" "--port=swd" "--reset-mode=hw")

board_runner_args(stm32cubeprogrammer "--port=swd" "--reset-mode=hw")
if(CONFIG_STM32_MEMMAP OR CONFIG_BOOTLOADER_MCUBOOT)
    board_runner_args(stm32cubeprogrammer "--port=swd" "--reset-mode=hw" "--extload=CLIVEONE-W25Q128_STM32U545-PB10-PA4-PB1-PB0-PA7-PA6.stldr")
endif()

board_runner_args(stlink_gdbserver "--extload=CLIVEONE-W25Q128_STM32U545-PB10-PA4-PB1-PB0-PA7-PA6.stldr")

# keep first
include(${ZEPHYR_BASE}/boards/common/stm32cubeprogrammer.board.cmake)
include(${ZEPHYR_BASE}/boards/common/openocd-stm32.board.cmake)
include(${ZEPHYR_BASE}/boards/common/jlink.board.cmake)

#set(PIGWEED_OPENOCD_SCRIPTS
#        "${ZEPHYR_BASE}/../modules/lib/matter/.environment/cipd/packages/pigweed/openocd/scripts")
#
#if(EXISTS "${PIGWEED_OPENOCD_SCRIPTS}")
#    board_runner_args(openocd "--openocd-search=${PIGWEED_OPENOCD_SCRIPTS}")
#endif()

#board_set_debugger(openocd)