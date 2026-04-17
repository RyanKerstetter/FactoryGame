#include "Miner.h"
#include <memory>


namespace Miner {
    void MinerUpdateComponent::Update(Tile* self,float deltaTime, Serializer& serializer){
        
        
    }

    Tile Create(){
        Tile t;
        t.type = TileRegistry.GetId("Miner");
        
        std::unique_ptr<MinerUpdateComponent> updateComponent = std::make_unique<MinerUpdateComponent>();
        TileUpdateComponent* tud = static_cast<TileUpdateComponent*>(updateComponent.release());
        t.updateComponent = std::unique_ptr<TileUpdateComponent>(tud);


        std::unique_ptr<DefaultTileRender> renderComponent = 
            std::make_unique<DefaultTileRender>(sprites["miner_flat"]);
        TileRenderComponent* trd = static_cast<TileRenderComponent*>(renderComponent.release());
        t.renderComponent = std::unique_ptr<TileRenderComponent>(trd);

        return std::move(t);
    }
}