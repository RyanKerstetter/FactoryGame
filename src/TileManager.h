#pragma once
#include <array>
#include <stdio.h>
#include "Tile.h"
#include "utils/Bitmap.h"
#include <unordered_set>
#include <unordered_map>
#include <functional>
#include "utils/Registry.h"

struct ChunkCoordinate {
    int x,y;
};

ChunkCoordinate ChunkCoordFromPosition(int globalX, int globalY);

namespace std {
    template<> struct hash<ChunkCoordinate> {
        size_t operator()(ChunkCoordinate const& c) const noexcept {
            // combine x and y into a size_t
            // shift x into high bits and xor with y. Use unsigned to avoid UB.
            uint64_t ux = static_cast<uint64_t>(static_cast<int64_t>(c.x));
            uint64_t uy = static_cast<uint64_t>(static_cast<int64_t>(c.y));
            return static_cast<size_t>((ux << 32) ^ (uy & 0xffffffffULL));
        }
    };
}

inline bool operator==(const ChunkCoordinate &a, const ChunkCoordinate &b) {
    return a.x == b.x && a.y == b.y;
}

class TileManager {
public:
    static constexpr size_t MAX_TILE_COUNT = 8192;

    std::array<Tile,MAX_TILE_COUNT> tiles;
    size_t currentOffset = 0;
    Bitmap bitmap = Bitmap(MAX_TILE_COUNT);
    std::unordered_set<TileOffset> allTiles;

    TileManager();

    size_t RegisterTile(Tile t);
    Tile& GetTile(TileOffset off);
};




class Chunk {
public:
    ChunkCoordinate coord;
    static constexpr size_t CHUNK_SIZE = 64;
    
    std::array<TileData,CHUNK_SIZE * CHUNK_SIZE> data;

    TileData& GetTile(int localX, int localY);

    static size_t Offset(int localX, int localY);

    void Encode(TileManager& tm,Serializer& serializer);
    static Chunk Decode(TileManager& tm,Serializer& serializer);
};

