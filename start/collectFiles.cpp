#include "collectFiles.hpp"

#include <sys/stat.h>
#include <string>
#include <fstream>
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>      
#include <array>
#include <cstdint>      
#include <openssl/evp.h> 
#include <iterator>
#include <stdexcept>

namespace { 
    template<typename T>
    std::string convertToHex(const T& binaryHash) {
        std::ostringstream ss;
        ss << std::hex << std::setfill('0');
        for (unsigned int i = 0; i < binaryHash.size(); ++i) {
            ss << std::setw(2) << static_cast<unsigned>(binaryHash.at(i));
        }
        return ss.str();
    }

    std::array<uint8_t, 32> calcHash(const std::string& input) {
        std::array<uint8_t, 32> hash{};
        EVP_MD_CTX* mdctx = EVP_MD_CTX_new();
        if (mdctx == nullptr) {
            throw std::runtime_error("Failed to create hash context");
        }
        const EVP_MD* md = EVP_sha256();
        if (EVP_DigestInit_ex(mdctx, md, nullptr) != 1) {
            EVP_MD_CTX_free(mdctx); 
            throw std::runtime_error("Failed to initialize SHA-256");
        }
        if (EVP_DigestUpdate(mdctx, input.data(), input.size()) != 1) {
            EVP_MD_CTX_free(mdctx);
            throw std::runtime_error("Failed to process data");
        }
        if (EVP_DigestFinal_ex(mdctx, hash.data(), nullptr) != 1) {
            EVP_MD_CTX_free(mdctx);
            throw std::runtime_error("Failed to finalize SHA-256");
        }
        EVP_MD_CTX_free(mdctx);
        return hash;
    }
        
    std::string getStrHash(const std::string& path) {
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open()) {
            throw std::runtime_error("The file was not opened");
        }
        std::string content(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>{});
        if (file.bad()) {
            throw std::runtime_error("Failed to read the file");
        }
        auto hash = calcHash(content);
        return convertToHex(hash);
    }

}

FileInfo getFileInfo(const char* path) {
    struct stat info{};
    std::filesystem::path abs_path = std::filesystem::absolute(path);
    if (lstat(abs_path.c_str(), &info) == -1) {
        throw std::runtime_error("lstat ended with error");
    }

    FileInfo file;
    file.name = abs_path;
    file.mode = info.st_mode;
    file.gid = info.st_gid;
    file.uid = info.st_uid;
    file.size = info.st_size;
    file.mtime = info.st_mtime;
    file.hash = getStrHash(abs_path);

    return file;
}

nlohmann::json getAllFilesInPath(const std::filesystem::path path) {
    nlohmann::json allData = nlohmann::json::object();
    std::error_code ec;
    for (std::filesystem::recursive_directory_iterator entry(path, std::filesystem::directory_options::skip_permission_denied, ec), end; entry != end; entry.increment(ec)) {
        const auto status = entry->status(ec);
        if (ec) {
            entry.disable_recursion_pending();
            continue;
        }
        if (entry->is_directory() && entry->path().filename().string().starts_with('.')) {
            entry.disable_recursion_pending();
            continue;
        }
        if (entry->is_regular_file()) {
            const auto fileInfo = getFileInfo(entry->path().c_str());
            const auto directory = entry->path().parent_path().string();
            const auto fullpath = entry->path().string();
            const auto filename = fullpath.substr(fullpath.find_last_of('/') + 1);
            allData[directory][filename] = nlohmann::json::array({
                fileInfo.hash, fileInfo.mode, fileInfo.gid, fileInfo.uid, fileInfo.size, fileInfo.mtime
            });
        }
    }
    return allData;
}
