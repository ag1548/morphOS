#!/bin/bash

set -e

binary_=main

export SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &>/dev/null && pwd)
# echo $SCRIPT_DIR
pushd $SCRIPT_DIR

    compile() {
        echo "Compiling..."
        g++ -o ${binary_} *.cpp
    }

    run() {
        echo "Running..."
        ./${binary_} > TestReport.txt
    }

    remove() {
        echo "Removing..."
        rm ${binary_}
    }

    compile
    run
    remove

popd
