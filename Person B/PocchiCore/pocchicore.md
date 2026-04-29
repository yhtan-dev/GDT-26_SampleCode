# PocchiCore C++ Summary
### Link
- https://github.com/yhtan-dev/PocchiCore

### C++ Features and version
- **Version:** ISO C++23 Standard
- **External** libraries used: `glaze`, `magic_enum`

### Visual Studio Setup
```
PocchiCore/
  PocchiCore.sln
  include/ 
  Common/
  Compiler/
  PocchiCore/
  VirtualMachine/
  RuntimeExecutable/
  OutputLibs/
```
External libraries: `include/`. This project uses glaze for reflection and magic_enum for enum<->string utilities.

Common headers and classes: `Common/` is a project. Contains the debugger and headerfiles for shared structs.

Projects: `Compiler/`, `PocchiCore/`, `VirtualMachine/`. Compiler and VirtualMachine are self explanatory; PocchiCore is the language server.

Outputs: `RuntimeExecutable/` is the directory for the final PocchiCore.exe language server and VirtualMachine.exe runtime. `OutputLibs/` is an intermediary build folder to store the Common, Compiler, and VirtualMachine static library. They are used by the language server executable.