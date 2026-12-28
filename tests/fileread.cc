#include <fstream>
#include <string>
#include <iostream>
#include <filesystem>
#include <vector>
#include <iomanip>

int main(void) {
    std :: ifstream file("secret.txt", std :: ios :: binary);

    if(!file) {
        std :: cerr << "failed to open!\n";
        return 1; 
    }

    std :: uintmax_t size = std :: filesystem :: file_size("secret.txt");

    std :: vector<std :: byte> bytes(size);

    //std :: ifstream :: read()

    file.read(
        reinterpret_cast<char*>(bytes.data()), 
        size
    );

    for(const auto hex : bytes) 
       std::cout << std::hex << std::setw(2) << std::setfill('0') 
          << std::to_integer<int>(hex) << ' ';

    return 0;
}