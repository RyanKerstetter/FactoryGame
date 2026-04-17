template<typename T>
class Registry {
    std::vector<T> values;                              // id → value (O(1) lookup)
    std::unordered_map<std::string, uint8_t> nameToId; // only used at startup/sync
public:
    uint8_t Register(const std::string& name, T value) {
        uint8_t id = (uint8_t)values.size();
        values.push_back(std::move(value));
        nameToId[name] = id;
        return id;
    }

    // Hot path - id lookup is just a vector index
    T& Get(uint8_t id) { return values[id]; }

    // Cold path - only used for sending/syncing
    uint8_t GetId(const std::string& name) { return nameToId[name]; }

    // Server builds and sends this once on connect
    std::unordered_map<std::string, uint8_t> buildMapping() const {
        return nameToId;
    }

    // Client applies server mapping - reorders values to match server IDs
    void applyMapping(const std::unordered_map<std::string, uint8_t>& mapping) {
        std::vector<T> reordered(mapping.size());
        for (auto& [name, id] : mapping) {
            reordered[id] = std::move(values[nameToId[name]]);
            nameToId[name] = id;
        }
        values = std::move(reordered);
    }
};