#include "GameField.h"
#include "TerrainMap.h"
#include <algorithm>
#include <cstdlib>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <sstream>

GameField::GameField(int width, int height, std::size_t maxUnits)
    : width_(width), height_(height), maxUnits_(maxUnits), terrainMap_(nullptr) {
    if (width <= 0 || height <= 0) throw std::invalid_argument("GameField: bad size");
    units_.reserve(maxUnits);
}

GameField::~GameField() = default;   

GameField::GameField(const GameField& other)
    : width_(other.width_), height_(other.height_), maxUnits_(other.maxUnits_),
    terrainMap_(nullptr) {
    units_.reserve(other.units_.size());
    for (const auto& u : other.units_) units_.push_back(u->clone());
}

GameField& GameField::operator=(const GameField& other) {
    if (this != &other) {
        GameField tmp(other);   
        swap(tmp);
    }
    return *this;
}

GameField::GameField(GameField&& other) noexcept
    : width_(other.width_), height_(other.height_), maxUnits_(other.maxUnits_),
    units_(std::move(other.units_)), terrainMap_(other.terrainMap_) {
    other.units_.clear();
    other.terrainMap_ = nullptr;
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        maxUnits_ = other.maxUnits_;
        units_ = std::move(other.units_);
        terrainMap_ = other.terrainMap_;
        other.units_.clear();
        other.terrainMap_ = nullptr;
    }
    return *this;
}

void GameField::swap(GameField& o) noexcept {
    std::swap(width_, o.width_);
    std::swap(height_, o.height_);
    std::swap(maxUnits_, o.maxUnits_);
    std::swap(terrainMap_, o.terrainMap_);
    units_.swap(o.units_);
}

bool GameField::inBounds(int x, int y) const {
    return x >= 0 && y >= 0 && x < width_ && y < height_;
}

void GameField::addUnit(std::unique_ptr<Unit> unit) {
    if (!unit) throw std::invalid_argument("addUnit: null unit");
    if (!inBounds(unit->getX(), unit->getY())) throw std::out_of_range("addUnit: position out of field");
    if (units_.size() >= maxUnits_) throw std::length_error("addUnit: unit limit reached");
    if (getUnit(unit->getX(), unit->getY())) throw std::invalid_argument("addUnit: cell is occupied");

    unit->setLogger(logger_); 
    units_.push_back(std::move(unit));
}

void GameField::addUnit(const UnitFactory& factory, UnitType type, int x, int y) {
    addUnit(factory.createUnit(type, x, y));
}

bool GameField::removeUnit(int x, int y) {
    auto it = std::find_if(units_.begin(), units_.end(),
        [&](const std::unique_ptr<Unit>& u) { return u->getX() == x && u->getY() == y; });
    if (it == units_.end()) return false;
    units_.erase(it);
    return true;
}

bool GameField::removeUnit(std::size_t index) {
    if (index >= units_.size()) return false;
    units_.erase(units_.begin() + static_cast<std::ptrdiff_t>(index));
    return true;
}

void GameField::clear() { units_.clear(); }

Unit* GameField::getUnit(int x, int y) {
    for (auto& u : units_) if (u->getX() == x && u->getY() == y) return u.get();
    return nullptr;
}

const Unit* GameField::getUnit(int x, int y) const {
    for (const auto& u : units_) if (u->getX() == x && u->getY() == y) return u.get();
    return nullptr;
}

Unit& GameField::getUnit(std::size_t index) {
    if (index >= units_.size()) throw std::out_of_range("getUnit: bad index");
    return *units_[index];
}

const Unit& GameField::getUnit(std::size_t index) const {
    if (index >= units_.size()) throw std::out_of_range("getUnit: bad index");
    return *units_[index];
}

bool GameField::moveUnit(int x, int y, int dx, int dy) {
    Unit* u = getUnit(x, y);
    if (!u) return false;

    int nx = x + dx, ny = y + dy;
    if (!inBounds(nx, ny)) return false;
    if (getUnit(nx, ny)) return false;                 

    int speed = u->getSpeed();
    if (terrainMap_) {
        const Terrain& t = terrainMap_->terrainAt(nx, ny);
        if (!t.isPassable(u->getCategory())) return false;
        double m = t.speedMultiplier(u->getCategory());
        speed = std::max(1, static_cast<int>(speed * m));
    }
    if (std::abs(dx) > speed || std::abs(dy) > speed) return false;

    u->setPosition(nx, ny); 

    if (logger_) {
        std::ostringstream oss;
        oss << *u << " moved to (" << nx << "," << ny << ")";
        logger_->log(LogEvent(LogLevel::INFO, "UNIT", oss.str()));
    }

    return true;
}

int GameField::attackUnit(int x1, int y1, int x2, int y2) {
    Unit* a = getUnit(x1, y1);
    Unit* b = getUnit(x2, y2);
    if (!a || !b) return 0;
    int bonus = 0;
    if (terrainMap_) {
        bonus = terrainMap_->terrainAt(x2, y2).defenseBonus(b->getCategory());
    }
    return a->attackUnit(*b, bonus);
}

GameField::iterator GameField::erase(iterator pos) {
    return iterator(units_.erase(pos.base()));
}

void GameField::render(std::ostream& os) const {
    std::size_t w = static_cast<std::size_t>(width_) + 2;
    std::size_t h = static_cast<std::size_t>(height_) + 2;

    std::vector<std::string> grid(h, std::string(w, ' '));

    for (std::size_t x = 0; x < w; ++x) { grid[0][x] = 'X'; grid[h - 1][x] = 'X'; }
    for (std::size_t y = 0; y < h; ++y) { grid[y][0] = 'X'; grid[y][w - 1] = 'X'; }

    for (const auto& u : units_) {
        grid[static_cast<std::size_t>(u->getY()) + 1][static_cast<std::size_t>(u->getX()) + 1] = u->getSymbol();
    }

    for (const auto& row : grid) {
        for (char c : row) os << c << ' ';
        os << '\n';
    }
}

std::ostream& operator<<(std::ostream& os, const GameField& f) {
    f.render(os);
    return os;
}