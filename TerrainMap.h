#pragma once
#include <memory>
#include <ostream>
#include <unordered_map>
#include <vector>
#include "Terrain.h"
#include "NeutralObject.h"

enum class TerrainType { Plains = 0, Forest = 1, Swamp = 2, Mountains = 3 };

class TerrainMap {
public:
    TerrainMap(int width, int height, std::ostream* log = nullptr);

    void setTerrain(int x, int y, TerrainType t);
    void fill(int x1, int y1, int x2, int y2, TerrainType t);

    const Terrain& terrainAt(int x, int y) const { return *cells_[y * w_ + x]; }

    void placeObject(int x, int y, std::unique_ptr<NeutralObject> obj);
    NeutralObject* objectAt(int x, int y) const {
        auto it = objects_.find(y * w_ + x);
        return it == objects_.end() ? nullptr : it->second.get();
    }

    int width()  const { return w_; }
    int height() const { return h_; }

    void render(std::ostream& os) const;

private:
    int w_, h_;
    std::ostream* log_;
    std::vector<std::shared_ptr<Terrain>>       templates_;
    std::vector<std::unique_ptr<TerrainProxy>>  cells_;
    std::unordered_map<int, std::unique_ptr<NeutralObject>> objects_;
};
