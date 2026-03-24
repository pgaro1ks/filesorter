#ifndef FILE_SCANNER_HPP
#define FILE_SCANNER_HPP

#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include "CategoryMapper.hpp"

namespace fs = std::filesystem;

namespace filesorter {

struct FileInfo {
    fs::path path;
    std::string extension;
    std::string category;
    uintmax_t size;
};

class FileScanner {
public:
    explicit FileScanner(const fs::path& directory);
    
    void scan();
    const std::vector<FileInfo>& getFiles() const;
    std::map<std::string, std::vector<FileInfo>> getFilesByCategory() const;
    
    void setRecursive(bool recursive);
    bool isRecursive() const;
    
    CategoryMapper& getCategoryMapper();
    const CategoryMapper& getCategoryMapper() const;
    
private:
    fs::path directory_;
    std::vector<FileInfo> files_;
    CategoryMapper categoryMapper_;
    bool recursive_;
    
    void processFile(const fs::path& filePath);
};

} // namespace filesorter

#endif // FILE_SCANNER_HPP
