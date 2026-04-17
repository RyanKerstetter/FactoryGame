#include "TileManager.h"
#include <iostream>
#include <cmath>





ChunkCoordinate ChunkCoordFromPosition(int globalX, int globalY){
    int chunkX = std::floor((float)globalX / Chunk::CHUNK_SIZE);
    int chunkY = std::floor((float)globalY / Chunk::CHUNK_SIZE);

    return {chunkX,chunkY};
}

size_t Chunk::Offset(int localX, int localY){
    return static_cast<size_t>(localY) * CHUNK_SIZE + static_cast<size_t>(localX);
}

// Return a reference to the tile at local coordinates inside the chunk.
TileData& Chunk::GetTile(int localX, int localY){
    // clamp / wrap values to valid range [0, CHUNK_SIZE)
    if(localX < 0) localX = 0;
    if(localY < 0) localY = 0;
    if(localX >= static_cast<int>(CHUNK_SIZE)) localX = static_cast<int>(CHUNK_SIZE) - 1;
    if(localY >= static_cast<int>(CHUNK_SIZE)) localY = static_cast<int>(CHUNK_SIZE) - 1;
    return data[Offset(localX, localY)];
}

// Encoding/decoding: lightweight stub implementations. The Tile class and
// components have their own encode logic; to avoid coupling or relying on
// private Tile internals here we serialize a presence flag per tile (0=no
// tile, 1=tile) followed by no payload. This keeps the API stable while
// leaving full tile serialization to later more detailed implementations.
void Chunk::Encode(TileManager& manager,Serializer& serializer){
    // write a simple header: CHUNK_SIZE*CHUNK_SIZE bytes of presence (0/1)
    for(size_t i = 0; i < data.size(); ++i){
        uint8_t present = 1; // assume tile exists; more detailed serialization can change this
        serializer.Write(&present, sizeof(present));
    }
}

Chunk Chunk::Decode(TileManager& manager,Serializer& serializer){
    Chunk chunk;
    // read presence flags and ignore payload for now
    for(size_t i = 0; i < chunk.data.size(); ++i){
        TileData td = DecodeTileData(manager,serializer);
        chunk.data[i] = td;
    }
    return chunk;
}


TileManager::TileManager() {}


Tile& TileManager::GetTile(TileOffset offset){
    if(!bitmap.Read(offset)){
        //std::cout << "Trying to access TileOffset: " << offset << " that isn't registered in the tile manager" << std::endl;
    }
    return tiles[offset];
}

size_t TileManager::RegisterTile(Tile t){
    std::cout << "Registering Tile" << std::endl;
    size_t chosenOffset = MAX_TILE_COUNT;
    for(int i = 0; i < MAX_TILE_COUNT;i++){
        size_t offset = (currentOffset + i) % MAX_TILE_COUNT;
        if(bitmap.Read(offset) == false){ // False means no tile
            chosenOffset = offset;
            break;
        }
    }
    std::cout << "Chosen offset " << chosenOffset << std::endl;

    if(chosenOffset == MAX_TILE_COUNT){
        std::cout << "TileManager ran out of tiles to allocate current limit is" << MAX_TILE_COUNT << std::endl;
        exit(-1);
    }

    bitmap.Write(chosenOffset,true);
    tiles[chosenOffset] = std::move(t);
    tiles[chosenOffset].offset = chosenOffset;
    allTiles.insert(chosenOffset);
    std::cout << "Done!" << std::endl;
    return chosenOffset;
}




