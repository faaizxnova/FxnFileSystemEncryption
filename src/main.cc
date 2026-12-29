#include <iostream>
#include "FileLoader.hh"
#include "FileWriter.hh"

int main(void) {
    try {
        std :: filesystem :: path path("binary.dat");
        std :: filesystem :: path newPath("output.dat");
        std::vector<std :: byte> bytes = ffxn :: loadFile(path);

        ffxn :: writeFile(newPath, bytes);

        // for(const auto hex : bytes) 
        //     std::cout << std::hex << std::setw(2) << std::setfill('0') 
        //         << std::to_integer<int>(hex) << ' ';

        // std :: cout << std :: endl;
    } catch(const std :: exception & ex) {
        std :: cerr << "FFXN error : " << ex.what();
        return 1;   
    }
    
    return 0;
}
