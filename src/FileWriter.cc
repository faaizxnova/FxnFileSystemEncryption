#include "FileWriter.hh"
#include <fstream>
#include <iostream>

void ffxn :: writeFile(const std :: filesystem :: path & path, std :: span<const std :: byte> bytes) {
    std :: ofstream file(path, std :: ios :: binary);

    if(!file) {
        std :: cerr << "failed to open!\n";
        return; 
    }

    file.write(
        reinterpret_cast<const char *>(bytes.data()),
        static_cast<std :: streamsize>(bytes.size())
    );
}