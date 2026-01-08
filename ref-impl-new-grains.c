// Reference implementation of the new members of the Grain family of stream ciphers proposed as part of https://eprint.iacr.org/2025/2108 and https://arxiv.org/abs/2511.12981
// The shell file new-grains.sh compiles with the different options to create the images corresponding to the different new Grains.
// Written by Palash Sarkar


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// compile as gcc -DR80 to obtain the implementation of R-80
// compile as gcc -DR128 to obtain the implementation of R-128
// compile as gcc -DW128 to obtain the implementation of W-128
// compile as gcc -DR192 to obtain the implementation of R-192
// compile as gcc -DW192 to obtain the implementation of W-192
// compile as gcc -DR256 to obtain the implementation of R-256
// compile as gcc -DW256 to obtain the implementation of W-256

#ifdef R80
#define kappa 80
#define v 64
#define kappa1 80
#define kappa2 80
#define a 6
#define n0 10
#define n1 3
#define p0 3
#define p1 6
#define q0 4
#define q1 1
unsigned char A[a] = {0,3,15,51,61,64};
unsigned char S0[n0] = {7,13,19,25,31,61,55,49,43,37};
unsigned char S1[n1] = {0,54,57};
unsigned char P0[p0] = {15,16,39};
unsigned char P1[p1] = {1,2,3,4,5,6};
unsigned char Q0[q0] = {5,12,16,19};
unsigned char Q1[q1] = {11};
unsigned char psi[p0+q0] = {3,0,4,1,5,2,6}; 

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum = 0;
	for(i=0;i<5;i++) sum = sum ^ (input2g[i]&input2g[i+5]);
	sum = sum ^ (input2g[0]&input2g[1]&input2g[2]&input2g[3]&input2g[5]&input2g[6]&input2g[7]);
	sum = sum ^ (input2g[0]&input2g[1]&input2g[8]&input2g[9]);
	sum = sum ^ (input2g[2]&input2g[3]&input2g[9]);
	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char sum = 0;
	sum = sum ^ (input2h[3]&input2h[0]&input2h[1]&input2h[2]);
	sum = sum ^ (input2h[3]&input2h[0]&input2h[1]);
	sum = sum ^ (input2h[3]&input2h[1]&input2h[2]);
	sum = sum ^ (input2h[3]&input2h[2]);
	sum = sum ^ (input2h[3]);
	sum = sum ^ (input2h[4]&input2h[0]&input2h[1]&input2h[2]);
	sum = sum ^ (input2h[4]&input2h[0]);
	sum = sum ^ (input2h[4]&input2h[1]&input2h[2]);
	sum = sum ^ (input2h[4]&input2h[1]);
	sum = sum ^ (input2h[4]);
	sum = sum ^ (input2h[5]&input2h[0]);
	sum = sum ^ (input2h[5]&input2h[1]&input2h[2]);
	sum = sum ^ (input2h[6]&input2h[0]&input2h[1]);
	sum = sum ^ (input2h[6]&input2h[1]);
	sum = sum ^ (input2h[6]&input2h[2]);

	return sum;
}
#endif

#ifdef R128
#define kappa 128
#define v 96
#define kappa1 128
#define kappa2 128
#define a 6
#define n0 24
#define n1 5
#define p0 5
#define p1 4
#define q0 5
#define q1 4
unsigned char A[a] = {0,20,31,74,82,96};
unsigned char S0[n0] = {5,9,13,17,21,25,29,33,37,41,45,49,97,93,89,85,81,77,73,69,65,61,57,53};
unsigned char S1[n1] = {0,36, 55, 71, 91};
unsigned char P0[p0] = {6, 31, 39, 50, 67};
unsigned char P1[p1] = {1,2,3,4};
unsigned char Q0[q0] = {1, 12, 38, 87, 97};
unsigned char Q1[q1] = {5, 10, 30, 85};
unsigned char psi[p0+q0] = {0,1,2,3,4,5,6,7,8};

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<12;i++) sum = sum ^ (input2g[i]&input2g[i+12]);
	sum = sum ^ input2g[0];
	sum = sum ^ (input2g[1]&input2g[2]);
	sum = sum ^ (input2g[3]&input2g[4]&input2g[5]);
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]&input2g[9]&input2g[10]&input2g[11]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, sum=0;
	
	for(i=0;i<5;i++) sum = sum ^ (input2h[i]&input2h[i+5]);
	sum = sum ^ (input2h[0]&input2h[1]&input2h[2]&input2h[3]&input2h[4]);

	return sum;
}

#endif

#ifdef W128
#define kappa 128
#define v 96
#define kappa1 128
#define kappa2 112
#define a 6
#define n0 24
#define n1 5
#define p0 5
#define p1 4
#define q0 5
#define q1 4
unsigned char A[a] = {0,19,28,38,69,80};
unsigned char S0[n0] = {5,9,13,17,21,25,29,33,37,41,45,49,97,93,89,85,81,77,73,69,65,61,57,53};
unsigned char S1[n1] = {0,28, 54, 67, 68};
unsigned char P0[p0] = {11, 26, 30, 44, 76};
unsigned char P1[p1] = {1,2,3,4};
unsigned char Q0[q0] = {11, 36, 56, 73, 76};
unsigned char Q1[q1] = {13, 31, 39, 77};
unsigned char psi[p0+q0] = {0,1,2,3,4,5,6,7,8};

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<12;i++) sum = sum ^ (input2g[i]&input2g[i+12]);
	sum = sum ^ input2g[0];
	sum = sum ^ (input2g[1]&input2g[2]);
	sum = sum ^ (input2g[3]&input2g[4]&input2g[5]);
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]&input2g[9]&input2g[10]&input2g[11]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, sum=0;
	
	for(i=0;i<5;i++) sum = sum ^ (input2h[i]&input2h[i+5]);
	sum = sum ^ (input2h[0]&input2h[1]&input2h[2]&input2h[3]&input2h[4]);

	return sum;
}
#endif

#ifdef R192
#define kappa 192
#define v 128
#define kappa1 192
#define kappa2 192
#define a 6
#define n0 30
#define n1 7
#define p0 7
#define p1 5
#define q0 8
#define q1 5
unsigned char A[a] = {0,61,69,74,113,160};
unsigned char S0[n0] = {6, 11, 16, 21, 26, 31, 36, 41, 46, 51, 56, 61, 66, 71, 76, 151, 146, 141, 136, 131, 126, 121, 116, 111, 106, 101, 96, 91, 86, 81};
unsigned char S1[n1] = {0,22, 68, 75, 82, 89, 129};
unsigned char P0[p0] = {35, 69, 83, 88, 98, 104, 150};
unsigned char P1[p1] = {1,2,3,4,5};
unsigned char Q0[q0] = {1, 26, 57, 77, 83, 103, 116, 127};
unsigned char Q1[q1] = {60, 75, 101, 122, 123};
unsigned char psi[p0+q0] = {7,0,8,1,9,2,3,4,5,6,10,11,12,13,14};

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<15;i++) sum = sum ^ (input2g[i]&input2g[i+12]);
	sum = sum ^ input2g[0];
	sum = sum ^ (input2g[1]&input2g[2]);
	sum = sum ^ (input2g[3]&input2g[4]&input2g[5]);
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]&input2g[9]);
	sum = sum ^ (input2g[10]&input2g[11]&input2g[12]&input2g[13]&input2g[14]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, h5=0, sum=0;
	
	h5 = h5 ^ input2h[2];
	h5 = h5 ^ input2h[3];
	h5 = h5 ^ (input2h[0]&(input2h[2]^input2h[4]));
	h5 = h5 ^ (input2h[1]&(input2h[2]^input2h[3]));
	h5 = h5 ^ (input2h[0]&input2h[1]&(input2h[2]^input2h[3]^input2h[4]));

	for(i=5;i<10;i++) sum = sum ^ (input2h[i]&input2h[i+5]);
	sum = sum ^ (input2h[5]&input2h[6]&input2h[7]&input2h[8]&input2h[9]);

	return h5^sum;
}
#endif

#ifdef W192
#define kappa 192
#define v 128
#define kappa1 192
#define kappa2 160
#define a 6
#define n0 30
#define n1 7
#define p0 7
#define p1 5
#define q0 8
#define q1 5
unsigned char A[a] = {0,18,84,103,116,128};
unsigned char S0[n0] = {6, 11, 16, 21, 26, 31, 36, 41, 46, 51, 56, 61, 66, 71, 76, 151, 146, 141, 136, 131, 126, 121, 116, 111, 106, 101, 96, 91, 86, 81};
unsigned char S1[n1] = {0,43, 53, 72, 75, 123, 140};
unsigned char P0[p0] = {30, 54, 58, 80, 112, 156, 160};
unsigned char P1[p1] = {1,2,3,4,5};
unsigned char Q0[q0] = {10, 43, 51, 91, 96, 110, 111, 127};
unsigned char Q1[q1] = {8, 26, 108, 113, 115};
unsigned char psi[p0+q0] = {7,0,8,1,9,2,3,4,5,6,10,11,12,13,14};

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<15;i++) sum = sum ^ (input2g[i]&input2g[i+12]);
	sum = sum ^ input2g[0];
	sum = sum ^ (input2g[1]&input2g[2]);
	sum = sum ^ (input2g[3]&input2g[4]&input2g[5]);
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]&input2g[9]);
	sum = sum ^ (input2g[10]&input2g[11]&input2g[12]&input2g[13]&input2g[14]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, h5=0, sum=0;
	
	h5 = h5 ^ input2h[2];
	h5 = h5 ^ input2h[3];
	h5 = h5 ^ (input2h[0]&(input2h[2]^input2h[4]));
	h5 = h5 ^ (input2h[1]&(input2h[2]^input2h[3]));
	h5 = h5 ^ (input2h[0]&input2h[1]&(input2h[2]^input2h[3]^input2h[4]));

	for(i=5;i<10;i++) sum = sum ^ (input2h[i]&input2h[i+5]);
	sum = sum ^ (input2h[5]&input2h[6]&input2h[7]&input2h[8]&input2h[9]);

	return h5^sum;
}
#endif

#ifdef R256
#define kappa 256
#define v 128
#define kappa1 256
#define kappa2 256
#define a 6
#define n0 36
#define n1 9
#define p0 9
#define p1 6
#define q0 10
#define q1 6
unsigned char A[a] = {0,53,118,180,210,224};
unsigned char S0[n0] = {7,13,19,25,31,37,43,49,55,61,67,73,79,85,91,97,103,109,217,211,205,199,193,187,181,175,169,163,157,151,145,139,133,127,121,115};
unsigned char S1[n1] = {0,16, 26, 83, 84, 92, 134, 160, 192};
unsigned char P0[p0] = {8, 74, 99, 131, 135, 136, 144, 189, 218};
unsigned char P1[p1] = {1,2,3,4,5,6};
unsigned char Q0[q0] = {1, 11, 61, 110, 131, 133, 170, 198, 208, 218};
unsigned char Q1[q1] = {66, 74, 90, 97, 124, 193};
unsigned char psi[p0+q0] = {9,0,10,1,11,2,3,4,5,6,7,8,12,13,14,15,16,17,18};

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<18;i++) sum = sum ^ (input2g[i]&input2g[i+12]);
	sum = sum ^ input2g[0];
	sum = sum ^ (input2g[1]&input2g[2]);
	sum = sum ^ (input2g[3]&input2g[4]&input2g[5]);
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]&input2g[9]);
	sum = sum ^ (input2g[10]&input2g[11]&input2g[12]&input2g[13]&input2g[14]&input2g[15]&input2g[16]&input2g[17]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, h5=0, sum=0;
	
	h5 = h5 ^ input2h[2];
	h5 = h5 ^ input2h[3];
	h5 = h5 ^ (input2h[0]&(input2h[2]^input2h[4]));
	h5 = h5 ^ (input2h[1]&(input2h[2]^input2h[3]));
	h5 = h5 ^ (input2h[0]&input2h[1]&(input2h[2]^input2h[3]^input2h[4]));

	for(i=5;i<12;i++) sum = sum ^ (input2h[i]&input2h[i+5]);
	sum = sum ^ (input2h[5]&input2h[6]&input2h[7]&input2h[8]&input2h[9]&input2h[10]&input2h[11]);

	return h5^sum;
}
#endif

#ifdef W256
#define kappa 256
#define v 128
#define kappa1 256
#define kappa2 208
#define a 6
#define n0 36
#define n1 9
#define p0 9
#define p1 6
#define q0 10
#define q1 6
unsigned char A[a] = {0,39,44,94,173,176};
unsigned char S0[n0] = {7,13,19,25,31,37,43,49,55,61,67,73,79,85,91,97,103,109,217,211,205,199,193,187,181,175,169,163,157,151,145,139,133,127,121,115};
unsigned char S1[n1] = {0,17, 38, 41, 89, 132, 146, 186, 190};
unsigned char P0[p0] = {8, 72, 75, 99, 128, 176, 188, 212, 215};
unsigned char P1[p1] = {1,2,3,4,5,6};
unsigned char Q0[q0] = {22, 53, 54, 73, 82, 86, 99, 143, 148, 167};
unsigned char Q1[q1] = {8, 70, 118, 151, 157, 171};
unsigned char psi[p0+q0] = {9,0,10,1,11,2,3,4,5,6,7,8,12,13,14,15,16,17,18};

unsigned char g(unsigned char *input2g) {

	unsigned char i, sum=0;

	for(i=0;i<18;i++) sum = sum ^ (input2g[i]&input2g[i+12]);
	sum = sum ^ input2g[0];
	sum = sum ^ (input2g[1]&input2g[2]);
	sum = sum ^ (input2g[3]&input2g[4]&input2g[5]);
	sum = sum ^ (input2g[6]&input2g[7]&input2g[8]&input2g[9]);
	sum = sum ^ (input2g[10]&input2g[11]&input2g[12]&input2g[13]&input2g[14]&input2g[15]&input2g[16]&input2g[17]);

	return sum;
}

unsigned char h(unsigned char *input2h) {

	unsigned char i, h5=0, sum=0;
	
	h5 = h5 ^ input2h[2];
	h5 = h5 ^ input2h[3];
	h5 = h5 ^ (input2h[0]&(input2h[2]^input2h[4]));
	h5 = h5 ^ (input2h[1]&(input2h[2]^input2h[3]));
	h5 = h5 ^ (input2h[0]&input2h[1]&(input2h[2]^input2h[3]^input2h[4]));

	for(i=5;i<12;i++) sum = sum ^ (input2h[i]&input2h[i+5]);
	sum = sum ^ (input2h[5]&input2h[6]&input2h[7]&input2h[8]&input2h[9]&input2h[10]&input2h[11]);

	return h5^sum;
}
#endif

unsigned char key[kappa], IV[v];
unsigned char N[kappa1], L[kappa2];

unsigned char OB(unsigned char *NFSRstate, unsigned char *LFSRstate) {

	unsigned char i, sum, temp[p0+q0], input2h[p0+q0];


	for(i=0;i<p0;i++) temp[i] = NFSRstate[P0[i]];
	for(i=0;i<q0;i++) temp[p0+i] = LFSRstate[Q0[i]];
	for(i=0;i<p0+q0;i++) input2h[i] = temp[psi[i]];

	sum = h(input2h); 

	for(i=0;i<q1;i++) sum = sum ^ LFSRstate[Q1[i]]; 
	for(i=0;i<p1;i++) sum = sum ^ NFSRstate[P1[i]]; 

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

void NSIG(unsigned char *NFSRstate, unsigned char *LFSRstate) {

        unsigned char i,sum1,sum2,lambda0,input2g[n0],kbit;

	kbit = OB(NFSRstate,LFSRstate);

	lambda0 = LFSRstate[0];

	for(i=0;i<n0;i++) input2g[i] = NFSRstate[S0[i]];
	sum2 = g(input2g); for(i=0;i<n1;i++) sum2 = sum2 ^ NFSRstate[S1[i]];
        for(i=0;i<kappa1-1;i++) NFSRstate[i] = NFSRstate[i+1];
        NFSRstate[kappa1-1] = sum2^lambda0^kbit;

        sum1 = 0; for(i=0;i<a;i++) sum1 = sum1 ^ LFSRstate[A[i]];
        for(i=0;i<kappa2-1;i++) LFSRstate[i] = LFSRstate[i+1];
        LFSRstate[kappa2-1] = sum1^sum2^lambda0^kbit;
}

void load(void) {

	unsigned int i;

	for(i=0;i<kappa1;i++) N[i] = key[i];
	for(i=0;i<v;i++) L[i] = IV[i];
	for(i=v;i<kappa2;i=i+2) {L[i] = 1; L[i+1] = 0;}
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

void printParams(void) {

	unsigned char i;
	 
	printf("************************************************************\n");
	printf("kappa = %u\n",kappa);
	printf("v = %u\n",v);
	printf("kappa1 = %u\n",kappa1);
	printf("kappa2 = %u\n",kappa2);
	printf("a = %u\n",a);
	printf("n0 = %u\n",n0);
	printf("n1 = %u\n",n1);
	printf("p0 = %u\n",p0);
	printf("p1 = %u\n",p1);
	printf("q0 = %u\n",q0);
	printf("q1 = %u\n",q1);
	printf("A: "); for(i=0;i<a;i++) printf("%u ",A[i]); printf("\n");
	printf("S0: "); for(i=0;i<n0;i++) printf("%u ",S0[i]); printf("\n");
	printf("S1: "); for(i=0;i<n1;i++) printf("%u ",S1[i]); printf("\n");
	printf("P0: "); for(i=0;i<p0;i++) printf("%u ",P0[i]); printf("\n");
	printf("P1: "); for(i=0;i<p1;i++) printf("%u ",P1[i]); printf("\n");
	printf("Q0: "); for(i=0;i<q0;i++) printf("%u ",Q0[i]); printf("\n");
	printf("Q1: "); for(i=0;i<q1;i++) printf("%u ",Q1[i]); printf("\n");
	printf("************************************************************\n");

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

	// printParams();

	load(); // load key and IV suitably padded into N and L

	for(i=0;i<2*kappa1;i++) NSIG(N,L); // initialisation phase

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

