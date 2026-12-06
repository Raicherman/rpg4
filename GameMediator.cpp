#include "GameMediator.h"
#include <sstream>
#include <iostream>

GameMediator::GameMediator(GameField& f, Base& b, TerrainMap& m)
    : field_(f), base_(b), map_(m) {
}

void GameMediator::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = logger;
    base_.setLogger(logger_);
    field_.setLogger(logger_);
}

std::string GameMediator::createUnit(const std::string& type, int x, int y) {
    try {
        UnitType ut;
        const UnitFactory* factory = nullptr;
        if (type == "Swordsman") { ut = UnitType::Swordsman; factory = &inf_; }
        else if (type == "Spearman") { ut = UnitType::Spearman; factory = &inf_; }
        else if (type == "LightArcher") { ut = UnitType::LightArcher; factory = &arc_; }
        else if (type == "HeavyArcher") { ut = UnitType::HeavyArcher; factory = &arc_; }
        else if (type == "Cataphract") { ut = UnitType::Cataphract; factory = &cav_; }
        else if (type == "HorseArcher") { ut = UnitType::HorseArcher; factory = &cav_; }
        else return "Ошибка: неизвестный тип юнита.";

        Unit* u = base_.createUnit(*factory, ut, x, y);
        return "Успех: юнит " + type + " создан с ID=" + std::to_string(u->getId());
    }
    catch (const std::exception& e) {
        return std::string("Ошибка: ") + e.what();
    }
}

std::string GameMediator::moveUnit(int id, int x, int y) {
    Unit* u = base_.getUnit(id);
    if (!u) return "Ошибка: юнит с таким ID не найден.";

    int dx = x - u->getX();
    int dy = y - u->getY();
    if (field_.moveUnit(u->getX(), u->getY(), dx, dy)) {
        return "Успех: юнит перемещен на " + std::to_string(x) + "," + std::to_string(y);
    }
    return "Ошибка: невозможно переместиться (ландшафт/занято/скорость).";
}

std::string GameMediator::attack(int id1, int id2) {
    Unit* a = base_.getUnit(id1);
    Unit* b = base_.getUnit(id2);
    if (!a || !b) return "Ошибка: один из юнитов не найден.";

    int dmg = field_.attackUnit(a->getX(), a->getY(), b->getX(), b->getY());
    std::string res = "Успех: нанесено " + std::to_string(dmg) + " урона. У цели " + std::to_string(b->getHealth().value()) + " HP.";
    if (!b->isAlive()) res += " Цель уничтожена.";
    return res;
}

std::string GameMediator::collect(int id) {
    Unit* u = base_.getUnit(id);
    if (!u) return "Ошибка: юнит не найден.";
    NeutralObject* obj = map_.objectAt(u->getX(), u->getY());
    if (!obj) return "Ошибка: на клетке нет объекта.";
    obj->interact(*u);
    return "Успех: взаимодействие с объектом завершено.";
}

std::string GameMediator::heal(int id) {
    Unit* u = base_.getUnit(id);
    if (!u) return "Ошибка: юнит не найден.";
    NeutralObject* obj = map_.objectAt(u->getX(), u->getY());
    if (!obj) {
        u->getHealth().increase(20);
        return "Успех: юнит восстановил 20 HP.";
    }
    obj->interact(*u);
    return "Успех: взаимодействие с объектом восстановления завершено.";
}

std::string GameMediator::build(const std::string& type, int x, int y) {
    int cost = 50;
    if (base_.resources() < cost) return "Ошибка: недостаточно ресурсов (нужно 50).";
    if (!field_.inBounds(x, y)) return "Ошибка: координаты вне поля.";
    if (field_.getUnit(x, y)) return "Ошибка: клетка занята юнитом.";
    for (const auto& b : buildings_) if (b.x == x && b.y == y) return "Ошибка: клетка занята зданием.";

    base_.addResources(-cost);
    int id = nextBuildingId_++;
    buildings_.emplace_back(id, type, x, y);

    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "BASE",
            "Building " + type + " started at (" + std::to_string(x) + "," + std::to_string(y) + ")"));
    }
    return "Успех: построено здание " + type + " с ID=" + std::to_string(id);
}

std::string GameMediator::research(const std::string& name) {
    int cost = 30;
    if (base_.resources() < cost) return "Ошибка: недостаточно ресурсов (нужно 30).";
    base_.addResources(-cost);
    research_[name]++;

    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "BASE",
            "Research '" + name + "' upgraded to level " + std::to_string(research_[name])));
    }
    return "Успех: исследование " + name + " улучшено до уровня " + std::to_string(research_[name]);
}

std::string GameMediator::distribute(int amount, int buildingId) {
    if (base_.resources() < amount) return "Ошибка: недостаточно ресурсов на базе.";
    for (auto& b : buildings_) {
        if (b.id == buildingId) {
            base_.addResources(-amount);
            b.resources += amount;
            return "Успех: передано " + std::to_string(amount) + " ресурсов зданию " + b.type;
        }
    }
    return "Ошибка: здание не найдено.";
}

std::string GameMediator::produce(int buildingId, const std::string& unitType) {
    for (auto& b : buildings_) {
        if (b.id == buildingId) {
            if (b.resources < 20) return "Ошибка: у здания недостаточно ресурсов (нужно 20).";

            for (int dx = -1; dx <= 1; ++dx) {
                for (int dy = -1; dy <= 1; ++dy) {
                    int nx = b.x + dx, ny = b.y + dy;
                    if (field_.inBounds(nx, ny) && !field_.getUnit(nx, ny)) {
                        std::string res = createUnit(unitType, nx, ny);
                        if (res.find("Успех") != std::string::npos) {
                            b.resources -= 20;
                            return res + " (создан рядом со зданием)";
                        }
                    }
                }
            }
            return "Ошибка: нет свободного места вокруг здания.";
        }
    }
    return "Ошибка: здание не найдено.";
}

std::string GameMediator::getStats() {
    std::ostringstream oss;
    oss << "--- СТАТИСТИКА ---\n";
    oss << "Ресурсы базы: " << base_.resources() << "\n";
    oss << "Юниты (" << base_.unitCount() << "/" << base_.maxUnits() << "):\n";
    for (const auto& u : field_) {
        oss << "  " << u.getSymbol() << " ID=" << u.getId() << " HP=" << u.getHealth().value() << "\n";
    }
    oss << "Здания:\n";
    if (buildings_.empty()) oss << "  нет\n";
    for (const auto& b : buildings_) {
        oss << "  ID=" << b.id << " " << b.type << " (" << b.x << "," << b.y << ") Ресурсы: " << b.resources << "\n";
    }
    oss << "Исследования:\n";
    if (research_.empty()) oss << "  нет\n";
    for (const auto& pair : research_) {
        oss << "  " << pair.first << ": уровень " << pair.second << "\n";
    }
    return oss.str();
}