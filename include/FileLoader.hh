#ifndef FFXN_FILE_LOADER_HH
#define FFXN_FILE_LOADER_HH

#include <vector>
#include <filesystem>
#include <cstddef>

namespace ffxn {
    std :: vector<std :: byte> loadFile(
        const std :: filesystem :: path & path
    );
}

#endif