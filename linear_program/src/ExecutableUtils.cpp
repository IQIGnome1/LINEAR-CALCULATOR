#include "../inc/ExecutableUtils.h"

#include <filesystem>
#include <iostream>

// ============================================================================
// Function: getExecutableDir
// Description:
// - Determines the directory where the currently running executable is located.
// - This is useful for locating assets (like fonts, icons, configs) that are
//   placed relative to the executable.
//
// Platform-specific behavior:
// - On Windows: Uses GetModuleFileNameA to get the full path to the .exe
// - On macOS: Uses _NSGetExecutablePath (buffer size must be managed manually)
// - On Linux: Reads the symbolic link "/proc/self/exe" to get the path
//
// Returns:
// - std::filesystem::path to the directory containing the executable
// - Returns empty path if detection fails

#if defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#elif defined(__linux__)
#include <unistd.h>
#endif

std::filesystem::path getExecutableDir() {
#if defined(_WIN32)
    char buffer[MAX_PATH];
    DWORD length = GetModuleFileNameA(NULL, buffer, MAX_PATH);
    if (length == 0 || length == MAX_PATH)
        return {};
    return std::filesystem::path(buffer).parent_path();

#elif defined(__APPLE__)
    char buffer[1024];
    uint32_t size = sizeof(buffer);
    if (_NSGetExecutablePath(buffer, &size) != 0) {
        std::cerr << "Path too long\n";
        return {};
    }
    return std::filesystem::path(buffer).parent_path();

#elif defined(__linux__)
    char buffer[1024];
    ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (len == -1)
        return {};
    buffer[len] = '\0';
    return std::filesystem::path(buffer).parent_path();

#else
#error "Unsupported platform"
#endif
}