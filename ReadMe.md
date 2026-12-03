# Building
cmake and git are assumed to be installed already.

## To build in windows
* Install [MinGW](https://www.mingw-w64.org/)
* vscode with the recommended extensions

```
pacman -S mingw-w64-x86_64-gtest
code .
```
use ctrl-B

## To build in linux

```
sudo apt-get install libgtest-dev libgmock-dev
mkdir build
cmake -S . -B build
cmake --build build
```

## Pretty printing 
Pretty printers for gdb for Logic types are included in prettyprint.py. These are loaded with a setupCommands when debugging the console or test mate tests from vscode.