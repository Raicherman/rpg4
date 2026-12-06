#include "TerrainMap.h"
#include <stdexcept>

TerrainMap::TerrainMap(int width, int height, std::ostream* log)
    : w_(width), h_(height), log_(log) {
    if (w_ <= 0 || h_ <= 0) throw std::invalid_argument("TerrainMap: bad size");

    templates_.resize(4);
    templates_[0] = std::make_shared<Plains>();
    templates_[1] = std::make_shared<Forest>();
    templates_[2] = std::make_shared<Swamp>();
    templates_[3] = std::make_shared<Mountains>();

    cells_.reserve(static_cast<std::size_t>(w_) * static_cast<std::size_t>(h_));
    for (int i = 0; i < w_ * h_; ++i)
        cells_.push_back(std::make_unique<TerrainProxy>(*templates_[0], log_));
}

void TerrainMap::setTerrain(int x, int y, TerrainType t) {
    if (x < 0 || y < 0 || x >= w_ || y >= h_)
        throw std::out_of_range("TerrainMap::setTerrain");
    cells_[y * w_ + x] = std::make_unique<TerrainProxy>(*templates_[static_cast<int>(t)], log_);
}

void TerrainMap::fill(int x1, int y1, int x2, int y2, TerrainType t) {
    for (int y = y1; y <= y2; ++y)
        for (int x = x1; x <= x2; ++x)
            setTerrain(x, y, t);
}

void TerrainMap::placeObject(int x, int y, std::unique_ptr<NeutralObject> obj) {
    if (!obj) throw std::invalid_argument("placeObject: null");
    if (x < 0 || y < 0 || x >= w_ || y >= h_)
        throw std::out_of_range("placeObject: out of bounds");
    objects_[static_cast<std::size_t>(y * w_ + x)] = std::move(obj);
}

void TerrainMap::render(std::ostream& os) const {
    for (int y = 0; y < h_; ++y) {
        for (int x = 0; x < w_; ++x) {
            const Terrain& t = *cells_[y * w_ + x];
            char c = 'P';
            if (t.name() == "Лес")    c = 'F';
            if (t.name() == "Болото") c = 'S';
            if (t.name() == "Горы")   c = 'M';
            if (objectAt(x, y)) c = 'O';
            os << c << ' ';
        }
        os << '\n';
    }
}