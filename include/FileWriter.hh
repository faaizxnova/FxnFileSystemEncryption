#ifndef FFXN_FILE_WRITER_HH
#define FFXN_FILE_WRITER_HH

#include <filesystem>
#include <span>

namespace ffxn {
    void writeFile(
        const std :: filesystem :: path & path,
        std :: span<const std :: byte> bytes 
    );
}

#endif