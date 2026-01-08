# compile the file basic-grain.c with different options to obtain the implementations of Grain v1 and Grain-128a
gcc -DGrainv1 -o Grainv1  basic-grains.c 
gcc -DGrain128a -o Grain128a  basic-grains.c 
