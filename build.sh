# gcc src/main.cpp -Wall -o test

EXE="microwave"

cmake .

make

./$EXE
