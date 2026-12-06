#pragma once
#include "GameField.h"
#include "Base.h"
#include "TerrainMap.h"
#include "Building.h"
#include "InfantryFactory.h"
#include "ArcherFactory.h"
#include "CavalryFactory.h"
#include "ILogger.h"
#include <vector>
#include <map>
#include <string>

class GameMediator {
public:
    GameMediator(GameField& f, Base& b, TerrainMap& m);
    void setLogger(std::shared_ptr<ILogger> logger);

    std::string createUnit(const std::string& type, int x, int y);
    std::string moveUnit(int id, int x, int y);
    std::string attack(int id1, int id2);
    std::string collect(int id);
    std::string heal(int id);
    std::string build(const std::string& type, int x, int y);
    std::string research(const std::string& name);
    std::string distribute(int amount, int buildingId);
    std::string produce(int buildingId, const std::string& unitType);
    std::string getStats();

private:
    GameField& field_;
    Base& base_;
    TerrainMap& map_;
    std::vector<Building> buildings_;
    std::map<std::string, int> research_;
    int nextBuildingId_ = 1;
    std::shared_ptr<ILogger> logger_;

    InfantryFactory inf_;
    ArcherFactory arc_;
    CavalryFactory cav_;
};