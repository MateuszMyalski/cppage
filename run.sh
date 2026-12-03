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
        make -C build
    ;;
    run)
        ./build/cppage
    ;;
    *)
        die "Invalid argument"
    ;;
esac
