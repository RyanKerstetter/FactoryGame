#pragma once
#include "Item.h"
#include <vector>
#include <raylib.h>
#include "utils/Serializer.h"
#include "utils/Timer.h"
#include <memory>
#include "Sprite.h"
#include <span>
#include "Registry.h"

enum class Direction{
    NONE = -1,
    UP = 0,
    RIGHT = 1,
    DOWN = 2,
    LEFT = 3,
};

inline std::vector<Vector2> directionOffsets = {
    Vector2{0, -1},
    Vector2{1, 0},
    Vector2{0, 1},
    Vector2{-1, 0}
};

inline std::vector<float> directionRotations{
    0,
    90,
    180,
    270
};

class Tile;

class TileRenderComponent {
public:
    virtual void Render(Tile* self,Rectangle rect) = 0;
};

class DefaultTileRender : public TileRenderComponent {
public:
    Sprite sprite;
    RenderDetails details;
    DefaultTileRender(Sprite s, RenderDetails details = {});
    void Render(Tile* self,Rectangle rect) override;
};

class TileInventoryComponent {
public:
    std::vector<Item> items;

    virtual ~TileInventoryComponent() = default;
    // Interface:
    // Machines will try to pull from items in output
    // Any machine that exposes an item in its output should allow the item to be pulled
    // If a slot in getInputs() is empty then pushItem should be able to push an item into it
    // Also if a slot isn't full and it tries pushing the same type it should accept
    // Not following this could lead to confusion and spam pushing / pulling while not doing anything

    virtual std::span<Item> getAllItems(Tile* self) = 0;
    virtual std::span<Item> getInputs(Tile* self,Direction dir) = 0;
    virtual std::span<Item> getOutputs(Tile* self,Direction dir) = 0;

    // Dir is relative to the Container being pushed into
    // For example if a converyor belt is pushing into a chest from above then dir == UP    
    virtual Item pullItem(Tile* self,Item i, Direction dir, bool requireAll = false) = 0; 

    // i is not guaranteed to be empty if push item is true.
    // It could only have space for half of i's items
    virtual bool pushItem(Tile* self,Item& i, Direction dir, bool requireAll = false) = 0;
};

class DefaultInventoryComponent : public TileInventoryComponent {
public:
    // NEVER TOUCH SUPER::ITEMS
    // IF ITEMS GETS RESIZED THE SPANS WILL DANGLE
    int itemCount = 0;
    std::span<Item> inputs;
    std::span<Item> outputs;

    Direction inputRestriction = Direction::NONE;
    Direction outputRestriction = Direction::NONE;

    DefaultInventoryComponent(int inputSize, int outputSize, int totalSize);

    std::span<Item> getAllItems(Tile* self);
    std::span<Item> getInputs(Tile* self,Direction dir);
    std::span<Item> getOutputs(Tile* self,Direction dir);

    Item pullItem(Tile* self,Item i, Direction dir, bool requireAll = false); 
    bool pushItem(Tile* self,Item& i, Direction dir, bool requireAll = false);
};

class TileUpdateComponent {
public:
    virtual ~TileUpdateComponent() = default;
    virtual void Update(Tile* self,float deltaTime, Serializer& serializer) = 0;
};

class TileEncodeComponent {
public:
    virtual ~TileEncodeComponent() = default;
    virtual void Encode(Tile* self,Serializer& serializer) = 0;
    virtual void Decode(Tile* self,Serializer& serializer) = 0;
};

class DefaultTileEncode : public TileEncodeComponent{
public:
    DefaultTileEncode() {};
    void Encode(Tile* self,Serializer& serializer);
    void Decode(Tile* self,Serializer& serializer);
};

class TileDataComponent {};

using TileType = size_t;

class Tile {
public:
    TileType type;
    int x, y;
    size_t offset = -1;
    
    std::unique_ptr<TileRenderComponent> renderComponent = nullptr;
    std::unique_ptr<TileInventoryComponent> inventoryComponent = nullptr;
    std::unique_ptr<TileEncodeComponent> encodeComponent = nullptr;
    std::unique_ptr<TileDataComponent> dataComponent = nullptr;
    std::unique_ptr<TileUpdateComponent> updateComponent = nullptr;

    void Serialize(Serializer& s);
    static Tile Deserialize(Serializer& s);
};


struct TileInformation {
    std::string name;
    std::function<Tile(void)> create;
};

inline static Registry<TileInformation> TileRegistry;

static Tile DecodeTileData(Serializer& serializer);

using TileOffset = size_t;

struct TileData {
    TileOffset offset;
};

