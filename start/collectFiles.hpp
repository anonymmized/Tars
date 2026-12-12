#pragma once

#include <nlohmann/json.hpp>
#include <filesystem>
#include <cstdint>
#include <sys/stat.h>

struct FileInfo {
    std::string name;
    std::string hash;
    uint32_t mode;
    uint32_t gid;
    uint32_t uid;
    int64_t size;
    int64_t mtime;

    bool isDir() const { return S_ISDIR(mode); }
    bool isSymlink() const { return S_ISLNK(mode); }
    bool isRegular() const { return S_ISREG(mode); } 
    uint32_t permissions() const { return mode & 07777; }
};

nlohmann::json getAllFilesInPath(const std::filesystem::path path);
FileInfo getFileInfo(const char* path);
