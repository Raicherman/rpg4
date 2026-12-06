#include <iostream>
#include <string>
#include <locale>   
#include "GameField.h"
#include "TerrainMap.h"
#include "Base.h"
#include "GameFacade.h"
#include "LoggingProxy.h"
#include "NeutralObject.h"

#ifdef _WIN32
#  define NOMINMAX
#  define WIN32_LEAN_AND_MEAN
#  include <windows.h>
#endif

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "=== MMO RPG Console (Lab 4) ===\n";
    std::cout << "Введите help для списка команд.\n";
    std::cout << "> ";

    
    GameField field(10, 10, 20);
    TerrainMap map(10, 10, nullptr);
    field.setTerrainMap(&map);
    map.fill(0, 0, 2, 2, TerrainType::Forest);
    map.placeObject(2, 1, std::make_unique<TreasureChest>());
    Base base(1, Health(1000), 10, 5, 1000, field, &map);

    
    GameFacade facade(field, base, map);

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "exit") {
            break;
        }
        facade.processInput(line);
        std::cout << "> ";
    }

    return 0;
}