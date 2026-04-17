#pragma once

#include <unordered_map>
#include "TileManager.h"
#include "Tile.h"
#include "utils/Serializer.h"

class ClientWorldManager {
    inline static size_t chunkLoadRadius = 3;
    
public:
    // This reflects the TileManager stored on the server end 
    // The client doesn't have to worry about where to assign since the server will give the index
    std::array<Tile,TileManager::MAX_TILE_COUNT> tiles;
    std::unordered_map<ChunkCoordinate,Chunk> chunks;
    
    ClientWorldManager();

    Chunk& GetChunk(int chunkX, int chunkY);
    TileData GetTile(int globalX, int globalY);
    TileData GetTileChunk(Chunk& chunk, int localX, int localY);
    void SetTileChunk(TileData data,Chunk& chunk,int localX, int localY);
    void SetTile(TileData data,int globalX, int globalY);
    
    void LoadChunk(int chunkX, int chunkY);
    void UnloadChunk(int chunkX, int chunkY);

    void Update(float deltaTime);
};