#!/bin/bash

MODE=${1:-"debug"} # default: debug

if [ "$MODE" = "debug" ]; then
  gcc -o main main.c -DDEBUG
elif [ "$MODE" = "release" ]; then
  gcc -o main main.c -DRELEASE -O2
else
  echo "Modalità non valida. Usa: debug | release"
  exit 1
fi

./main "7+9+2"
