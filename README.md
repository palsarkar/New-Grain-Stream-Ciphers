The file ref-impl-new-grains.c provides the C code for the reference implementation of the new members of the Grain family of stream cipher proposals made in https://eprint.iacr.org/2025/2108 and https://arxiv.org/abs/2511.12981. 

The file basic-grains.c provide the C code for a basic implementation of the well known stream ciphers Grain v1 and Grain-128a. To obtain the executable for R80 compile using gcc -DR80 -o R80 ref-impl-new-grains.c Similarly for the other members of the Grain family.

Running the shell script new-grains.sh creates all the executables for the new members of the Grain family. Running the shell script basic-grains.sh creates the executables for Grain v1 and Grain-128a.

The executable R80 takes two command line inputs, namely the name of a file and the number of keystream bits that is to be generated. The file should be a text file with exactly two lines. The first line should provide the 80-bit key as a 
0-1 string, and the second line should provide the 64-bit IV also as a 0-1 string. The executable R80 writes to the standard output the generated keystream bits as a 0-1 string. The keystream bits are produced from the key and IV in the 
file as a 0-1 string. An example of the file is provided as key-IV-80.txt. The values of key and IV in this file may be changed to any desired string, and then R80 can be run on the file to obtain the corresponding keystream bits.

The operations of the other executables R128, W128, R192, W192, R256, W256 are similar to that of R80. Examples of the corresponding key-IV files are provided as key-IV-128.txt, key-IV-192.txt, and key-IV-256.txt.
