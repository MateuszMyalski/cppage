#include <iostream>
#include <ostream>

#include "rand.hpp"

int main(int argc, char *argv[]) {
    std::cout << "Hello World" << std::endl;

    CRand csprng = CRand();

    auto random_byte = csprng.generate();
    if (random_byte.has_value()) {
        printf("Random byte %x\r\n", *random_byte);

    } else {
        printf("Error %s\r\n", random_byte.error().data());
    }

    return 0;
}
