#!/bin/bash
# Builds the game and runs it (Mac).   Type:  ./run.sh
cd "$(dirname "$0")"
rm -f game
clang++ -std=c++17 *.cpp -o game \
  -I/opt/homebrew/include -L/opt/homebrew/lib \
  -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
if [ -f game ]; then
  ./game
else
  echo ""
  echo "Build failed. Copy the errors above and ask for help."
fi
