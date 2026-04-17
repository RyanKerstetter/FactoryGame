#pragma once
#include <stdio.h>
#include <vector>
#include <utils/Serializer.h>
#include "Tile.h"
#include <functional>
#include "Registry.h"

using NetworkEventType = size_t;

static Registry<void> EventRegistry;


template<typename T>
void SerializeNetworkEvent(Serializer& s, const T& event) {
    s.WriteValue<T>(event);
}

template<typename T>
void DeserializeNetworkEvent(Serializer& s, void* event) {
    *event = s.ReadValue<T>();
}

// Player sent events / Server received events

// These are requests since it is Server Authoritative

struct PlayerMoveRequest{
    inline static NetworkEventType event_type = EventRegistry.Register("PlayerMoveRequest",NULL);
    NetworkEventType type = event_type;
    float newX;
    float newY;
};

// The player sends this requst when they would like the Chunk Information
// It would be responded to be a LoadChunkEvent
struct LoadChunkRequest {
    inline static NetworkEventType event_type = EventRegistry.Register("LoadChunkRequest",NULL);
    NetworkEventType type = event_type;
    int chunkX;
    int chunkY;
};


// This will be responded to by 
struct PlaceTileRequest {
    inline static NetworkEventType event_type = EventRegistry.Register("PlaceTileRequest",NULL);
    NetworkEventType type = event_type;
    int globalTileX;
    int globalTileY;
    TileType t;
};

struct RemoveTileRequest {

    inline static NetworkEventType event_type = EventRegistry.Register("RemoveTileRequest",NULL);
    NetworkEventType type = event_type;
    int globalTileX;
    int globalTileY;
};

// Server sent events / Client received events


// This event 
struct LoadChunkEvent {
    inline static NetworkEventType event_type = EventRegistry.Register("LoadChunkEvent",NULL);
    NetworkEventType type = event_type;
    
    int chunkX;
    int chunkY;
    std::vector<char> tileData;

};


template <>
void SerializeNetworkEvent<LoadChunkEvent>(Serializer& s, const LoadChunkEvent& event){
    s.WriteValue<int>(event.chunkX);
    s.WriteValue<int>(event.chunkX);
    s.WriteValue<std::vector<char>>(event.tileData);
}

template <>
void DeserializeNetworkEvent<LoadChunkEvent>(Serializer& s, void* event){
    LoadChunkEvent* lce = static_cast<LoadChunkEvent*>(event);
    lce->chunkX = s.ReadValue<int>();
    lce->chunkY = s.ReadValue<int>();
    lce->tileData = s.ReadValue<std::vector<char>>();
}


// This event is for when a tile is broken or placed
// TileData will contain the information on the tile. It will be parsed with DecodeTileData
struct TileChangeEvent { 
    inline static NetworkEventType event_type = EventRegistry.Register("TileChangeEvent",NULL);
    NetworkEventType type = event_type;
    int globalTileX;
    int globalTileY;
    std::vector<char> tileData;
};

struct TileItemChangeEvent {
    inline static NetworkEventType event_type = EventRegistry.Register("PlayerToTileItemTransferEvent",NULL);
    NetworkEventType type = event_type;
    size_t tileOffset; // This is the pointer to the tile in the array
    size_t tileSlot;   // This is the slot it will be transfered to
    Item newItem;
};


struct PlayerItemChangeEvent {
    inline static NetworkEventType event_type = EventRegistry.Register("PlayerToTileItemTransferEvent",NULL);
    NetworkEventType type = event_type;
    size_t playerSlot;
    Item newItem;
};

struct PlayerToTileItemTransferEvent{
    inline static NetworkEventType event_type = EventRegistry.Register("PlayerToTileItemTransferEvent",NULL);
    NetworkEventType type = event_type;
    size_t playerSlot;
    size_t tileOffset; // This is the pointer to the tile in the array
    size_t tileSlot;   // This is the slot it will be transfered to
};

struct TileToPlayerItemTransferEvent{
    inline static NetworkEventType event_type = EventRegistry.Register("TileToPlayerItemTransferEvent",NULL);
    NetworkEventType type = event_type;
    size_t tileOffset; // This is the pointer to the tile in the array
    size_t tileSlot;   // This is the slot it will be transfered from
    size_t playerSlot;
};

struct TileToTileItemTransferEvent{
    inline static NetworkEventType event_type = EventRegistry.Register("TileToTileItemTransferEvent",NULL);
    NetworkEventType type = event_type;
    size_t tileOffset1; // This is the pointer to the tile in the array
    size_t tileSlot1;   // This is the slot it will be transfered from
    size_t tileOffset2; // This is the pointer to the tile in the array
    size_t tileSlot2;   // This is the slot it will be transfered to
};