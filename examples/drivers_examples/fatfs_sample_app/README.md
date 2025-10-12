## FATFS Sample Application Build Steps

This document outlines the essential steps to build the FATFS sample application within the SRSDK build system. This application demonstrates basic file operations using the FATFS library.

**Before You Begin:** Ensure an SD card is inserted into your development board.

### Select the default configuration for executing FATFS

To configure the build system specifically for the FATFS sample application, you need to select its appropriate defconfig file. These files define the default configuration options and are located in the *srsdk/examples/configs* directory.

The defconfig file for the FATFS sample application is `cm55_fatfs_sample_app_defconfig`.

#### To select the FATFS default configuration:

```makefile
make cm55_fatfs_sample_app_defconfig
```

This command will:

* Load the `cm55_fatfs_sample_app_defconfig` file.
* Generate the `.config` file with the configuration options specific to the FATFS sample application, enabling FATFS and SDIO functionalities.
* Prepare the project for the build system.

After running `make cm55_fatfs_sample_app_defconfig`, you can verify the configurations by inspecting the generated `.config` file:

```shell
cat .config
```

This step ensures that necessary features and modules for FATFS, such as SDIO initialization and file system operations, are enabled.

> Note: By default, the application is configured to compile with GCC and set to target the EVB board.
---

### Menuconfig

A GUI-based menuconfig interface is available to modify project settings, which can be useful for fine-tuning FATFS-specific options or verifying configurations.

#### To run menuconfig:

```makefile
make menuconfig
```

This command will:

* Launch an interactive, terminal-based GUI interface.
* Display categorized configuration menus and options.
* Allow you to modify various settings.

    * In the *SRSDK Build Configuration* menu, select your desired Project, Build Type (e.g., Release / Debug), Compiler (e.g., GCC / AC6), and Board (e.g., SR110_EVB).
    * **Crucially for FATFS**, navigate through the menus to ensure that:
        * **FATFS support is enabled.**
        * **SDIO (Secure Digital Input/Output) driver support is enabled.**
        * **SDIO Clock Configuration:** You can set the SDIO clock mode to 25MHz, 50MHz, or 100MHz.

Changes made using menuconfig will update the `.config` file.

> *Make sure to save your changes before exiting the interface, otherwise modifications will be discarded.*

---

### Build Project

After selecting the desired defconfig (and optionally modifying with menuconfig), the corresponding configuration is loaded into the `.config` file. This configuration dictates which features and settings, including FATFS and SDIO, are included in the build.

#### To start the build process:

```makefile
make build
```

> 💡Tip: Running `make` without any arguments will automatically trigger the build.

This command will:

* Generate the configuration header file (`srsdk_config.h`) from the `.config` file.
* Configure CMake using the project’s `CMakeLists.txt` files and the generated configuration, including source files for FATFS and the SDIO driver (like `fatfs_sample_app.c`).
* Use the Ninja build system to compile source files and link them to produce the final executable.

#### Output

The final output is an executable in AXF format if you use the AC6 compiler, or ELF format if you use the GCC compiler.

Output Path:
`out/<project_name>/<build_type>/<project_name>.<extension>` (where extension is `axf` or `elf`)

*Example:*
* If your project is named `cm55_fatfs_sample_app` and you build in debug mode with AC6:
    `out/cm55_fatfs_sample_app/debug/cm55_fatfs_sample_app.axf`
* If your project is named `cm55_fatfs_sample_app` and you build in debug mode with GCC:
    `out/cm55_fatfs_sample_app/debug/cm55_fatfs_sample_app.elf`

### Clean the Build

To clean the build artifacts, including the executable and intermediate build files for the FATFS sample application:

```makefile
make clean
```

---

### Expected Logs

This section provides logs you might observe during the execution of the FATFS sample application, demonstrating successful SD card initialization and file operations.


```
0001398125:[0][INF][SYS ]:System initialization done
0002912772:[0][INF]:Speed getting set to SDR50
0003183726:[0][INF]:Clock speed set to 100Mhz!
0003347726:[0][DBG]:Result of SDIO Init Card = 0
0003411864:[0][INF]:Time for f_mount = 1681 msec
0003411893:[0][INF]:File system already exists, mounted successfully!
0003411920:[0][INF]:Mounting successful after formatting!
0004737359:[0][INF]:Speed getting set to SDR50
0004959726:[0][INF]:Clock speed set to 100Mhz!
0005127726:[0][DBG]:Result of SDIO Init Card = 0
0005198819:[0][INF]:Time for mkdir = 1472 msec
0005198848:[0][INF]:Created directory: mydir
0006471359:[0][INF]:Speed getting set to SDR50
0006721726:[0][INF]:Clock speed set to 100Mhz!
0006841726:[0][DBG]:Result of SDIO Init Card = 0
0006909070:[0][INF]:Created directory: mysubdir
0008117359:[0][INF]:Speed getting set to SDR50
0008364726:[0][INF]:Clock speed set to 100Mhz!
0008527726:[0][DBG]:Result of SDIO Init Card = 0
0008597324:[0][INF]:Cannot create new file
0008655823:[0][INF]:Time for f_open = 1478 msec
0008655852:[0][INF]:Main file opened!
0008656554:[0][INF]:Time for f_write = 0 msec
0008831523:[0][INF]:Main file written. Bytes: 22
0010049359:[0][INF]:Speed getting set to SDR50
0010311726:[0][INF]:Clock speed set to 100Mhz!
0010486726:[0][DBG]:Result of SDIO Init Card = 0
0010556078:[0][INF]:Cannot create new file
0010613981:[0][INF]:Subdir file open completed!
0010680957:[0][INF]:Subdir file written. Bytes: 25
0011892359:[0][INF]:Speed getting set to SDR50
0012151726:[0][INF]:Clock speed set to 100Mhz!
0012318726:[0][DBG]:Result of SDIO Init Card = 0
0012385758:[0][INF]:Existing file
0012386462:[0][INF]:Main file read: Hello from MAIN dir!

0013715359:[0][INF]:Speed getting set to SDR50
0013933726:[0][INF]:Clock speed set to 100Mhz!
0014098726:[0][DBG]:Result of SDIO Init Card = 0
0014178821:[0][INF]:Existing file
0014179525:[0][INF]:Time for f_read = 0 msec
0014179551:[0][INF]:Subdir file read: Hello from SUBDIR file!

0014179608:[0][INF]:List of files in mydir:
0015617359:[0][INF]:Speed getting set to SDR50
0015879726:[0][INF]:Clock speed set to 100Mhz!
0016000726:[0][DBG]:Result of SDIO Init Card = 0
0016070002:[0][INF]:[DIR]  MYSUBDIR
0016070045:[0][INF]:[FILE] MAIN.TXT (22 bytes)
0016070104:[0][INF]:List of files in mysubdir:
0017401359:[0][INF]:Speed getting set to SDR50
0017658726:[0][INF]:Clock speed set to 100Mhz!
0017821726:[0][DBG]:Result of SDIO Init Card = 0
0017890068:[0][INF]:[FILE] SUB_FILE.TXT (25 bytes)
0017890130:[0][INF]:Unmount complete!

0017890154:[0][INF]:FATFS Sample App Completed! 
```
