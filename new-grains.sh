# compile the file ref-impl-new-grains.c with different options to obtain the implementations of the new members of the Grain family of stream ciphers
gcc -DR80 -o R80  ref-impl-new-grains.c 
gcc -DR128 -o R128  ref-impl-new-grains.c 
gcc -DW128 -o W128  ref-impl-new-grains.c 
gcc -DR192 -o R192  ref-impl-new-grains.c 
gcc -DW192 -o W192  ref-impl-new-grains.c 
gcc -DR256 -o R256  ref-impl-new-grains.c 
gcc -DW256 -o W256  ref-impl-new-grains.c 
