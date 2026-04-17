#include "Serializer.h"
#include <stdexcept>
#include <cstring>

// FileSerializer implementation
FileSerializer::FileSerializer(const std::string &path, std::ios::openmode mode) {
    // Ensure binary is set unless caller explicitly wanted text
    if (!(mode & std::ios::binary)) mode = mode | std::ios::binary;
    file.open(path, mode);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }
}

FileSerializer::~FileSerializer() {
    if (file.is_open()) file.close();
}

void FileSerializer::Write(const void* data, int size) {
    if (!file.is_open()) throw std::runtime_error("File not open for writing");
    file.write(reinterpret_cast<const char*>(data), static_cast<std::streamsize>(size));
    if (!file.good()) throw std::runtime_error("Failed to write to file");
}

void FileSerializer::Read(void* data, int size) {
    if (!file.is_open()) throw std::runtime_error("File not open for reading");
    file.read(reinterpret_cast<char*>(data), static_cast<std::streamsize>(size));
    if (file.gcount() != size) {
        throw std::runtime_error("Failed to read requested number of bytes from file");
    }
}

void FileSerializer::Peek(void* data, int size) {
    if (!file.is_open()) throw std::runtime_error("File not open for reading");
    std::streampos pos = file.tellg();
    if (pos == static_cast<std::streampos>(-1)) throw std::runtime_error("Failed to get file position for peeking");
    file.read(reinterpret_cast<char*>(data), static_cast<std::streamsize>(size));
    std::streamsize got = file.gcount();
    // Clear EOF/fail flags (so seekg works) and restore position so subsequent Read sees same data
    file.clear();
    file.seekg(pos);
    if (got != size) {
        throw std::runtime_error("Failed to read requested number of bytes from file");
    }
}
// NetworkSerializer implementation (in-memory buffer)

void FileSerializer::Goto(size_t position){
    file.seekg(position);
    file.seekp(position);
}

BufferSerializer::BufferSerializer(std::vector<char>& buffer, size_t readPos) : buffer(buffer), readPos(readPos)
{}

void BufferSerializer::Write(const void* data, int size) {
    const char* ptr = reinterpret_cast<const char*>(data);
    buffer.insert(buffer.end(), ptr, ptr + size);
}

void BufferSerializer::Read(void* data, int size) {
    if (readPos + static_cast<size_t>(size) > buffer.size()) {
        throw std::runtime_error("Not enough data in NetworkSerializer buffer to read");
    }
    std::memcpy(data, buffer.data() + readPos, static_cast<size_t>(size));
    readPos += static_cast<size_t>(size);
}

void BufferSerializer::Peek(void* data, int size){
     if (readPos + static_cast<size_t>(size) > buffer.size()) {
        throw std::runtime_error("Not enough data in NetworkSerializer buffer to read");
    }
    std::memcpy(data, buffer.data() + readPos, static_cast<size_t>(size));
}
