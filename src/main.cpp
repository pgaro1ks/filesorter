#include <iostream>
#include <string>

#include "FileScanner.hpp"

void printUsage(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " <directory> [options]\n"
              << "\n"
              << "Options:\n"
              << "  --dry-run    Show what would be done without moving files\n"
              << "  --help       Show this help message\n"
              << "\n"
              << "Example:\n"
              << "  " << program_name << " ~/Downloads --dry-run\n";
}

void printResults(const std::vector<filesorter::FileOperation>& operations, bool dry_run) {
    if (operations.empty()) {
        std::cout << "No files to organize.\n";
        return;
    }
    
    std::cout << (dry_run ? "[DRY RUN] " : "") << "File operations:\n";
    std::cout << std::string(50, '-') << "\n";
    
    int success_count = 0;
    int failure_count = 0;
    
    for (const auto& op : operations) {
        std::cout << op.source.filename().string()
                  << " -> " << op.destination.parent_path().filename().string() << "/";
        
        if (op.success) {
            std::cout << " [OK]\n";
            ++success_count;
        } else {
            std::cout << " [FAILED: " << op.error_message << "]\n";
            ++failure_count;
        }
    }
    
    std::cout << std::string(50, '-') << "\n";
    std::cout << "Total: " << operations.size() << " files";
    
    if (failure_count > 0) {
        std::cout << " (" << failure_count << " failed)";
    }
    
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::string directory;
    bool dry_run = false;
    
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "--dry-run" || arg == "-n") {
            dry_run = true;
        } else if (directory.empty()) {
            directory = arg;
        } else {
            std::cerr << "Error: Unexpected argument '" << arg << "'\n";
            return 1;
        }
    }
    
    if (directory.empty()) {
        std::cerr << "Error: No directory specified\n";
        printUsage(argv[0]);
        return 1;
    }
    
    filesorter::FileScanner scanner(directory);
    
    if (!scanner.isValidDirectory()) {
        std::cerr << "Error: " << scanner.getLastError() << "\n";
        return 1;
    }
    
    std::cout << "Scanning directory: " << directory << "\n\n";
    
    auto operations = scanner.organize(dry_run);
    
    if (!scanner.getLastError().empty()) {
        std::cerr << "Warning: " << scanner.getLastError() << "\n";
    }
    
    printResults(operations, dry_run);
    
    return 0;
}
