#pragma once
#include <cstddef>
#include <iosfwd>
#include <memory>
#include <vector>
#include "Unit.h"
#include "UnitFactory.h"
#include "GameFieldIterator.h"

class TerrainMap;

class GameField {
public:
    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = logger; }
    std::shared_ptr<ILogger> getLogger() const { return logger_; }
    using iterator = GameFieldIterator;
    using const_iterator = ConstGameFieldIterator;

    GameField(int width, int height, std::size_t maxUnits);

    ~GameField();
    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    void addUnit(std::unique_ptr<Unit> unit);
    void addUnit(const UnitFactory& factory, UnitType type, int x, int y);
    bool removeUnit(int x, int y);
    bool removeUnit(std::size_t index);
    void clear();

    Unit* getUnit(int x, int y);
    const Unit* getUnit(int x, int y) const;
    Unit& getUnit(std::size_t index);
    const Unit& getUnit(std::size_t index) const;

    bool inBounds(int x, int y) const;                 // был private — стал public

    void setTerrainMap(const TerrainMap* m) { terrainMap_ = m; }

    bool moveUnit(int x, int y, int dx, int dy);       // теперь учитывает ландшафт
    int  attackUnit(int x1, int y1, int x2, int y2);   // бонус защиты от клетки цели

    std::size_t size() const { return units_.size(); }
    bool empty() const { return units_.empty(); }
    std::size_t maxUnits() const { return maxUnits_; }
    int width()  const { return width_; }
    int height() const { return height_; }

    iterator begin() { return iterator(units_.begin()); }
    iterator end() { return iterator(units_.end()); }
    const_iterator begin() const { return const_iterator(units_.begin()); }
    const_iterator end()   const { return const_iterator(units_.end()); }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend()   const { return end(); }

    iterator erase(iterator pos);
    void render(std::ostream& os) const;

private:
    void swap(GameField& other) noexcept;
    std::shared_ptr<ILogger> logger_;
    int width_, height_;
    std::size_t maxUnits_;
    std::vector<std::unique_ptr<Unit>> units_;
    const TerrainMap* terrainMap_ = nullptr;
};

std::ostream& operator<<(std::ostream& os, const GameField& f);