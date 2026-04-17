#pragma once

#include <fstream>
#include <string>
#include <vector>
#include <type_traits>
#include <cstdint>
#include <unordered_map>


template<typename T>
concept Serializable = requires(T t, Serializer& s) {
    { t.Serialize(s) };
    { T::Deserialize(s) } -> std::same_as<T>;
};

class Serializer {
public:
    virtual void Write(const void* data, int size) = 0;
    virtual void Read(void* data, int size) = 0;
    virtual void Peek(void* data, int size) = 0;
    virtual ~Serializer() = default;

    template<typename T>
    void WriteValue(const T& value) {
        WriteHelper<T>::Write(*this, value);
    }

    template<typename T>
    T ReadValue() {
        return ReadHelper<T>::Read(*this);
    }

    template<typename T>
    T PeekValue() {
        return PeekHelper<T>::Peek(*this);
    }

private:

    // --- Write Helpers ---

    template<typename T>
    struct WriteHelper {
        static void Write(Serializer& s, const T& value) {
            static_assert(std::is_trivially_copyable<T>::value, "WriteValue requires trivially copyable type");
            s.Write(&value, sizeof(T));
        }
    };

    // --- Read Helpers ---

    template<typename T>
    struct ReadHelper {
        static T Read(Serializer& s) {
            static_assert(std::is_trivially_copyable<T>::value, "ReadValue requires trivially copyable type");
            T value;
            s.Read(&value, sizeof(T));
            return value;
        }
    };

    // --- Peek Helpers ---

    template<typename T>
    struct PeekHelper {
        static T Peek(Serializer& s) {
            static_assert(std::is_trivially_copyable<T>::value, "PeekValue requires trivially copyable type");
            T value;
            s.Peek(&value, sizeof(T));
            return value;
        }
    };
};

template<typename T>
struct Serializer::WriteHelper<std::vector<T>> {
    static void Write(Serializer& s, const std::vector<T>& vec) {
        s.WriteValue<uint32_t>((uint32_t)vec.size());
        for (const auto& item : vec)
            s.WriteValue<T>(item);
    }
};

template<>
struct Serializer::WriteHelper<std::string> {
    static void Write(Serializer& s, const std::string& str) {
        s.WriteValue<uint32_t>((uint32_t)str.size());
        s.Write(str.data(), (int)str.size());
    }
};

template<typename K, typename V>
struct Serializer::WriteHelper<std::unordered_map<K, V>> {
    static void Write(Serializer& s, const std::unordered_map<K, V>& map) {
        s.WriteValue<uint32_t>((uint32_t)map.size());
        for (const auto& [key, value] : map) {
            s.WriteValue<K>(key);
            s.WriteValue<V>(value);
        }
    }
};

template<Serializable T>
struct Serializer::WriteHelper<T> {
    static void Write(Serializer& s, const T& value) {
        value.Serialize(s);
    }
};

template<typename T>
struct Serializer::ReadHelper<std::vector<T>> {
    static std::vector<T> Read(Serializer& s) {
        uint32_t size = s.ReadValue<uint32_t>();
        std::vector<T> vec(size);
        for (auto& item : vec)
            item = s.ReadValue<T>();
        return vec;
    }
};

template<>
struct Serializer::ReadHelper<std::string> {
    static std::string Read(Serializer& s) {
        uint32_t size = s.ReadValue<uint32_t>();
        std::string str(size, '\0');
        s.Read(str.data(), (int)size);
        return str;
    }
};

template<typename K, typename V>
struct Serializer::ReadHelper<std::unordered_map<K, V>> {
    static std::unordered_map<K, V> Read(Serializer& s) {
        uint32_t size = s.ReadValue<uint32_t>();
        std::unordered_map<K, V> map;
        map.reserve(size);
        for (uint32_t i = 0; i < size; i++) {
            K key   = s.ReadValue<K>();
            V value = s.ReadValue<V>();
            map[key] = std::move(value);
        }
        return map;
    }
};

template<Serializable T>
struct Serializer::ReadHelper<T> {
    static T Read(Serializer& s) {
        return T::Deserialize(s);
    }
};


class FileSerializer : public Serializer{
public:
    // path: file path to open
    // mode: any std::ios::openmode flags (default binary | in/out as appropriate)
    FileSerializer(const std::string &path, std::ios::openmode mode = std::ios::in | std::ios::out | std::ios::binary);
    ~FileSerializer();

    void Write(const void* data, int size) override;
    void Read(void* data, int size) override;
    void Peek(void* data, int size) override;
    void Goto(size_t position);

private:
    std::fstream file;
};


class BufferSerializer : public Serializer {
public:
    BufferSerializer(std::vector<char>& buffer,size_t readPos = 0);

    // Append data to internal buffer
    void Write(const void* data, int size) override;
    // Read data from internal buffer at the current read position
    void Read(void* data, int size) override;
    void Peek(void* data, int size) override;

    // Accessors
    const std::vector<char>& Buffer() const { return buffer; }
    void ResetReadPos() { readPos = 0; }
    void Clear() { buffer.clear(); readPos = 0; }

private:
    std::vector<char>& buffer;
    size_t readPos = 0;
};