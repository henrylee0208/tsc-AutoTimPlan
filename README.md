# tsc-taouyan

## setup environmnet
Reference <your_path>\tsc-AutoTimPlan\environment_setup\Compiler_on_Windows_SOP.pptx
setup mingw and cmake

## compiler code

open powershell
1. cd <your_path>\tsc-AutoTimPlan
2. mkdir build && cd build
3. cmake .. -G "MinGW Makefiles"
4. make -j 8

## run exe

.\TSC_AUTOTIMPLAN.exe