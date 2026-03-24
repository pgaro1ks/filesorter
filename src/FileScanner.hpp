#ifndef FILESCANNER_HPP
#define FILESCANNER_HPP

#include <string>
#include <vector>
#include <map>
#include <set>
#include <filesystem>

namespace fs = std::filesystem;

enum class FileCategory {
    Images,
    Documents,
    Audio,
    Video,
    Archives,
    Code,
    Other
};

std::string categoryToString(FileCategory category);

struct FileInfo {
    fs::path path;
    std::string extension;
    FileCategory category;
};

class FileScanner {
public:
    FileScanner();
    
    std::vector<FileInfo> scan(const fs::path& directory);
    FileCategory categorize(const std::string& extension) const;
    
    const std::map<FileCategory, std::set<std::string>>& getCategoryMap() const;
    
private:
    void initializeCategoryMap();
    std::map<FileCategory, std::set<std::string>> categoryMap_;
};

#endif // FILESCANNER_HPP
