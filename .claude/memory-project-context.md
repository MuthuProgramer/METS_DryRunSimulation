# Project Context: HF-RPE (High Frequency Receiver Processor Exciter)

## Overview
C-based embedded Linux application for an HF Receiver Processor on a DP-ECM-1071 VPX board (ARM64, Linux 4.19.55).
The application runs on a Wideband Fast Scan Receiver (WBFSR) platform, performing spectrum detection (Fixed Frequency, Hopper/FH, Burst) and signal jamming capabilities.

## Build System
- Top-level Makefile compiles ~33K lines of C across FW_SRC and HAL_SRC
- Links against FFTW3 library, custom I2C/SATA drivers, and DP-ECM-1071 board driver
- Output binary: `DP-ECM-1071-V1-FWO-SRX-ARM64-LINUX-1V00`
- Cross-compilation target: ARM64 Linux, but supports Windows (WIN32) and VxRTOS simulation

## Directory Structure
```
FW_SRC/          - Main application logic (RPE_*.c files)
  RPE_Main.c         - Entry point, signal handlers, platform abstraction
  RPE_OnInitial.c    - Initialization sequence (board, ADC, DMA, I2C, PLL, etc.)
  RPE_App_Server.c   - TCP server thread, ECM communication protocol
  RPE_Detection.c    - Signal detection algorithms (FF, FH, Burst)
  RPE_Jammer.c       - Jamming strategies
  RPE_Exciter_*.c    - Exciter/waveform generation module
  RPE_HF_*.c         - HF-specific ADC, tuner, jammer wrappers
  RPE_*_Wrapper.c    - SPI, I2C, DMA, SPI wrapper implementations
  RPE_Mixfft.c       - FFT processing
  RPE_FreqClassifier.c - Frequency classification
  HFRPE_Calibration.c - Calibration routines
  DP_*.c              - Driver/print utility files

HAL_SRC/         - Hardware Abstraction Layer
  HAL_lib.c          - Core HAL functions
  HAL_RF_Tuner.c     - RF tuner abstraction
  HAL_adc.c          - ADC abstraction
  DP_ECM_1071_driver/ - Board-specific driver (structs, procs)
  I2C/               - I2C bus implementation
  SATA/              - SATA driver (libdpvpx0206sata.so)

INCLUDE/           - Header files (~13K lines)
  All .h files referenced from FW_SRC

Comb_Jam/          - FFTW3 FFT library and related code
Config_Files/      - Runtime configuration files
SJC/               - FPGA SJC-related code
FPGA_Sequence/     - FPGA configuration sequences
Init_Script/         - Boot/init scripts
```

## Platform Abstraction (3 platforms: Linux, Windows, VxRTOS)
- `#ifdef WIN32` - Windows simulation mode (Winsock, chdir with backslashes, time APIs)
- `#elif linux` - Production target (pthread, sockets, shared memory, mmap, signal handlers)
- `#else` - VxRTOS (taskSpawn, semLib, sockLib, etc.)
- Linux-specific features: shared memory (shmget/shmat), DMA mmap, pthread mutex/semaphore, signal handlers (SIGINT, SIGPIPE, SIGTERM)
- Windows-specific: WSAStartup/WSACleanup, chdir/mkdir, timeBeginPeriod, file path backslashes

## Process & Threading Architecture

### Main Thread (RPE_Main.c:main())
1. WBSPU_WSAStartup() - Platform network init
2. DP_HFRPE_SRX_OnInitial() - Full initialization sequence
3. WBSPU_ThreadECMServer() - Create TCP server thread
4. WBSPU_Create_ThreadProcess() - Create FFT processing thread (DP_FFT_THREAD_ENABLE)
5. DFSRX_CBITServer() - Create CBIT monitoring thread
6. pthread_join() - Wait for server and CBIT threads (Linux only)

### Initialization Sequence (DP_HFRPE_SRX_OnInitial())
1. Shared memory creation (Linux: shmget, Windows: malloc)
2. Clock default config retrieval
3. PLL config file read (internal/external)
4. Board initialization (DP_HFRPE_Board_OnInitial)
5. ADC initialization
6. JESD initialization
7. DAC/Jamming initialization
8. RF mode configuration
9. Calibration loading
10. Protected band frequency file load
11. Wideband noise data file read (0.05-20MHz, 29MHz)
12. DMA initialization (Linux: mmap, register DMA)
13. FFT frame averaging setup
14. I2C device initialization
15. PBIT (Power-On Built-In Test)
16. Mutex/semaphore creation for threads
17. Message queue init for frequency classifier
18. NAV data load and GPS position update
19. Log table construction (init_log_table)
20. Signal handler setup (SIGPIPE, SIGINT, SIGTERM, SIGCHLD)

### Threading Model
- **ECM Server Thread**: TCP listener, accepts client connections, processes command/response protocol with header/footer framing (AAAB BABB / CCCD DCDD)
- **FFT Processing Thread**: Created via WBSPU_Create_ThreadProcess(), processes FFT data
- **CBIT Thread**: Continuous Built-In Test monitoring
- **Frequency Classification Thread**: Mutex-protected frequency classification pipeline
- **AGC Thread**: Automatic Gain Control thread
- **Mutexes**: g_Mutex_Thread_Lock, g_Mutex_Auto_Thrshold_Lock, g_Mutex_Zoom_Spec_Lock, g_NAV_DataMutex, g_Mutex_FreqClassification, g_FFReports_PipelineMutex
- **Semaphores**: g_FreqClassificationProcessingSem

## Communication Protocol
- **TCP Server** on DEFAULT_PORT (Linux: INADDR_ANY, Windows: SIMULATION_IP_ADDR)
- Protocol framing: Header = {0xAA, 0xAB, 0xBA, 0xBB}, Footer = {0xCC, 0xCD, 0xDC, 0xDD}
- Message format: [Header][MessageLength][MessageID][MessageData]
- Uses GET_TCPCOMM_HANDLE macro for command/response packet access
- Command structure: S_COMMAND_FROM_ECM, Response structure: S_RESPONSE_TO_ECM
- Poll-based socket reading on Linux (DP_POLL), select-based on Windows

## Naming Conventions

### Prefixes
- `WBSPU_` - Wideband Server Processor Utility (main application functions/macros)
- `RPE_` - Receiver Processor Exciter (core module functions/macros)
- `DP_` - Data Patterns (driver/utility functions, macros)
- `DFSFX_` - DFS RX specific functions
- `WBFSR_` - Wideband Fast Scan Receiver (detection functions)
- `DP_HFRPE_` - HF RPE specific functions
- `DP_ECM_1071_APP_` - ECM-1071 board app-level functions

### Variable Prefixes (Hungarian-style with type hints)
- `g_` - Global variables
- `p` - Pointer parameter prefix
- `in_` / `out_` - Input/output parameter prefixes
- `uc` - unsigned char
- `us` - unsigned short
- `ul` / `ui` - unsigned long / unsigned int
- `s` / `short` - short return value
- `f` - float
- `d` - double
- `arr` - array
- `sz` / `str` - string
- `pS` - pointer to structure
- `pU` - pointer to union

### Structure/Typedef Naming
- `S_` prefix for structures (S_WBSPU_GLOBAL_HANDLE, S_COMMAND_FROM_ECM)
- `SDP_` prefix for DP-specific structures (SDP_PLL_CONFIG_INFO)
- `SDP_FREQ_CLASSIFIER_GLOBAL_HANDLE` - Global handles

### Function Naming
- PascalCase with prefix: `WBSPU_ThreadECMServer`, `DP_HFRPE_SRX_OnInitial`, `DP_ECM_1071_APP_ReadLong`
- Compound words: `WBSPU_ThreadECMServerTask`, `DP_HFRPE_DisplaySysInfo`

### Macro Naming
- ALL_CAPS with prefix matching module: `WBSPU_SUCCESS`, `NBRPE_SUCCESS`, `DP_RPE_FFT_THREAD_ENABLE`
- Error codes: negative values with descriptive names like `WBSPU_INVALID_GROUP_ID`, `DP_RPE_JAM_CARRIER_FRQ_ERROR`

### Constants
- `NBRPE_` prefix for generic constants: `NBRPE_SUCCESS`, `NBRPE_ZERO`, `NBRPE_ONE`
- Platform constants: `WIN32`, `linux`, `XENOMAI_3p1`

## Coding Standards & Patterns

### File Header
All files begin with copyright header block:
```c
/*============================================================================================
//  File Name		:	WBSPU_Main.h
//  Description		:
//	Last Updated Date	:	21/07/2015
//	Created by			:	Suresh Krishna S
//  Copy Rights & 		:	(C)2015, Data Patterns (India) Pvt Ltd.
============================================================================================*/
```

### Return Values
- `short` return type for most functions
- `NBRPE_SUCCESS` (0) or `WBSPU_SUCCESS` (0) for success
- `NBRPE_FAILURE` (-1) or negative error codes for failure
- Error codes defined in RPE_Error_Macros.h with category-based offsets (ECM: -1000, ADC: -2000, DMA: -3000, etc.)

### Error Handling Pattern
```c
sRetVal = SomeFunction();
if(sRetVal != NBRPE_SUCCESS)
{
    printf("ERROR\t: Description of failure\r\n");
}
else
{
    printf("SUCCESS\t: Description of success\r\n");
}
```

### Cross-Platform Code
```c
#ifdef WIN32
    // Windows-specific implementation
#elif linux
    // Linux-specific implementation
#else
    // VxRTOS/other platform
#endif
```

### Memory Management
- Linux: shmget/shmat for shared memory, mmap for DMA
- Windows: malloc/free
- File I/O: standard fopen/fread/fwrite/fclose with path handling for both platforms
- DMA descriptors: 32 max, 1MB per descriptor

### Logging
- printf-based with severity prefixes: `ERROR\t:`, `SUCCESS\t:`, `INFO\t:`, `WARNING\t:`
- File logging to configurable paths (separate calib, config, and log directories)
- Linux: `/mnt/sd-mmcblk0p2/dp_config/` and `/run/media/sda1/`
- Windows: relative to current directory with backslash paths

### Critical Patterns
1. **NULL pointer checks**: All function parameters validated before use
2. **Mutex locking**: Protects shared data structures (NAV data, FFT reports)
3. **Signal handlers**: SIGINT/SIGTERM for cleanup, SIGPIPE for client disconnect
4. **Poll-based socket I/O**: Linux uses poll(), Windows uses blocking sockets
5. **Endianness**: htonl/ntohl used for cross-platform data transfer
6. **Packed structures**: `#pragma pack (1)` for protocol structures

## Key Data Flows

### Command Processing Flow
1. TCP client connects -> ECM Server Thread accepts
2. Header/Footers framing -> Message parsing state machine
3. S_COMMAND_FROM_ECM populated -> Command dispatch based on MessageID
4. Response structure S_RESPONSE_TO_ECM populated -> Sent via TCP

### Detection Processing Flow
1. ADC acquires I/Q data -> DMA transfer
2. FFT processing (MIXFFT) -> Spectrum data
3. Detection algorithms (FF/FH/Burst) -> Detection reports
4. Frequency classification -> Reports to ECM client

### Initialization Dependencies
1. Board driver open -> FPGA communication
2. ADC init -> Data acquisition ready
3. DMA init -> Memory mapping for data transfer
4. I2C init -> Peripheral control
5. PLL config -> Clock configuration
6. Calibration -> Amplitude/Frequency correction

## Key Files for Review
- `FW_SRC/RPE_Main.c` - Entry point, signal handling, platform abstraction
- `FW_SRC/RPE_OnInitial.c` - All initialization logic
- `FW_SRC/RPE_App_Server.c` - TCP server, command processing
- `FW_SRC/RPE_Detection.c` - Detection algorithms
- `FW_SRC/RPE_Jammer.c` - Jamming logic
- `INCLUDE/RPE_Global_struct.h` - All data structures
- `INCLUDE/RPE_Error_Macros.h` - Error code definitions
- `INCLUDE/RPE_Macros.h` - Constants and macros
- `HAL_SRC/DP_ECM_1071_driver/` - Board driver interface
