#include "FileScanner.hpp"
#include <algorithm>
#include <iostream>

namespace filesorter {

FileScanner::FileScanner(const fs::path& directory)
    : directory_(directory)
    , categoryMapper_()
    , recursive_(false) {
}

void FileScanner::scan() {
    files_.clear();
    
    if (!fs::exists(directory_)) {
        throw std::runtime_error("Directory does not exist: " + directory_.string());
    }
    
    if (!fs::is_directory(directory_)) {
        throw std::runtime_error("Path is not a directory: " + directory_.string());
    }
    
    try {
        if (recursive_) {
            for (const auto& entry : fs::recursive_directory_iterator(directory_)) {
                if (entry.is_regular_file()) {
                    processFile(entry.path());
                }
            }
        } else {
            for (const auto& entry : fs::directory_iterator(directory_)) {
                if (entry.is_regular_file()) {
                    processFile(entry.path());
                }
            }
        }
    } catch (const fs::filesystem_error& e) {
        throw std::runtime_error("Error scanning directory: " + std::string(e.what()));
    }
}

void FileScanner::processFile(const fs::path& filePath) {
    FileInfo info;
    info.path = filePath;
    info.extension = filePath.extension().string();
    info.category = categoryMapper_.getCategory(info.extension);
    
    try {
        info.size = fs::file_size(filePath);
    } catch (...) {
        info.size = 0;
    }
    
    files_.push_back(info);
}

const std::vector<FileInfo>& FileScanner::getFiles() const {
    return files_;
}

std::map<std::string, std::vector<FileInfo>> FileScanner::getFilesByCategory() const {
    std::map<std::string, std::vector<FileInfo>> categorized;
    
    for (const auto& file : files_) {
        categorized[file.category].push_back(file);
    }
    
    return categorized;
}

void FileScanner::setRecursive(bool recursive) {
    recursive_ = recursive;
}

bool FileScanner::isRecursive() const {
    return recursive_;
}

CategoryMapper& FileScanner::getCategoryMapper() {
    return categoryMapper_;
}

const CategoryMapper& FileScanner::getCategoryMapper() const {
    return categoryMapper_;
}

} // namespace filesorter
