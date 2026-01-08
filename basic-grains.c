// Basic implementations of Grain-v1 and Grain-128a
// The shell file new-grains.sh compiles with the different options to create the images corresponding to the two grains.
// Written by Palash Sarkar


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// compile as gcc -DGrainv1 to obtain the implementation of Grainv1
// compile as gcc -DGrain128a to obtain the implementation of Grain128a

#ifdef Grainv1
#define kappa 80
#define v 64
#define kappa1 80
#define kappa2 80
#define a 6
#define n0 10
#define n1 3
#define p0 1
#define p1 7
#define q0 4
#define q1 0
unsigned char A[a] = {0,13,23,38,51,62};
unsigned char S0[n0] = {9,15,21,28,33,37,45,52,60,63};
unsigned char S1[n1] = {0,14,62};
unsigned char P0[p0] = {63};
unsigned char P1[p1] = {1,2,4,10,31,43,56};
unsigned char Q0[q0] = {3,25,46,64};
unsigned char Q1[1] = {0}; // this array is only a placeholder for compatibility with the OB function; since q1 is 0, this array is not used
unsigned char psi[p0+q0] = {0,1,2,3,4}; 

unsigned char key[kappa], IV[v];
unsigned char N[kappa1], L[kappa2];

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum = 0;
	sum = sum ^ input2g[0]; 
	sum = sum ^ input2g[2]; 
	sum = sum ^ input2g[3]; 
	sum = sum ^ input2g[4]; 
	sum = sum ^ input2g[5]; 
	sum = sum ^ input2g[6]; 
	sum = sum ^ input2g[7]; 
	sum = sum ^ input2g[8]; 
	sum = sum ^ (input2g[8]&input2g[9]); 
	sum = sum ^ (input2g[4]&input2g[5]); 
	sum = sum ^ (input2g[0]&input2g[1]); 
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]); 
	sum = sum ^ (input2g[2]&input2g[3]&input2g[4]); 
	sum = sum ^ (input2g[0]&input2g[3]&input2g[6]&input2g[9]); 
	sum = sum ^ (input2g[4]&input2g[5]&input2g[7]&input2g[8]); 
	sum = sum ^ (input2g[1]&input2g[2]&input2g[8]&input2g[9]); 
	sum = sum ^ (input2g[5]&input2g[6]&input2g[7]&input2g[8]&input2g[9]); 
	sum = sum ^ (input2g[0]&input2g[1]&input2g[2]&input2g[3]&input2g[4]); 
	sum = sum ^ (input2g[2]&input2g[3]&input2g[4]&input2g[5]&input2g[6]&input2g[7]); 
	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char sum = 0;
	sum = sum ^ input2h[1];
	sum = sum ^ input2h[4];
	sum = sum ^ (input2h[0]&input2h[3]);
	sum = sum ^ (input2h[2]&input2h[3]);
	sum = sum ^ (input2h[3]&input2h[4]);
	sum = sum ^ (input2h[0]&input2h[1]&input2h[2]);
	sum = sum ^ (input2h[0]&input2h[2]&input2h[3]);
	sum = sum ^ (input2h[0]&input2h[2]&input2h[4]);
	sum = sum ^ (input2h[1]&input2h[2]&input2h[4]);
	sum = sum ^ (input2h[2]&input2h[3]&input2h[4]);

	return sum;
}

void load(void) {

	unsigned int i;

	for(i=0;i<kappa1;i++) N[i] = key[i];
	for(i=0;i<v;i++) L[i] = IV[i];
	for(i=v;i<kappa2;i++) L[i] = 1;
}
#endif

#ifdef Grain128a
#define kappa 128
#define v 96
#define kappa1 128
#define kappa2 128
#define a 6
#define n0 24
#define n1 5
#define p0 2
#define p1 7
#define q0 7
#define q1 1
unsigned char A[a] = {0,7,38,70,81,96};
unsigned char S0[n0] = {3,67,11,13,17,18,27,59,40,48,61,65,68,84,88,92,93,95,22,24,25,70,78,82};
unsigned char S1[n1] = {0,26,56,91,96};
unsigned char P0[p0] = {12,95};
unsigned char P1[p1] = {2,15,36,45,64,73,89};
unsigned char Q0[q0] = {8,13,20,42,60,79,94};
unsigned char Q1[q1] = {93};
unsigned char psi[p0+q0] = {7,0,1,2,8,3,4,5,6};

unsigned char key[kappa], IV[v];
unsigned char N[kappa1], L[kappa2];

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<14;i=i+2) sum = sum ^ (input2g[i]&input2g[i+1]);
	sum = sum ^ (input2g[14]&input2g[15]&input2g[16]&input2g[17]);
	sum = sum ^ (input2g[18]&input2g[19]&input2g[20]);
	sum = sum ^ (input2g[21]&input2g[22]&input2g[23]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, sum=0;
	
	sum = sum ^ (input2h[0]&input2h[1]);
	sum = sum ^ (input2h[2]&input2h[3]);
	sum = sum ^ (input2h[4]&input2h[5]);
	sum = sum ^ (input2h[6]&input2h[7]);
	sum = sum ^ (input2h[0]&input2h[4]&input2h[8]);

	return sum;
}

void load(void) {

	unsigned int i;

	for(i=0;i<kappa1;i++) N[i] = key[i];
	for(i=0;i<v;i++) L[i] = IV[i];
	for(i=v;i<kappa2-1;i++) L[i] = 1; 
	L[kappa2-1]=0;
}

#endif

unsigned char OB(unsigned char *NFSRstate, unsigned char *LFSRstate) {

	unsigned char i, sum, temp[p0+q0], input2h[p0+q0];

	for(i=0;i<p0;i++) temp[i] = NFSRstate[P0[i]];
	for(i=0;i<q0;i++) temp[p0+i] = LFSRstate[Q0[i]];
	for(i=0;i<p0+q0;i++) input2h[i] = temp[psi[i]];

	sum = h(input2h); 
	for(i=0;i<p1;i++) sum = sum ^ NFSRstate[P1[i]]; 
	for(i=0;i<q1;i++) sum = sum ^ LFSRstate[Q1[i]]; 

	return sum;
}

void NS(unsigned char *NFSRstate, unsigned char *LFSRstate) {

        unsigned char i,sum,lambda0,input2g[n0];

	lambda0 = LFSRstate[0];
        sum = 0; for(i=0;i<a;i++) sum = sum ^ LFSRstate[A[i]];
        for(i=0;i<kappa2-1;i++) LFSRstate[i] = LFSRstate[i+1];
        LFSRstate[kappa2-1] = sum;

	for(i=0;i<n0;i++) input2g[i] = NFSRstate[S0[i]];
	sum = g(input2g); for(i=0;i<n1;i++) sum = sum ^ NFSRstate[S1[i]];
        for(i=0;i<kappa1-1;i++) NFSRstate[i] = NFSRstate[i+1];
        NFSRstate[kappa1-1] = sum^lambda0;
}

void NSI(unsigned char *NFSRstate, unsigned char *LFSRstate) {

        unsigned char i,sum1,sum2,lambda0,input2g[n0],kbit;

	kbit = OB(NFSRstate,LFSRstate);

	lambda0 = LFSRstate[0];

	for(i=0;i<n0;i++) input2g[i] = NFSRstate[S0[i]];
	sum2 = g(input2g); for(i=0;i<n1;i++) sum2 = sum2 ^ NFSRstate[S1[i]];
        for(i=0;i<kappa1-1;i++) NFSRstate[i] = NFSRstate[i+1];
        NFSRstate[kappa1-1] = sum2^lambda0^kbit;

        sum1 = 0; for(i=0;i<a;i++) sum1 = sum1 ^ LFSRstate[A[i]];
        for(i=0;i<kappa2-1;i++) LFSRstate[i] = LFSRstate[i+1];
        LFSRstate[kappa2-1] = sum1^kbit;
}

void printStr(unsigned char *str, unsigned int len) {

	unsigned int i;
	for(i=0;i<len;i++) printf("%u",str[i]); printf("\n");
}

unsigned int getWt(unsigned char *str, unsigned int len) {
	unsigned int i, cnt=0;
	for(i=0;i<len;i++) if (str[i] == 1) cnt++;
	return cnt;
}

int main(unsigned int argc, unsigned char **argv) {

	unsigned int i,j,nbits;
	unsigned char bin[4], fname[80], ksbit, *ksbitstream;
	FILE *fp;

	if (argc != 3) {printf("Usage %s <key-IV-file> <nbits>\n",argv[0]); exit(1);}
	fp = (FILE *)fopen(argv[1],"r");
	if (fp == NULL) {printf("Cannot open %s for reading\n",argv[1]); exit(1);}
	// In the key-IV-file, the first line should have the kappa-bit key, and the second line should have the v-bit IV
	fscanf(fp,"%s\n",key); for(i=0;i<kappa;i++) key[i] = key[i] - '0'; // read key from file as key[0..kappa-1]
	fscanf(fp,"%s\n",IV); for(i=0;i<v;i++) IV[i] = IV[i] - '0'; // read IV from file as IV[0..v-1]
	nbits = (unsigned int) atoi(argv[2]); // number of keystream bits to be generated
	ksbitstream = (unsigned char *)calloc(nbits,sizeof(unsigned char)); // array to store the generated keystream bits


	load(); // load key and IV suitably padded into N and L

	for(i=0;i<2*kappa1;i++) NSI(N,L); // initialisation phase

	// keystream generation phase
	ksbitstream[0] = OB(N,L);
	for(i=1;i<nbits;i++) {
		NS(N,L);
		ksbitstream[i] = OB(N,L);
	}
	for(i=0;i<nbits;i++) printf("%u",ksbitstream[i]); printf("\n");
	printf("Weight of the keystream: %u\n", getWt(ksbitstream,nbits));


	return 0;
}

