#include <iostream>
#include <string>
#include "FileScanner.hpp"

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " <directory> [options]\n";
    std::cout << "Options:\n";
    std::cout << "  --dry-run    Show what would be done without moving files\n";
    std::cout << "  --help       Show this help message\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string arg1 = argv[1];
    if (arg1 == "--help" || arg1 == "-h") {
        printUsage(argv[0]);
        return 0;
    }
    
    fs::path targetDirectory = arg1;
    bool dryRun = false;
    
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--dry-run") {
            dryRun = true;
        }
    }
    
    if (!fs::exists(targetDirectory)) {
        std::cerr << "Error: Directory '" << targetDirectory << "' does not exist.\n";
        return 1;
    }
    
    if (!fs::is_directory(targetDirectory)) {
        std::cerr << "Error: '" << targetDirectory << "' is not a directory.\n";
        return 1;
    }
    
    FileScanner scanner;
    auto files = scanner.scan(targetDirectory);
    
    if (files.empty()) {
        std::cout << "No files found in directory.\n";
        return 0;
    }
    
    std::cout << "Found " << files.size() << " file(s):\n";
    if (dryRun) {
        std::cout << "[DRY RUN MODE]\n";
    }
    std::cout << "\n";
    
    for (const auto& file : files) {
        std::cout << "  " << file.path.filename().string() 
                  << " -> " << categoryToString(file.category) << "/\n";
    }
    
    return 0;
}
