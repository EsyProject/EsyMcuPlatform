<!--
SPDX-FileCopyrightText: 2026 EsyProject contributors

SPDX-License-Identifier: Apache-2.0
-->

# Changelog

## [0.1.1] - 2026-12-11

This 0.x source release includes public API and ABI changes from 0.1.0.
Read the migration notes below and rebuild the platform and consumers together.

### Added

- LMX2592/LMX2594 VCO calibration snapshots and full-assist tuning.
- Classic ESP32 station Wi-Fi/DHCP, ADC1 oneshot acquisition, caller-driven
  TWAI CAN, and explicit Light-sleep and reset-class Deep-sleep contracts.
- Caller-driven DMA/PWM scheduler cores, a UART OS worker, and scheduler
  pacing queries with explicit execution and resource ownership.
- Pico XIO SPI per-word chip select, caller-owned PIO program/state-machine
  execution, and finite FIFO DMA transfers.
- Independent AD7276 raw decoding and TCD1254 timing/readout qualification
  cores; hardware transport and application policy remain consumer-owned.
- Public storage sizing guidance and BLE database sizing macros, opaque
  capacity/alignment proofs, runtime capacity/overflow checks, and focused
  boundary tests including a narrow native OS field configuration.
- Pinned ESP-IDF 5.3.4 native consumer profiles and final ELF symbol checks
  for core, peripheral, managed, radio and power configurations.

### Fixed

- Serialize raw lwIP operations with the native core-locking contract and
  make ESP32 Wi-Fi teardown and resource retention explicit.
- Complete native DMA from IRQ callbacks instead of owner polling; remove
  software-emulated asynchronous operations where native support is absent.
- Use native ESP32 MCPWM capture and reject the previous Pico GPIO timestamp
  fallback rather than presenting it as timer-capture hardware.
- Reject unsupported GPIO wake/pull settings, timer periods, ADC channel
  mappings, SPI rates and timer DMA/TRGO combinations at public boundaries.
- Validate caller-owned resource sizes, units, alignment, address ranges and
  applicable overlap before access, with documented failure behavior.
- Validate complete Mbed TLS release metadata and fetch the pinned FatFs
  R0.16 source from its Git release mirror.

### Compatibility and Migration

- Remove calls to `esy_hal_dma_poll`, `esy_hal_pwm_poll`, `esy_hal_spi_poll`
  and `esy_hal_uart_poll`. Native DMA completion callbacks execute in IRQ
  context: keep them bounded and nonblocking, avoid HAL lifecycle/I/O reentry,
  and hand application work to the owning scheduler or a bounded notification.
- A Pico UART/XIO TX callback retires the source buffer; the final stop bit
  may still be pending. Check `esy_hal_uart_is_busy(uart, true)` before power
  transitions, reconfiguration or deinitialization.
- A successful Pico hardware SPI abort disables the instance; deinitialize
  and reinitialize it before further I/O. SPI wire-tail failure also requires
  deinitialization and reinitialization before reuse.
- Replace `esy_hal_xio_spi_transfer_dma` with `esy_hal_spi_transfer_dma` and
  `esy_spi_scheduler_get_write_buffer_with_arg` with the capacity-aware
  `esy_spi_scheduler_get_read_write_buffer_with_arg`.
- Check the new `esy_err_t` results from XIO SPI/UART and Wi-Fi deinitializers.
  Preserve resources and retry when cleanup has not completed successfully.
- Rebuild all library, custom backend and consumer translation units. SPI
  private storage changes from 256 to 264 bytes and UART from 448 to 480 bytes;
  DMA runtime, vtables, CAN/XIO configuration and UART scheduler requests also
  change. Keep storage overrides consistent, remove custom backend poll hooks,
  and use current initializers for added configuration fields.
- ESP32 SPI/UART DMA and UART RX streaming return `ESY_ERR_NOT_SUPPORTED`;
  I2C no longer advertises software-emulated DMA. Use supported synchronous
  operations or the documented scheduler/OS adapters. Pico generic DMA rejects
  non-NULL half-transfer callbacks; use terminal callbacks, including
  `on_progress = NULL` for terminal-only PWM scheduler requests.
- Pico timer capture is unsupported. ESP32 capture uses native MCPWM group/
  slot configuration and counter semantics. SDK-only startup must bind the
  documented execution-context callbacks; `esy_os_init()` does this for the OS
  adapter. ADC's new default sampling selection preserves existing enum values
  and the prior STM32 15-cycle default.
- ESP32 reset-class Deep-sleep invalidates live handles and does not provide
  an RTC-memory retention interface; recreate resources after restart.
- ESP32 raw lwIP integration requires `CONFIG_LWIP_TCPIP_CORE_LOCKING=y` and
  `CONFIG_LWIP_CHECK_THREAD_SAFETY=y`. Call endpoints from their application
  owner without an outer native core lock.
- Invalid, insufficient, overflowing, misaligned or prohibited overlapping
  storage is rejected according to each API's error and recovery contract.
  A pointer-and-size API still requires truthful accessible-object capacities.
- To roll back, pin the complete platform to `v0.1.0`, restore matching public
  headers/custom backends and perform a clean firmware rebuild; do not mix
  objects from the two releases.

### Known Limits

- This is a source release, with no universal firmware image or prebuilt
  archive. Supported operations remain specific to the selected backend,
  feature set, SDK and provider configuration.
- Host tests, sanitizers and native cross-builds do not establish hardware
  timing, IRQ/DMA behavior, Flash power-loss recovery or board qualification.
  No new physical-board smoke/HIL results are claimed for this release.
- Worst-case target stack margins and provider allocation peaks remain
  consumer measurements; static handle capacity does not establish them.

## [0.1.0] - 2026-10-28

### Added

- Initial Apache-2.0 source release of the reusable C11 platform library.
- Public hardware abstraction APIs, device selection and CMake integration
  for Pico/RP2040, Pico 2/RP2350 Arm, selected STM32F4 devices and a partial
  classic ESP32 backend. Peripheral support follows the backend capability
  matrix; inclusion of a device does not imply support for every feature.
- FreeRTOS wrappers, static or caller-owned resource contracts, common
  containers, state machines and protocol codecs.
- Optional middleware for logging, diagnostics, watchdog supervision,
  bootloader and OTA composition, storage, protocols, connectivity and GUI
  integration, with explicit provider and feature dependencies.
- Module-owned host tests, reusable test support, contract checks, coverage
  gates and locked host-test provider setup.
- Integration, portability, resource ownership and hardware verification
  documentation.

### Compatibility and Integration

- This is the initial 0.x release. Public API and ABI stability is not yet
  guaranteed; consumers should pin a tested release commit and review changes
  before upgrading.
- Consumers own device and feature selection, board resources, SDK/RTOS
  providers, application startup and the final firmware link.
- Library-owned static storage does not eliminate allocations inside SDKs,
  third-party providers or consumer applications. See the documented memory
  model for those boundaries.

### Known Limits

- This is a source release. It does not include a universal firmware image or
  prebuilt archive suitable for every consumer configuration.
- Host tests and cross-builds do not establish hardware timing, peripheral
  behavior, Flash power-loss recovery or production readiness. Hardware smoke
  and HIL acceptance remain specific to the selected device and configuration.
- See the backend capability matrix and individual module documentation for
  unsupported operations, provider requirements and execution contracts.
