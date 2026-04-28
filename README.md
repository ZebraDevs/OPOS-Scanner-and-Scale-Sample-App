# OPOS DRIVER FOR SCANNER AND SCALE SAMPLE APPS FOR WINDOWS

## Build Environment 
1. Microsoft Visual Studio 2019.
2. Install Zebra Barcode Scanner SDK for Windows. (OPOS driver for the scanner, scale, and CoreScanner Driver for Windows will be installed from this package)

## Build Instructions

1. Open Visual Studio 2019 (Run as administrator).
2. Go to `File -> Open -> Project/Solution`.
3. Select the VC++ project file that needs to be built.
   - **Scanner Sample Application**: Navigate to the `<RootDir>\OPOS-Scanner-and-Scale-Sample-App\SampleApp_OPOS_Scanner` folder. Select the file `ScannerSDK_SampleApp_OPOS_Scanner.vcxproj`.   
   - **Scale Sample Application**: Navigate to the `<RootDir>\OPOS-Scanner-and-Scale-Sample-App\SampleApp_OPOS_Scale` folder. Select the file `ScannerSDK_SampleApp_OPOS_Scale.vcxproj`.
4. Select the solution configuration and platform as required.
   - There are two solution configurations:
     - **Release**: Creates standard release binaries for the selected platform. These binaries can be used as the final build.
     - **Debug**: Creates standard debug binaries for the selected platform. These are to be used only in the development environment.
   - There are two solution platforms:
     - **Win32**: Creates binaries for use on 32-bit platforms.
     - **x64**: Creates binaries for use on 64-bit platforms.
5. Right-click on the solution and click `Build Solution`.
   - **Scanner**: Build the `ScannerSDK_SampleApp_OPOS_Scanner`.
   - **Scale**: Build the `ScannerSDK_SampleApp_OPOS_Scale`.
6. Output binaries will be available under the `bin` folder at the repository root, organised by configuration and platform:
   ```
   bin\
   ├── Debug\
   │   ├── Win32\
   │   └── x64\
   └── Release\
       ├── Win32\
       └── x64\
   ```
   Intermediate build files (object files, precompiled headers, etc.) are written to the `obj` folder using the same layout:
   ```
   obj\
   ├── Debug\
   │   ├── Win32\
   │   └── x64\
   └── Release\
       ├── Win32\
       └── x64\
   ```

## Documentation
For more information about the OPOS Driver for Scanner and Scale, go to [https://techdocs.zebra.com/dcs/scanners/opos-windows/about/](https://techdocs.zebra.com/dcs/scanners/opos-windows/about/) or visit the [forums](https://developer.zebra.com/community/technologies/advanced-data-capture).

## License
[MIT](LICENSE.txt)
