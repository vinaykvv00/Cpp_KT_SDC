#include <iostream>
using namespace std;

int main() {
    cout << "Hello, World!" << endl;
    return 0;
}

// ---------------------------------Diagram_1-------------------------------------------------
// [Source code] -> Compiler ---> [object code]
// [Source code] -> Compiler ---> [object code] -> Linker ---> [executable] --> Loader ---> 
//                                                             [running executable program in Memory]
// [Source code] -> Compiler ---> [object code]
//                                [Library file] -|
// -------------------------------------------------------------------------------------------


//---------------------------------Diagram_2--------------------------------------------------
    //  Editor(ide) (writer source code)
    //    |   (.cpp, .h) 
    //  PreProcessor 
    //    |          (*.i) Include files, replaced symbols
    //  Compiler
    //    |         (*.s) Assembly code
    //  Assembler
    //    |         (*.o) Object code
    //  Linker      <----------------------  [ StaticLibrary file] (*.lib, *.a)
    //    |         
    //    |         [executable] Executable code  .exe
    //    |
    //  Loader      <-----------------------  [Dynamic Library file] (*.dll, *.so)
    //    |         [running executable program in Memory]
    //    |
    // Operating system
// -------------------------------------------------------------------------------------------