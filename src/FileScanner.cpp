#include "FileScanner.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>

namespace filesorter {

FileScanner::FileScanner(const std::filesystem::path& target_directory)
    : target_directory_(target_directory)
    , last_error_() {
    initializeCategories();
}

void FileScanner::initializeCategories() {
    categories_ = {
        {"images",    {".jpg", ".jpeg", ".png", ".gif", ".bmp", ".svg", ".webp", ".ico", ".tiff"}},
        {"documents", {".pdf", ".doc", ".docx", ".txt", ".rtf", ".odt", ".xls", ".xlsx", ".ppt", ".pptx"}},
        {"audio",     {".mp3", ".wav", ".flac", ".aac", ".ogg", ".wma", ".m4a"}},
        {"video",     {".mp4", ".avi", ".mkv", ".mov", ".wmv", ".flv", ".webm"}},
        {"archives",  {".zip", ".rar", ".7z", ".tar", ".gz", ".bz2"}},
        {"code",      {".cpp", ".hpp", ".c", ".h", ".py", ".js", ".java", ".cs", ".rb", ".go"}},
    };
}

bool FileScanner::isValidDirectory() const {
    return std::filesystem::exists(target_directory_) &&
           std::filesystem::is_directory(target_directory_);
}

std::string FileScanner::getLastError() const {
    return last_error_;
}

std::string FileScanner::normalizeExtension(const std::string& extension) const {
    std::string normalized = extension;
    
    // Add leading dot if missing
    if (!normalized.empty() && normalized[0] != '.') {
        normalized = "." + normalized;
    }
    
    // Convert to lowercase
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    return normalized;
}

std::string FileScanner::getCategoryForExtension(const std::string& extension) const {
    std::string normalized = normalizeExtension(extension);
    
    for (const auto& category : categories_) {
        for (const auto& ext : category.extensions) {
            if (ext == normalized) {
                return category.name;
            }
        }
    }
    
    return "other";
}

std::unordered_map<std::string, std::vector<std::filesystem::path>> FileScanner::scan() {
    std::unordered_map<std::string, std::vector<std::filesystem::path>> categorized_files;
    
    if (!isValidDirectory()) {
        last_error_ = "Invalid directory: " + target_directory_.string();
        return categorized_files;
    }
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(target_directory_)) {
            if (!entry.is_regular_file()) {
                continue;
            }
            
            std::string extension = entry.path().extension().string();
            std::string category = getCategoryForExtension(extension);
            categorized_files[category].push_back(entry.path());
        }
    } catch (const std::filesystem::filesystem_error& e) {
        last_error_ = "Filesystem error during scan: " + std::string(e.what());
    }
    
    return categorized_files;
}

std::vector<FileOperation> FileScanner::organize(bool dry_run) {
    std::vector<FileOperation> operations;
    auto categorized_files = scan();
    
    if (categorized_files.empty() && !last_error_.empty()) {
        return operations;
    }
    
    for (const auto& [category, files] : categorized_files) {
        std::filesystem::path category_dir = target_directory_ / category;
        
        // Create category directory if not in dry-run mode
        if (!dry_run && !std::filesystem::exists(category_dir)) {
            try {
                std::filesystem::create_directory(category_dir);
            } catch (const std::filesystem::filesystem_error& e) {
                last_error_ = "Failed to create directory: " + std::string(e.what());
                continue;
            }
        }
        
        for (const auto& file : files) {
            FileOperation op;
            op.source = file;
            op.destination = category_dir / file.filename();
            op.success = true;
            op.error_message = "";
            
            if (!dry_run) {
                try {
                    std::filesystem::rename(file, op.destination);
                } catch (const std::filesystem::filesystem_error& e) {
                    op.success = false;
                    op.error_message = e.what();
                }
            }
            
            operations.push_back(op);
        }
    }
    
    return operations;
}

}  // namespace filesorter
