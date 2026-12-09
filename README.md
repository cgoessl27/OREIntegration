
<!-- start markdown preview in VS Code with Ctrl-Shift-V -->

# OREIntegration (work in progress)
*This repository contains a lightweight Excel, VBA, Python and R integration of ORE for Windows in form of a Visual Studio solution as well as a CMake project for gcc.*

## Source Code and Binaries
The repository contains the source code to build binaries for an Excel Addin as well as Python and R Packages. It provides a compiled Excel Addin binary as well, built on ORE version 1.8.17 and the corresponding QuantLib tag. Python and R binaries are not maintained in the repository at the moment.

## Disclaimer
This code is work in progress and supposed to show a generic approach rather than being a finished solution. Rigorous testing, error handling etc. still need to be done. 


## Prerequisites 
To build the binaries from source code, please make sure the following prerequisites are fulfilled:
- Visual Studio installation or/and MSYS2 installation with UCRT64 shell and gcc
- Python installation
- R and RTools including Rcpp
- compiled Boost libraries (including Python) using options 
  - for Visual Studio: `build-type=complete toolset=msvc define=BOOST_USE_WINAPI_VERSION=0x0A00`
  - for gcc: `layout=system release toolset=gcc cxxflags="-O3 -fPIC -ftls-model=global-dynamic" cflags="-O3 -fPIC -ftls-model=global-dynamic" define=BOOST_USE_WINAPI_VERSION=0x0A00 link=static` 	    
  - make sure that  MSYS2 uses the standard  Python installation on Windows and not the one distributed with MSYS2, otherwise the .pyd addin will need some UCRT64 libraries; use a boost-user-config.jam if necessary
- apply the included patches to ORE 1.8.17 and QuantLib
- set the include paths to the library binaries of the above and the Python and R distributions, especially in the Visual Studio projects and [CMakeLists.txt](CMakeLists.txt) 


### Compile via Visual Studio (Excel Addin and Python)
- build Boost libraries with Visual Studio as described above 
- compile all ORE components OREAnalytics, OREData, QuantExt and QuantLib for ore.exe with setting `windows-msvc-x64-***` 
- open and compile the OREIntegration solution 

### Compile with gcc in MSYS2 (Excel Addin and Python)
- build Boost libraries with gcc in a UCRT64 shell under MSYS2 as described above 
- compile all ORE components OREAnalytics, OREData, QuantExt and QuantLib in a build folder with `cmake -Wno-dev --preset ucrt64 ..` and `cmake --build . --config Release`
- build the OREIntegration binaries accordingly with `cmake ..` and `ninja -j8`


<br><br>

## Usage
The examples assume that you have example folders set up with the necessary ORE files. ORE.xml and all the other input files in an example folder on the same level as OREIntegration:
- ..\Examples\2026....
- ..\Examples\General 
### Excel Addin
- Switch Excel's calculation option to manual. 
- Open one of the example Excel sheets.
- If you built the binaries yourself, either drag and drop the xll file directly into Excel or use the provided Addin ORE.xlam and register your xll version via the ORE menu or right-click and 'OREIntegration General'.
- If you just test the provided precompiled xll, then just drag and drop the xll file directly into Excel. 
- In OREIntegration.xlsm, go to the sheet 'ORE' and press `Shift+F9` to recalulate that sheet. Cell `F15` will tell you whether it worked.
- Go through each of the subsequent sheets and press `Shift+F9` to recalulate.
- In OREIntegrationIM.xlsm, go to the 'Config' sheet and start to recalculate the sheets. If the counters increase when repeatedly pressing `Shift+F9`, it works.

### Python
Include the compiled library OREPython.pyd as follows
```shell
>>> import OREPython as orep
>>> orep.Greet()
'Hi, this is OREPython!'
```

### R
There are two ways to run ORER.dll, both use the common Rcpp interface. The first is by directly calling it via
```
> library(Rcpp)
> dyn.load("ORER.dll")
> .Call("_ORER_OI_Function_R", "INIT_ORE", list(DUMMY = ""))
[1] "ORE initialised!"
> .Call("_ORER_OI_Function_R", "RUN_ORE", list(HANDLE = "ORE_HANDLE", ORE_XML = "C:/Library/ORE/Examples/20260930/Input/ORE.xml"))
Loading inputs                                    OK
...
Writing cubes...                                  OK
run time: 0.164213 sec
ORE done.
[1] "RUN@12:16:22 in 0.211602s"
```
The second route builds an R package using Rcpp. Create a new Rcpp project named `ORER`. Copy the file [RInterface.min.cpp](RInterface.min.cpp) into the `ORER/src` folder and rename it to [RInterface.cpp](). Delete [rcpp_hello_world.cpp]() and build the project. Once built and installed, replace in your R package directory the `ORER` package binary `ORER.dll` in libs with the one you compiled. 
```
> library(ORER)
> OI_Function_R("INIT_ORE", list(DUMMY=""))
[1] "ORE initialised!"
```

<br><br>


## Common Complications
- For all three binaries it is essential that all components are compiled with the same settings and linked against the same libraries. Otherwise you will receive the typical error messages, that the file is not recognized, the file format does not fit the content, or that components can't be found.
- Calculation in Excel is on automatic: all the OREI cells show errors or `#`.
