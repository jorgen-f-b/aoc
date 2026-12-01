#!/bin/bash

input=""
if [[ "$1" == "-example" ]]; then
    input="../example.txt"
elif [[ "$1" == "-input" ]]; then
    input="../input.txt"
else
    echo "Error: missing input type (-example, -input)"
    exit 1
fi

if [[ -z "$2" ]]; then
    echo "Error: missing folder to run"
    exit 1
fi

pushd $2 > /dev/null

gcc main.c -o main -lm
./main $input
rm main

popd > /dev/null
