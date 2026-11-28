#include <windows.h>
 
#include "tasks.h"
 
// передача управления ака тьчка входа программы
int main() {
    SetConsoleCP(65001); //UTF-8
    SetConsoleOutputCP(65001);
 
    lab3::RunApplication();
 
    return 0;
}
