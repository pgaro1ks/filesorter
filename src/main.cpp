#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

namespace fs = std::filesystem;

class FileSorter {
public:
    FileSorter(const fs::path& directory, bool dryRun)
        : targetDir_(directory), dryRun_(dryRun) {
        initializeCategories();
    }

    void sort() {
        if (!fs::exists(targetDir_) || !fs::is_directory(targetDir_)) {
            std::cerr << "Error: " << targetDir_ << " is not a valid directory\n";
            return;
        }

        std::cout << (dryRun_ ? "[DRY RUN] " : "") << "Sorting files in: " << targetDir_ << "\n\n";

        std::vector<fs::path> filesToSort;
        for (const auto& entry : fs::directory_iterator(targetDir_)) {
            if (entry.is_regular_file()) {
                filesToSort.push_back(entry.path());
            }
        }

        if (filesToSort.empty()) {
            std::cout << "No files to sort.\n";
            return;
        }

        std::map<std::string, int> categoryCounts;
        for (const auto& file : filesToSort) {
            std::string ext = file.extension().string();
            if (!ext.empty() && ext[0] == '.') {
                ext = ext.substr(1);
            }
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

            std::string category = getCategory(ext);
            fs::path categoryDir = targetDir_ / category;
            fs::path newPath = categoryDir / file.filename();

            if (!dryRun_) {
                if (!fs::exists(categoryDir)) {
                    fs::create_directory(categoryDir);
                }
                if (fs::exists(newPath)) {
                    newPath = generateUniquePath(newPath);
                }
                fs::rename(file, newPath);
            }

            std::cout << file.filename() << " -> " << category << "/\n";
            categoryCounts[category]++;
        }

        std::cout << "\nSummary:\n";
        for (const auto& [category, count] : categoryCounts) {
            std::cout << "  " << category << ": " << count << " file(s)\n";
        }
        std::cout << "Total: " << filesToSort.size() << " file(s) " 
                  << (dryRun_ ? "would be " : "") << "sorted\n";
    }

private:
    fs::path targetDir_;
    bool dryRun_;
    std::map<std::string, std::set<std::string>> categories_;

    void initializeCategories() {
        categories_["images"] = {"jpg", "jpeg", "png", "gif", "bmp", "svg", "webp", "ico", "tiff", "raw"};
        categories_["documents"] = {"pdf", "doc", "docx", "txt", "rtf", "odt", "xls", "xlsx", "ppt", "pptx", "csv", "md"};
        categories_["audio"] = {"mp3", "wav", "flac", "aac", "ogg", "wma", "m4a", "opus"};
        categories_["video"] = {"mp4", "avi", "mkv", "mov", "wmv", "flv", "webm", "m4v", "mpeg"};
        categories_["archives"] = {"zip", "rar", "7z", "tar", "gz", "bz2", "xz", "iso"};
        categories_["code"] = {"cpp", "c", "h", "hpp", "py", "js", "ts", "java", "rs", "go", "rb", "php", "html", "css", "json", "xml", "yaml", "yml", "sh", "bash"};
    }

    std::string getCategory(const std::string& extension) {
        for (const auto& [category, extensions] : categories_) {
            if (extensions.count(extension) > 0) {
                return category;
            }
        }
        return "other";
    }

    fs::path generateUniquePath(const fs::path& path) {
        fs::path dir = path.parent_path();
        std::string stem = path.stem().string();
        std::string ext = path.extension().string();
        int counter = 1;
        fs::path newPath = path;
        while (fs::exists(newPath)) {
            newPath = dir / (stem + "_" + std::to_string(counter++) + ext);
        }
        return newPath;
    }
};

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [OPTIONS] <directory>\n\n"
              << "Options:\n"
              << "  --dry-run, -n    Preview changes without moving files\n"
              << "  --help, -h       Show this help message\n\n"
              << "Example:\n"
              << "  " << programName << " /path/to/folder\n"
              << "  " << programName << " --dry-run .\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    bool dryRun = false;
    std::string directory;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "--dry-run" || arg == "-n") {
            dryRun = true;
        } else if (directory.empty()) {
            directory = arg;
        } else {
            std::cerr << "Error: Unexpected argument: " << arg << "\n";
            return 1;
        }
    }

    if (directory.empty()) {
        std::cerr << "Error: No directory specified\n";
        printUsage(argv[0]);
        return 1;
    }

    FileSorter sorter(directory, dryRun);
    sorter.sort();

    return 0;
}