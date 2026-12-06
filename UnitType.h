#pragma once
#include <string>

enum class UnitType {
    Swordsman, Spearman,
    LightArcher, HeavyArcher,
    Cataphract, HorseArcher
};

enum class UnitCategory { Infantry, Archer, Cavalry };

inline std::string toString(UnitType t) {
    switch (t) {
    case UnitType::Swordsman:   return "Swordsman";
    case UnitType::Spearman:    return "Spearman";
    case UnitType::LightArcher: return "LightArcher";
    case UnitType::HeavyArcher: return "HeavyArcher";
    case UnitType::Cataphract:  return "Cataphract";
    case UnitType::HorseArcher: return "HorseArcher";
    }
    return "Unknown";
}

inline UnitCategory categoryOf(UnitType t) {
    switch (t) {
    case UnitType::Swordsman:
    case UnitType::Spearman:    return UnitCategory::Infantry;
    case UnitType::LightArcher:
    case UnitType::HeavyArcher: return UnitCategory::Archer;
    case UnitType::Cataphract:
    case UnitType::HorseArcher: return UnitCategory::Cavalry;
    }
    return UnitCategory::Infantry;
}

inline std::string catName(UnitCategory c) {
    switch (c) {
    case UnitCategory::Infantry: return "Пехота";
    case UnitCategory::Archer:   return "Лучник";
    case UnitCategory::Cavalry:  return "Конница";
    }
    return "?";
}