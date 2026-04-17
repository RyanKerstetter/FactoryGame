#pragma once
#include "Sprite.h"
#include <vector>
#include <iostream>

enum class ItemType{
    EMPTY = 0,
    IRON_ORE,
    IRON_INGOT,
    IRON_ROD,
    IRON_GEAR,
    IRON_PLATE,
    END = 255,
};


class Item {
public:
    ItemType type = ItemType::EMPTY;
    int count = 0;

    Item() {};
    Item(ItemType type, int count) : type(type),count(count) {};
};

// This removes count from I
// Also handles clearing the item if it hits 0
inline void ItemSubtractCount(Item& i, size_t count){
    if(count > i.count){
        std::cerr << "Attempting to remove more count from an item than it contains" << std::endl;
        throw std::invalid_argument("");
    }

    i.count -= count;
    if(i.count == 0){
        i.type == ItemType::EMPTY;
    }
}

struct ItemData {
    std::string name;
    Sprite sprite;
};

inline std::vector<ItemData> itemData;

inline void LoadItemData(){
    itemData.resize((int) ItemType::END);

    itemData[(int)ItemType::EMPTY] = ItemData{"",sprites["blank"]};
}