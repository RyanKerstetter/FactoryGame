#pragma once

#include <unordered_map>
#include "TileManager.h"
#include "Tile.h"
#include "utils/Serializer.h"

class ServerWorldManager {
public:
    std::unordered_map<ChunkCoordinate,Chunk> chunks;
    TileManager tileManager;
    
    ServerWorldManager();

    Chunk& GetChunk(int chunkX, int chunkY);
    TileData GetTile(int globalX, int globalY);
    TileData GetTileChunk(Chunk& chunk, int localX, int localY);
    void SetTileChunk(TileData data,Chunk& chunk,int localX, int localY);
    void SetTile(TileData data,int globalX, int globalY);

    void GenerateChunk(int chunkX, int chunkY);
    void LoadChunk(int chunkX, int chunkY);

    void Update(float deltaTime,Serializer& eventSerializer);
};