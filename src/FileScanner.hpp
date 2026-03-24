#ifndef FILESORTER_FILESCANNER_HPP
#define FILESORTER_FILESCANNER_HPP

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

namespace filesorter {

/**
 * @brief Category information for file organization
 */
struct CategoryInfo {
    std::string name;
    std::vector<std::string> extensions;
};

/**
 * @brief Result of a file operation
 */
struct FileOperation {
    std::filesystem::path source;
    std::filesystem::path destination;
    bool success;
    std::string error_message;
};

/**
 * @brief Scans directories and organizes files by extension
 */
class FileScanner {
public:
    /**
     * @brief Construct a new FileScanner
     * @param target_directory The directory to scan and organize
     */
    explicit FileScanner(const std::filesystem::path& target_directory);

    /**
     * @brief Scan the directory and categorize all files
     * @return Map of category names to file paths
     */
    std::unordered_map<std::string, std::vector<std::filesystem::path>> scan();

    /**
     * @brief Organize files into categorized folders
     * @param dry_run If true, only simulate the operation
     * @return Vector of file operations performed
     */
    std::vector<FileOperation> organize(bool dry_run = false);

    /**
     * @brief Get the category for a given file extension
     * @param extension The file extension (with or without leading dot)
     * @return The category name
     */
    std::string getCategoryForExtension(const std::string& extension) const;

    /**
     * @brief Check if the target directory is valid
     * @return true if directory exists and is accessible
     */
    bool isValidDirectory() const;

    /**
     * @brief Get the last error message
     * @return The last error that occurred
     */
    std::string getLastError() const;

private:
    std::filesystem::path target_directory_;
    std::vector<CategoryInfo> categories_;
    std::string last_error_;

    void initializeCategories();
    std::string normalizeExtension(const std::string& extension) const;
};

}  // namespace filesorter

#endif  // FILESORTER_FILESCANNER_HPP
