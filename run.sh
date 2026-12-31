#!/bin/sh

if gcc ./Computer.c -o ./Computer -lm; then
    ./Computer
fi
