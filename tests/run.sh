#!/bin/bash

set -e

OBJS=objs
TESTS=tests

REPORT_NAME=TestReport.txt

catch2_main=tests-main.cpp
tests_main=tests-main

export SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &>/dev/null && pwd)
# echo $SCRIPT_DIR
pushd $SCRIPT_DIR > /dev/null

    compile_catch2() {
        # Only do this once!
        echo "Compiling catch2..."
        g++                      \
            -c ${catch2_main}    \
            -o ${OBJS}/catch2.o  \

    }

    compile_tests() {
        # Remove old objects
        rm objs/tests*.o 2>/dev/null || true

        echo "Compiling tests..."
        for f in ${TESTS}/*.cpp; do
            echo "    - Compiling $f..."
            GXX_OPTS=(
                -DCATCH2
                -c $f
                -o ${OBJS}/$(basename $f .cpp).o
                -I .
                # -I ../src/kernel
                -I ../src/Libraries
                # -I ../src/Libraries/LibC # Seems to override <sys/types.h>?
            )
            g++ "${GXX_OPTS[@]}"
        done
    }

    compile() {
        g++ ${OBJS}/*.o -o ${tests_main}
    }

    run() {
        echo "Running..."

        TEST_OPTS=(
            -o ${REPORT_NAME}
            --use-colour no
            --success
            --durations yes
        )

        TEST_OPTS_NO_REPORT=(
            --use-colour yes
        )

        # ./${tests_main} "${TEST_OPTS[@]}"
        ./${tests_main} "${TEST_OPTS_NO_REPORT[@]}"
    }

    remove() {
        echo "Removing..."
        rm ${tests_main}
    }

    # compile_catch2
    compile_tests
    compile
    run
    remove

popd > /dev/null
