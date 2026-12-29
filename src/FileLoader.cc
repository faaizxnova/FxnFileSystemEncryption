#include "FileLoader.hh"

#include <fstream>
#include <iostream>
#include <stdexcept>

std :: vector<std :: byte> ffxn :: loadFile(const std :: filesystem :: path & path) {
    std :: ifstream file(path, std :: ios :: binary);
    std :: uintmax_t size = 0;

    if(!file) {
        std :: cerr << "failed to open!\n";
        throw std :: runtime_error("check the path is correct or not!\n");
    }

    try {
        size = std :: filesystem :: file_size(path);
    } catch (std::filesystem::filesystem_error const& ex) {
        std::cout << "what():  " << ex.what() << '\n'
                  << "path1(): " << ex.path1() << '\n'
                  << "path2(): " << ex.path2() << '\n'
                  << "code().value():    " << ex.code().value() << '\n'
                  << "code().message():  " << ex.code().message() << '\n'
                  << "code().category(): " << ex.code().category().name() << '\n';
    }


    std :: vector<std :: byte> bytes(size);

    file.read(
        reinterpret_cast<char*>(bytes.data()), 
        static_cast<std :: streamsize> (size)
    );
    

    if(file.gcount() != static_cast<std :: streamsize>(size)) {
        std :: cerr << "incomplete file read\n";
        throw std :: runtime_error("actual and reading bytes are not matching\n");
    }

    return bytes;
}