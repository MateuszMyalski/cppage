cmake_minimum_required(VERSION 3.28)
project(cppage)

add_executable(cppage
    src/main.cpp
    src/csprng_openssl.cpp
    src/hmac_openssl.cpp
)

target_include_directories(cppage PUBLIC
    openssl/openssl-0.9.8k/include
)

target_compile_options(cppage PUBLIC
    -Werror
    -Wall
    -std=c++23
)

target_link_libraries(cppage PUBLIC
    ssl
    crypto
)
