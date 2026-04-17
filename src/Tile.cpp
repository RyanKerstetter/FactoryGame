#include "Tile.h"


DefaultTileRender::DefaultTileRender(Sprite s, RenderDetails details)
: sprite(s), details(details){

}

void DefaultTileRender::Render(Tile* self,Rectangle rect){
    
    DrawSprite(sprite,rect,details);
}

DefaultInventoryComponent::DefaultInventoryComponent(int inputSize, int outputSize, int totalSize) {
    items.resize(totalSize);
    inputs = std::span<Item>(items).subspan(0,inputSize);
    inputs = std::span<Item>(items).subspan(inputSize,outputSize);
}

std::span<Item> DefaultInventoryComponent::getAllItems(Tile* self){
    return std::span<Item>(items);
}


std::span<Item> DefaultInventoryComponent::getInputs(Tile* self,Direction dir){
    if(inputRestriction == Direction::NONE)
        return inputs;
    return dir == inputRestriction ? inputs : std::span<Item>{};
}


std::span<Item> DefaultInventoryComponent::getOutputs(Tile* self,Direction dir){
    if(outputRestriction == Direction::NONE)
        return outputs;
    return dir == outputRestriction ? outputs : std::span<Item>{};
}

Item DefaultInventoryComponent::pullItem(Tile* self,Item i, Direction dir, bool requireAll){
    if(inputRestriction != Direction::NONE && dir != inputRestriction)
        return Item();
    
    Item accum = Item(i.type,0);
    int remainingCount = i.count - accum.count; // Always starts at i.count
    for(Item& item : outputs){
        if(item.type == i.type){
            if(item.count < remainingCount){
                accum.count += item.count;
                ItemSubtractCount(item,item.count);
                int remainingCount = i.count - accum.count;
            } else {
                accum.count += remainingCount;
                ItemSubtractCount(item,remainingCount);
                break;
            }
        }
    }

    // TODO implement requireAll argument
    // If this is on it should only return if it finds all the count it needs
    // For example if it requests 50 wood and it only finds 40 it should return empty

}

bool DefaultInventoryComponent::pushItem(Tile* self,Item& i, Direction dir, bool requireAll){
    if(outputRestriction != Direction::NONE && dir != outputRestriction)
        return false;
        
    for(Item& item : outputs){
        if(item.type == i.type || item.type == ItemType::EMPTY){
            item.type == i.type;
            item.count += i.count;
            return true;
        }
    }

    return false;

    // TODO implement requireAll argument
    // If this is on it should only return if it finds all the count it needs
    // For example if it requests 50 wood and it only finds 40 it should return empty

}



void DefaultTileEncode::Encode(Tile* self,Serializer& serializer){
    serializer.WriteValue<int>((int)self->type);
    serializer.WriteValue<int>((int)self->x);
    serializer.WriteValue<int>((int)self->y);

    if(self->inventoryComponent){
        serializer.WriteValue<std::vector<Item>>(self->inventoryComponent->items);
    }
}

void DefaultTileEncode::Decode(Tile* self,Serializer& serializer){
    // Type will be parsed out beforehand in the TileDataDecode function
    // That will call the corresponding Create function for each Tile
    // This is what will set up this Decode component in the first place
    // So we don't have to read the type
    self->x = serializer.ReadValue<int>();
    self->y = serializer.ReadValue<int>();

    if(self->inventoryComponent){
        self->inventoryComponent->items = serializer.ReadValue<std::vector<Item>>();
    }
}

Tile DecodeTileData(Serializer& serializer, Registry<TileInformation> tileRegistry){

    TileType tt = serializer.ReadValue<TileType>();

    TileInformation tileInfo = tileRegistry.Get(tt);
    Tile tile = tileInfo.create();

    tile.encodeComponent->Decode(&tile,serializer);
    return tile;
}


void Tile::Serialize(Serializer& s){
    if(encodeComponent){
        encodeComponent->Encode(this,s);
    } else {
        std::cout << "Attempted to serialize component with no encodeComponent " << std::endl;
        exit(-1);
    }
}


Tile Tile::Deserialize(Serializer& s){
    Tile t = DecodeTileData(s,TileRegistry);
    return t;
}