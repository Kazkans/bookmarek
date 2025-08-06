# Bookmark Manager

A simple bookmark manager that bookmarks selected URL with description to an HTML file. It allows saving to categories and fast bookmarking without any fuss. No dependencies.

I created it after Firefox ditched Pocket because it gave a simple way to bookmark a site.

### Demo
![Bookmark Manager Demo](demo.gif)

### Usage
**Note**: This tool doesn't manage keyboard shortcuts. I use Microsoft PowerToys for that purpose.

```bash
# Add bookmark to current category
./bookmark general

# Add bookmark with custom category
./bookmark specific

# Change default category
./bookmark category
```

## Building

### Requirements
- Windows (uses Win32 API)
- C++20 compatible compiler (GCC, Clang, or MSVC)

### Compilation

#### MSYS2 MinGW64 (Recommended)
```bash
g++ main.cpp winui.cpp --std=c++23 -lgdi32 -lstdc++exp -mwindows
```

### File Structure
```
bookmark/
├── main.cpp      # Business logic (file I/O, HTML generation)
├── winui.cpp     # Platform-specific UI (Windows API)
├── winui.h       # Interface between components
└── README.md     # This file
```
## Porting
To port this app to other platforms, you only need to implement the `run_app` interface in `winui.h`:

```cpp
struct Pair {
    std::string url;
    std::string desc;
};

struct Pair run_app(int r, int g, int b);
```

**What `run_app` does:**
1. Simulates Ctrl+C to copy current selection to clipboard
2. Reads the clipboard text (URL)
3. Shows a colored popup dialog for user input (description)
4. Returns both URL and description as `Pair`
The rest of the code (file I/O, HTML generation) is platform-independent.

## Configuration
The application uses a `category.txt` file to store the current category. This file is created automatically if it doesn't exist.
HTML files are created in the executable directory.

