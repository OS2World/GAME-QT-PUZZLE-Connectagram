# qtdata.sh - run on ArcaOS from a game folder that has wordlists/ and tools/:
# builds the word list tools and makes gamedata/<language>/words (and dice, if the game has them).
set -e
QT=/@unixroot/usr/lib/qt6
FLAGS="-std=c++17 -O2 -Zomf -march=i686 -mstackrealign -DQT_NO_IPV6 -DQT_NO_KEYWORDS -I$QT/include -I$QT/include/QtCore"
for tool in wordlist dice; do
  if [ -f tools/$tool.cpp ]; then
    g++ $FLAGS -Zhigh-mem -Zstack 0x2000 -o $tool.exe tools/$tool.cpp -L$QT/lib -lQt6Core_dll -lz -lpthread -lcx
  fi
done
for file in wordlists/*; do
  lang=${file##*/}
  ./wordlist.exe -l $lang -o gamedata/$lang/words $file
  if [ -f tools/dice.cpp ]; then ./dice.exe -b -d -o gamedata/$lang/dice gamedata/$lang/words; fi
  echo "data $lang"
done
