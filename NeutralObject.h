#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <unordered_set>
#include "Unit.h"
#include "Base.h"      


class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Unit& u) = 0;
    virtual std::string name() const = 0;
};

class ResourceGainStrategy : public IInteractionStrategy {
public:
    explicit ResourceGainStrategy(int v) : v_(v) {}
    void apply(Unit& u) override {
        if (auto* b = u.getOwner()) b->addResources(v_);
    }
    std::string name() const override { return "ResourceGain+" + std::to_string(v_); }
private:
    int v_;
};

class TrapDamageStrategy : public IInteractionStrategy {
public:
    explicit TrapDamageStrategy(int v) : v_(v) {}
    void apply(Unit& u) override { u.takeDamage(v_); }
    std::string name() const override { return "TrapDamage-" + std::to_string(v_); }
private:
    int v_;
};

class HealStrategy : public IInteractionStrategy {
public:
    explicit HealStrategy(int v) : v_(v) {}
    void apply(Unit& u) override { u.getHealth().increase(v_); }
    std::string name() const override { return "Heal+" + std::to_string(v_); }
private:
    int v_;
};

class AttackBuffStrategy : public IInteractionStrategy {
public:
    explicit AttackBuffStrategy(int v) : v_(v) {}
    void apply(Unit& u) override { u.buffAttack(v_); }
    std::string name() const override { return "AtkBuff+" + std::to_string(v_); }
private:
    int v_;
};

class ArmorBuffStrategy : public IInteractionStrategy {
public:
    explicit ArmorBuffStrategy(int v) : v_(v) {}
    void apply(Unit& u) override { u.buffArmor(v_); }
    std::string name() const override { return "ArmBuff+" + std::to_string(v_); }
private:
    int v_;
};

class SpeedBuffStrategy : public IInteractionStrategy {
public:
    explicit SpeedBuffStrategy(int v) : v_(v) {}
    void apply(Unit& u) override { u.buffSpeed(v_); }
    std::string name() const override { return "SpdBuff+" + std::to_string(v_); }
private:
    int v_;
};


     



class NeutralObject {
public:
    explicit NeutralObject(std::unique_ptr<IInteractionStrategy> s)
        : strategy_(std::move(s)) {
    }
    virtual ~NeutralObject() = default;

    virtual std::string name() const = 0;
    virtual void interact(Unit& u) {
        if (strategy_) {
            strategy_->apply(u);
            if (auto logger = u.getLogger()) {
                logger->log(LogEvent(LogLevel::INFO, "ENV",
                    "Unit " + std::to_string(u.getId()) + " interacted with " + name()));
            }
        }
    }
    void setStrategy(std::unique_ptr<IInteractionStrategy> s) { strategy_ = std::move(s); }

protected:
    std::unique_ptr<IInteractionStrategy> strategy_;
};



inline std::ostream& operator<<(std::ostream& os, const NeutralObject& obj) {
    os << "NeutralObject(" << obj.name() << ")";
    return os;
}

class TreasureChest : public NeutralObject {
public:
    TreasureChest() : NeutralObject(std::make_unique<ResourceGainStrategy>(50)) {}
    std::string name() const override { return "TreasureChest"; }
    void interact(Unit& u) override {
        if (used_) {
            std::cout << "  [Сундук] уже пуст\n";
            return;
        }
        used_ = true;
        std::cout << "  [Сундук] сбор ресурсов для юнита " << u.getId() << "\n";
        NeutralObject::interact(u);
    }
private:
    bool used_ = false;
};

class Trap : public NeutralObject {
public:
    Trap() : NeutralObject(std::make_unique<TrapDamageStrategy>(20)) {}
    std::string name() const override { return "Trap"; }
    void interact(Unit& u) override {
        if (hit_.count(u.getId())) {
            std::cout << "  [Ловушка] уже сработала для этого юнита\n";
            return;
        }
        hit_.insert(u.getId());
        std::cout << "  [Ловушка] срабатывает на юнита " << u.getId() << "\n";
        NeutralObject::interact(u);
    }
private:
    std::unordered_set<int> hit_;
};

class EnergySource : public NeutralObject {
public:
    EnergySource() : NeutralObject(std::make_unique<HealStrategy>(25)) {}
    std::string name() const override { return "EnergySource"; }
};

class Altar : public NeutralObject {
public:
    Altar() : NeutralObject(std::make_unique<AttackBuffStrategy>(0)) {}

    std::string name() const override { return "Altar"; }

    void interact(Unit& u) override {
        std::cout << "  [Алтарь] выбор стратегии для " << catName(u.getCategory()) << "\n";
        setStrategy(strategyFor(u.getCategory()));
        NeutralObject::interact(u);
    }

private:
    static std::unique_ptr<IInteractionStrategy> strategyFor(UnitCategory c) {
        switch (c) {
        case UnitCategory::Infantry: return std::make_unique<AttackBuffStrategy>(5);
        case UnitCategory::Archer:   return std::make_unique<ArmorBuffStrategy>(3);
        case UnitCategory::Cavalry:  return std::make_unique<SpeedBuffStrategy>(1);
        }
        return std::make_unique<AttackBuffStrategy>(1);
    }
};