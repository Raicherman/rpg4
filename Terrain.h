#pragma once
#include <ostream>
#include <string>
#include "UnitType.h"

class Terrain {
public:
    virtual ~Terrain() = default;
    virtual std::string name() const = 0;
    virtual bool        isPassable(UnitCategory c) const = 0;
    virtual double      speedMultiplier(UnitCategory c) const = 0;
    virtual int         defenseBonus(UnitCategory c) const = 0;
};

class Plains : public Terrain {
public:
    std::string name() const override { return "Равнина"; }
    bool   isPassable(UnitCategory) const override { return true; }
    double speedMultiplier(UnitCategory) const override { return 1.0; }   // нейтральный = 1
    int    defenseBonus(UnitCategory) const override { return 0; }
};

class Forest : public Terrain {
public:
    std::string name() const override { return "Лес"; }
    bool   isPassable(UnitCategory c) const override { return c != UnitCategory::Cavalry; }
    double speedMultiplier(UnitCategory) const override { return 0.5; }
    int    defenseBonus(UnitCategory) const override { return 2; }
};

class Swamp : public Terrain {
public:
    std::string name() const override { return "Болото"; }
    bool   isPassable(UnitCategory) const override { return true; }
    double speedMultiplier(UnitCategory) const override { return 0.5; }
    int    defenseBonus(UnitCategory) const override { return 0; }
};

class Mountains : public Terrain {
public:
    std::string name() const override { return "Горы"; }
    bool   isPassable(UnitCategory c) const override { return c == UnitCategory::Archer; }
    double speedMultiplier(UnitCategory) const override { return 0.5; }
    int    defenseBonus(UnitCategory) const override { return 3; }
};


class TerrainProxy : public Terrain {
public:
    TerrainProxy(const Terrain& inner, std::ostream* log = nullptr)
        : inner_(inner), log_(log) {
    }

    std::string name() const override { return inner_.name(); }

    bool isPassable(UnitCategory c) const override {
        bool v = inner_.isPassable(c);
        if (log_) *log_ << "[proxy] " << inner_.name() << " проходимость("
            << catName(c) << ")=" << v << "\n";
        return v;
    }
    double speedMultiplier(UnitCategory c) const override {
        double v = inner_.speedMultiplier(c);
        if (log_) *log_ << "[proxy] " << inner_.name() << " скорость("
            << catName(c) << ")=" << v << "\n";
        return v;
    }
    int defenseBonus(UnitCategory c) const override {
        int v = inner_.defenseBonus(c);
        if (log_) *log_ << "[proxy] " << inner_.name() << " защита("
            << catName(c) << ")=" << v << "\n";
        return v;
    }

private:
    const Terrain& inner_;
    std::ostream* log_;
};
