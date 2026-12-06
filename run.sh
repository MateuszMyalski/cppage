#!/usr/bin/env bash

die() {
    echo "$1" >&2
    exit 1
}

case $1 in
    rebuild)
        [ -e build ] && rm -rf build
        $0 prepare && $0 build
    ;;
    prepare)
        cmake -B build .
    ;;
    build)
        make -C build -j
    ;;
    run)
        ./build/cppage
    ;;
    format)
        clang-format --style=file src/* -i --sort-includes
    ;;
    age-sample)
        [ -e age-sample ] || mkdir age-sample
        rm -rf age-sample/*
        pushd age-sample
        age-keygen -o key.txt
        echo "Hello World!" > input.txt
        KEY=$(grep 'public key' key.txt | awk -F ': ' '{print $2}')
        age -r "$KEY" input.txt > output.txt.age
        age -r "$KEY" -a input.txt > output.txt.armored.age
        age --decrypt -i key.txt -o output.txt output.txt.age
        popd
    ;;
    *)
        [ -f build/cppage ]  && ./build/cppage || die "First build!"
    ;;
esac
