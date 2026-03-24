# filesorter

A command-line tool that organizes files in a directory by moving them into categorized subdirectories based on their file extensions.

## Features

- Scans directories and identifies file extensions
- Creates categorized folders (images, documents, audio, video, archives, code, other)
- Supports dry-run mode to preview changes without moving files
- Recursive directory scanning option

## Installation

### Prerequisites

- C++17 compatible compiler (GCC 8+, Clang 7+, MSVC 2017+)
- CMake 3.14 or higher

### Build

```bash
mkdir build && cd build
cmake ..
make
```

Optionally install system-wide:

```bash
sudo make install
```

## Usage

```bash
# Sort files in current directory
filesorter .

# Sort files in a specific directory
filesorter /path/to/cluttered/folder

# Dry-run mode (preview without moving files)
filesorter --dry-run /path/to/folder

# Show help
filesorter --help
```

## Categories

| Category   | Extensions                                    |
|------------|-----------------------------------------------|
| images     | jpg, jpeg, png, gif, bmp, svg, webp, ico      |
| documents  | pdf, doc, docx, txt, rtf, odt, xls, xlsx, ppt |
| audio      | mp3, wav, flac, aac, ogg, wma, m4a            |
| video      | mp4, avi, mkv, mov, wmv, flv, webm            |
| archives   | zip, rar, 7z, tar, gz, bz2                    |
| code       | cpp, c, h, hpp, py, js, java, rs, go          |
| other      | everything else                               |

## License

MIT License