#include "CategoryMapper.hpp"
#include <algorithm>

namespace filesorter {

const std::string CategoryMapper::CATEGORY_IMAGES = "images";
const std::string CategoryMapper::CATEGORY_DOCUMENTS = "documents";
const std::string CategoryMapper::CATEGORY_AUDIO = "audio";
const std::string CategoryMapper::CATEGORY_VIDEO = "video";
const std::string CategoryMapper::CATEGORY_ARCHIVES = "archives";
const std::string CategoryMapper::CATEGORY_CODE = "code";
const std::string CategoryMapper::CATEGORY_OTHER = "other";

CategoryMapper::CategoryMapper() {
    initializeDefaultMappings();
}

void CategoryMapper::initializeDefaultMappings() {
    // Images
    const std::vector<std::string> imageExts = {
        ".jpg", ".jpeg", ".png", ".gif", ".bmp", ".svg", ".webp", ".ico", ".tiff", ".raw"
    };
    for (const auto& ext : imageExts) {
        extensionToCategory_[ext] = CATEGORY_IMAGES;
    }
    
    // Documents
    const std::vector<std::string> docExts = {
        ".pdf", ".doc", ".docx", ".txt", ".rtf", ".odt", ".xls", ".xlsx", ".ppt", ".pptx", ".csv"
    };
    for (const auto& ext : docExts) {
        extensionToCategory_[ext] = CATEGORY_DOCUMENTS;
    }
    
    // Audio
    const std::vector<std::string> audioExts = {
        ".mp3", ".wav", ".flac", ".aac", ".ogg", ".wma", ".m4a", ".aiff"
    };
    for (const auto& ext : audioExts) {
        extensionToCategory_[ext] = CATEGORY_AUDIO;
    }
    
    // Video
    const std::vector<std::string> videoExts = {
        ".mp4", ".avi", ".mkv", ".mov", ".wmv", ".flv", ".webm", ".m4v", ".mpeg"
    };
    for (const auto& ext : videoExts) {
        extensionToCategory_[ext] = CATEGORY_VIDEO;
    }
    
    // Archives
    const std::vector<std::string> archiveExts = {
        ".zip", ".rar", ".7z", ".tar", ".gz", ".bz2", ".xz"
    };
    for (const auto& ext : archiveExts) {
        extensionToCategory_[ext] = CATEGORY_ARCHIVES;
    }
    
    // Code
    const std::vector<std::string> codeExts = {
        ".cpp", ".hpp", ".c", ".h", ".py", ".js", ".ts", ".java", ".rs", ".go", ".rb", ".php"
    };
    for (const auto& ext : codeExts) {
        extensionToCategory_[ext] = CATEGORY_CODE;
    }
    
    // Register all categories
    categories_ = {
        CATEGORY_IMAGES, CATEGORY_DOCUMENTS, CATEGORY_AUDIO,
        CATEGORY_VIDEO, CATEGORY_ARCHIVES, CATEGORY_CODE, CATEGORY_OTHER
    };
}

std::string CategoryMapper::getCategory(const std::string& extension) const {
    std::string lowerExt = extension;
    std::transform(lowerExt.begin(), lowerExt.end(), lowerExt.begin(), ::tolower);
    
    auto it = extensionToCategory_.find(lowerExt);
    if (it != extensionToCategory_.end()) {
        return it->second;
    }
    return CATEGORY_OTHER;
}

std::vector<std::string> CategoryMapper::getAllCategories() const {
    return std::vector<std::string>(categories_.begin(), categories_.end());
}

void CategoryMapper::addCustomMapping(const std::string& extension, const std::string& category) {
    std::string lowerExt = extension;
    std::transform(lowerExt.begin(), lowerExt.end(), lowerExt.begin(), ::tolower);
    
    if (lowerExt[0] != '.') {
        lowerExt = "." + lowerExt;
    }
    
    extensionToCategory_[lowerExt] = category;
    categories_.insert(category);
}

bool CategoryMapper::hasCategory(const std::string& category) const {
    return categories_.find(category) != categories_.end();
}

} // namespace filesorter
