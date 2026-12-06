#pragma once
#include <memory>
#include <algorithm>
#include <iostream>
#include "Health.h"
#include "Armor.h"
#include "Attack.h"
#include "UnitType.h"
#include "UnitEvent.h"
#include "ILogger.h"

class Base;

class Unit : public IObservable {
public:
    Unit(const Health& health, const Armor& armor, const Attack& attack,
        int x, int y, int speed, int range);
    Unit(const Unit& other);
    Unit& operator=(const Unit&) = delete;
    ~Unit() override;

    virtual std::unique_ptr<Unit> clone() const = 0;
    virtual UnitType getType() const = 0;
    virtual char     getSymbol() const = 0;

    int getId() const { return id_; }
    UnitCategory getCategory() const { return categoryOf(getType()); }

    Base* getOwner() const { return owner_; }
    void  setOwner(Base* b) { owner_ = b; }
    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = logger; }
    std::shared_ptr<ILogger> getLogger() const { return logger_; }

    int getX() const { return x_; }
    int getY() const { return y_; }
    int getSpeed() const { return speed_; }
    int getRange() const { return range_; }

    Health& getHealth() { return health_; }
    const Health& getHealth() const { return health_; }
    const Armor& getArmor()  const { return armor_; }
    const Attack& getAttack() const { return attack_; }

    int effectiveAttack() const { return attack_.value() + attackBonus_; }
    int effectiveArmor()  const { return armor_.value() + armorBonus_; }
    int effectiveSpeed()  const { return std::max(1, speed_ + speedBonus_); }

    bool isAlive() const { return !health_.isZero(); }
    void setPosition(int x, int y) { x_ = x; y_ = y; }

    bool move(int dx, int dy, int fieldWidth, int fieldHeight);
    int attackUnit(Unit& target, int bonusArmorFromTerrain = 0) const;
    int takeDamage(int rawDamage);

    void buffAttack(int v) { attackBonus_ += v; }
    void buffArmor(int v) { armorBonus_ += v; }
    void buffSpeed(int v) { speedBonus_ += v; }

    void emitCreated();

    friend std::ostream& operator<<(std::ostream& os, const Unit& unit);

private:
    void emitDamaged(int dmg);
    void emitDied();
    static int nextId();

    int id_;
    Health health_;
    Armor  armor_;
    Attack attack_;
    int x_, y_;
    int speed_, range_;
    int attackBonus_ = 0;
    int armorBonus_ = 0;
    int speedBonus_ = 0;
    bool deathNotified_ = false;
    Base* owner_ = nullptr;
    std::shared_ptr<ILogger> logger_ = nullptr;
};