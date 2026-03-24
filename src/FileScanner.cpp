#include "FileScanner.hpp"
#include <algorithm>

std::string categoryToString(FileCategory category) {
    switch (category) {
        case FileCategory::Images:    return "Images";
        case FileCategory::Documents: return "Documents";
        case FileCategory::Audio:     return "Audio";
        case FileCategory::Video:     return "Video";
        case FileCategory::Archives:  return "Archives";
        case FileCategory::Code:      return "Code";
        case FileCategory::Other:     return "Other";
    }
    return "Unknown";
}

FileScanner::FileScanner() {
    initializeCategoryMap();
}

void FileScanner::initializeCategoryMap() {
    categoryMap_[FileCategory::Images] = {
        ".jpg", ".jpeg", ".png", ".gif", ".bmp", ".svg", ".webp", ".ico", ".tiff"
    };
    
    categoryMap_[FileCategory::Documents] = {
        ".pdf", ".doc", ".docx", ".txt", ".rtf", ".odt", ".xls", ".xlsx", 
        ".ppt", ".pptx", ".csv", ".md"
    };
    
    categoryMap_[FileCategory::Audio] = {
        ".mp3", ".wav", ".flac", ".aac", ".ogg", ".wma", ".m4a"
    };
    
    categoryMap_[FileCategory::Video] = {
        ".mp4", ".avi", ".mkv", ".mov", ".wmv", ".flv", ".webm", ".m4v"
    };
    
    categoryMap_[FileCategory::Archives] = {
        ".zip", ".rar", ".7z", ".tar", ".gz", ".bz2", ".xz"
    };
    
    categoryMap_[FileCategory::Code] = {
        ".cpp", ".c", ".h", ".hpp", ".py", ".js", ".ts", ".java", 
        ".cs", ".go", ".rs", ".rb", ".php", ".html", ".css", ".json", ".xml"
    };
}

FileCategory FileScanner::categorize(const std::string& extension) const {
    std::string ext = extension;
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    
    for (const auto& [category, extensions] : categoryMap_) {
        if (extensions.count(ext) > 0) {
            return category;
        }
    }
    
    return FileCategory::Other;
}

std::vector<FileInfo> FileScanner::scan(const fs::path& directory) {
    std::vector<FileInfo> files;
    
    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        return files;
    }
    
    for (const auto& entry : fs::directory_iterator(directory)) {
        if (entry.is_regular_file()) {
            FileInfo info;
            info.path = entry.path();
            info.extension = entry.path().extension().string();
            info.category = categorize(info.extension);
            files.push_back(info);
        }
    }
    
    return files;
}

const std::map<FileCategory, std::set<std::string>>& FileScanner::getCategoryMap() const {
    return categoryMap_;
}
