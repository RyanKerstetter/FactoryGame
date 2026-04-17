#include "../TileManager.h"

namespace Miner {
    

    class MinerUpdateComponent : public TileUpdateComponent {
    public:
        MinerUpdateComponent() {};
        void Update(Tile* parent,float deltaTime, Serializer& eventSerializer) override;
    };

    Tile Create();

    std::string name = "Miner";
    inline TileInformation info = { name,create};

    // This is only constant for the server. 
    // If the registration order is mixed up on the client side this could be different from the real type
    // The client will change the type in the registry to make it the same as the server but not here
    static const bool _registered = [](){
        TileRegistry.Register(name, info);
        return true;
    }();
};