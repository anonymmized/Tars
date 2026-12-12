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

namespace { 
    FileInfo getFileInfo(const char* path) {
        struct stat info{};
        if (lstat(path, &info) == -1) {
            return {};
        }
        FileInfo file;
        file.name = path;
        file.mode = info.st_mode;
        file.gid = info.st_gid;
        file.uid = info.st_uid;
        file.size = info.st_size;
        file.mtime = info.st_mtime;
        return file;
    }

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
        const EVP_MD* md = EVP_sha256();
        EVP_DigestInit_ex(mdctx, md, nullptr);
        EVP_DigestUpdate(mdctx, input.c_str(), input.length());
        EVP_DigestFinal_ex(mdctx, hash.data(), nullptr);
        EVP_MD_CTX_free(mdctx);
        return hash;
    }
        
    std::string getStrHash(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            throw std::runtime_error("The file was not opened");
        }
        std::string lines;
        std::string line;
        while(std::getline(file, line)) {
            lines += line;
        }
        auto hash = calcHash(lines);
        return convertToHex(hash);
    }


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
            std::string fileHash = getStrHash(fullpath);
            allData[directory][filename] = nlohmann::json::array({
                fileHash, fileInfo.mode, fileInfo.gid, fileInfo.uid, fileInfo.size, fileInfo.mtime
            });
        }
    }
    return allData;
}
