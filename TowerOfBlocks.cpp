#include <iostream>
#include "Tower.h"


using namespace std;
/// Funkce main
/// 
/// Popis jednotlivych radku:
/// Vytvoreni instance "tower" tridy "Tower" a zavolani konstruktoru teto tridy.
/// Volani metody Solution() instance tower 
/// Volani metody PrintAnswer() instance tower 

int main(int argc, char* argv[])
{
    
    Tower tower = Tower(argv[1]);
    tower.Solution();
    tower.PrintAnswer();

    return 0;
}


