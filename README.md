# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## Real-Time Temperature Readout Using ADC TempSense and UART
This demo shows how to configure and use the UART MCAL driver together with the ADC TempSense peripheral from the Real-Time Drivers (RTD) package on the S32K356 microcontroller using S32 Design Studio. Each loop iteration reads the on-chip die temperature via the internal TempSense channel, formats the result using integer fixed-point arithmetic, and transmits it along with welcome messages through LPUART6.
[<p align="center"><img src="images/FRDM-A-S32K356-ADC-TempSense-UART.png" width="500"/></p>](./images/FRDM-A-S32K356-ADC-TempSense-UART.png)

#### Boards: FRDM-A-S32K356
#### Categories: Low Power, Analog Front End
#### Peripherals: UART, ADC
#### Toolchains: S32 Design Studio IDE

## Table of Contents
1. [Software and Tools](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [Support](#step5)
6. [Release Notes](#step6)

## 1. Software and Tools<a name="step1"></a>
This example was developed using the FRDM Automotive Bundle for S32K3 + S32M27. To download and install the complete software and tools ecosystem, use the following link:
- [ FRDM Automotive S32K3 + S32M27 Board Installation Package](https://www.nxp.com/app-autopackagemgr/automotive-software-package-manager:AUTO-SW-PACKAGE-MANAGER?currentTab=0&selectedDevices=S32K3&applicationVersionID=203)

## 2. Hardware<a name="step2"></a>
### 2.1 Required Hardware
- Personal Computer
- Type-C USB cable
- [FRDM-A-S32K356](https://www.nxp.com/design/design-center/development-boards-and-designs/FRDM-A-S32K356) [<p align="center"><img src="https://www.nxp.com/assets/images/en/dev-board-image/FRDM-A-S32K356-TOP.jpg" width="600"/></p>](https://www.nxp.com/assets/images/en/dev-board-image/FRDM-A-S32K356-TOP.jpg)

### 2.2 Debugger Connection
- Connect the Type-C USB cable to PC and FRDM-A-S32K356 board for power supply and debugging

## 3. Setup<a name="step3"></a>

### 3.1 Import the Project into S32 Design Studio IDE
1. Open S32 Design Studio IDE, in the Dashboard Panel, choose **Import project from Application Code Hub**.
   [<p align="center"><img src="images/import_project_1.png" width="400"/></p>](./images/import_project_1.png)

2. Find the demo by searching: [dm-adc-tempsense-uart-s32k356](https://mcuxpresso.nxp.com/appcodehub?search=dm-adc-tempsense-uart-s32k356)
3. Open the project, click the **GitHub link**, S32 Design Studio IDE will automatically retrieve project attributes, then click **Next>**.
    [<p align="center"><img src="images/import_project_3.png" width="600"/></p>](./images/import_project_3.png)

4. Select **main** branch and then click **Next>**.

5. Select your local path for the repo in **Destination->Directory:** window. The S32 Design Studio IDE will clone the repo into this path, click **Next>**.

6. Select **Import existing Eclipse projects** then click **Next>**.

7. Select the project in this repo (only one project in this repo) then click **Finish**.

### 3.2 Generating, Building and Running the Example
1. In Project Explorer, right-click the project and select **Update Code and Build Project**. This will generate the configuration (Pins, Clocks, Peripherals), update the source code and build the project using the active configuration (e.g. Debug_FLASH).
Make sure the build completes successfully and the *.elf file is generated without errors.
[<p align="center"><img src="images/update_and_build.png" width="200"/></p>](./images/update_and_build.png)
Press **Yes** in the **SDK Component Management** pop-up window to continue.

2. Go to **Debug** and select **Debug Configurations**. There will be a debug configuration for this project:
[<p align="center"><img src="images/Debug_config.png" width="200"/></p>](./images/Debug_config.png)

        Configuration Name                  Description
        -------------------------------     -----------------------
        $(example)_debug_flash_pemicro      Debug the FLASH configuration using PEmicro probe

    Select the desired debug configuration and click on **Debug**. Now the perspective will change to the **Debug Perspective**.
    Use the controls to control the program flow.

## 4. Results<a name="step4"></a>

The example validates UART communication and on-chip temperature sensing. Open a serial terminal on the enumerated COM port (settings: 115200 baud, 8 data bits, no parity, 1 stop bit, no flow control).

Each loop cycle (approximately 1 second apart) transmits three lines:
1. `TempSense: Temp=+34.1 degC` -- the on-chip die temperature read from the ADC TempSense channel. The raw Q11.4 fixed-point result from `Adc_TempSenseGetTemp()` is converted to integer degrees and tenths using integer arithmetic
2. `Hello, This message is sent via Uart!`
3. `Have a nice day!`

The ADC is calibrated once at startup (`Adc_Calibrate`) before TempSense is powered up, which is required for accurate readings.

[<p align="center"><img src="images/FRDM-A-S32K356-ADC-TempSense-UART-Demo.png" width="600"/></p>](./images/FRDM-A-S32K356-ADC-TempSense-UART-Demo.png)

## 5. Support<a name="step5"></a>
For general technical questions related to NXP microcontrollers, please use the *NXP Community Forum*.
#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-FRDM&ndash;A&ndash;S32K356-blue)](https://mcuxpresso.nxp.com/appcodehub?boards=FRDM-A-S32K356)

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-LOW%20POWER-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=low_power)
[![Category badge](https://img.shields.io/badge/Category-ANALOG%20FRONT%20END-yellowgreen)](https://mcuxpresso.nxp.com/appcodehub?category=analog_front_end)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-UART-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=uart)
[![Peripheral badge](https://img.shields.io/badge/Peripheral-ADC-yellow)](https://mcuxpresso.nxp.com/appcodehub?peripheral=adc)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-S32%20Design%20Studio%20IDE-orange)](https://mcuxpresso.nxp.com/appcodehub?toolchain=s32_design_studio_ide)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Note**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)


## 6. Release Notes<a name="step6"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        | July 1<sup>st</sup> 2026    |
| 1.1     | Updated to FRDM Automotive S32K3 + S32M27 (RTD 7.0.1) |August 26<sup>th</sup> 2026|
