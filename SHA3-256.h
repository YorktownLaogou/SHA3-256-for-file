#pragma once
#include <stdio.h>

using LANE_1600 = unsigned _int64;
using STATE_1600 = LANE_1600[5][5];





unsigned _int64 lane_rotl(LANE_1600 value, unsigned int shift)
{
	if (shift == 0) return value;
	return (value << shift) | (value >> (64 - shift));
}
inline int mod(int a, int b)
{
	int iTemp = a % b;
	if (iTemp < 0)
	{
		return b + iTemp;
	}
	return iTemp;
}





int KECAK_p_Permutation[7][3]={
	{25  , 1 , 0},
	{50  , 2 , 1},
	{100 , 4 , 2},
	{200 , 8 , 3},
	{400 , 16, 4},
	{800 , 32, 5},
	{1600, 64, 6}

};
unsigned int OffsetsOfRoh[5][5] = {
	{0 , 1 , 62, 28, 27},
	{36, 44, 6 , 55, 20},
	{3 , 10, 43, 25, 39},
	{41, 45, 15, 21, 8 },
	{18, 2 , 61, 56, 14}
};
unsigned _int64 RC[24] = {
	0x0000000000000001ULL,
	0x0000000000008082ULL,
	0x800000000000808aULL,
	0x8000000080008000ULL,
	0x000000000000808bULL,
	0x0000000080000001ULL,
	0x8000000080008081ULL,
	0x8000000000008009ULL,
	0x000000000000008aULL,
	0x0000000000000088ULL,
	0x0000000080008009ULL,
	0x000000008000000aULL,
	0x000000008000808bULL,
	0x800000000000008bULL,
	0x8000000000008089ULL,
	0x8000000000008003ULL,
	0x8000000000008002ULL,
	0x8000000000000080ULL,
	0x000000000000800aULL,
	0x800000008000000aULL,
	0x8000000080008081ULL,
	0x8000000000008080ULL,
	0x0000000080000001ULL,
	0x8000000080008008ULL
};





void bitWrite(void* data, int bitIndex, int value)
{
	int byteIndex = bitIndex / 8;
	int bitOffset = bitIndex % 8;
	if (value) 
	{
		((unsigned char*) data)[byteIndex] |= (1 << bitOffset);
	}
	else 
	{
		((unsigned char*) data)[byteIndex] &= ~(1 << bitOffset);
	}
}
int Uceil(float num)
{
	return (num > (int)num) ? num + 1 : num;
}





int State1600_theta(STATE_1600& A)
{	
	// (1
	unsigned _int64 MatrixC[5] = {0};
	for(int X = 0 ; X < 5 ; X++)
	{
		MatrixC[X] = A[0][X] ^ A[1][X] ^ A[2][X] ^ A[3][X] ^ A[4][X];
	}

	// (2
	unsigned _int64 MatrixD[5] = { 0 };
	for (int X = 0; X < 5; X++)
	{
		MatrixD[X] = MatrixC[mod(X - 1, 5)] ^ lane_rotl(MatrixC[mod(X + 1, 5)], 1);
	}


	// (3
	for (int y = 0; y < 5; y++)
	{
		for (int x = 0; x < 5; x++)
		{
			A[y][x] ^= MatrixD[x];	
		}
	}

	// (4 输出
	return 1;
}
int State1600_Rho  (STATE_1600& A)
{
	// (1

	// (2 Let x y to start from 1,0

	// (3
	for (int Y = 0; Y < 5; Y++)
	{
		for (int X = 0; X < 5; X++)
		{
			A[Y][X] = lane_rotl(A[Y][X] , OffsetsOfRoh[Y][X]);
		}
	}

	// (4 输出
	return 1;
}
int State1600_Pi   (STATE_1600& A)
{
	// (1
	STATE_1600* A_prime = new STATE_1600[1]{};
	for (int Y = 0; Y < 5; Y++)
	{
		for (int X = 0; X < 5; X++)
		{
			(*A_prime)[Y][X] = A[X][mod(X + 3 * Y, 5)];
		}
	}

	// (2 输出
	for (int Y = 0; Y < 5; Y++)
	{
		for (int X = 0; X < 5; X++)
		{
			A[Y][X] = (*A_prime)[Y][X];
		}
	}
	delete[] A_prime;
	return 1;
}
int State1600_Chi  (STATE_1600& A)
{
	// (1
	STATE_1600* A_prime = new STATE_1600[1]{};
	for (int Y = 0; Y < 5; Y++)
	{
		for (int X = 0; X < 5; X++)
		{
			(*A_prime)[Y][X] = A[Y][X] ^ ((~A[Y][mod(X + 1, 5)]) & A[Y][mod(X + 2, 5)]);
		}
	}

	// (2 输出
	for (int Y = 0; Y < 5; Y++)
	{
		for (int X = 0; X < 5; X++)
		{
			A[Y][X] = (*A_prime)[Y][X];
		}
	}
	delete[] A_prime;
	return 1;
}
int State1600_Iota (STATE_1600& A, int ir)
{

	// (4
	A[0][0] = A[0][0] ^ RC[ir];

	// (5 输出
	return 1;
}





int State1600_Rnd  (STATE_1600& A, int ir)
{
	State1600_theta(A);
	State1600_Rho  (A);
	State1600_Pi   (A);
	State1600_Chi  (A);
	State1600_Iota (A, ir);

	return 1;
}
int KECCAK_f_1600(STATE_1600& S)
{
	// (1

	// (2
	for(int ir = 0 ; ir < 24 ; ir++)
	{
		State1600_Rnd(S , ir);
	}

	// (3
		/*Pointer operations do not need to be returned*/

	// (4
	return 1;
}





int pad1088(int len, void* S)
{

	((char*)S)[len] ^= 0x06; // 00000110
	((char*)S)[135] ^= 0x80;

	return 1;
}
unsigned char* SPONGE_SHA256_FILE(FILE* N)
{
	
	int bytesRead = 0;
	unsigned char TempPn[136] = {0};


	// (5 Let S = 0^b
	STATE_1600* S = new STATE_1600[1]{0}; ;

	// (4 unique squence of string of lenth
	do
	{
		bytesRead = fread(TempPn, 1, 136, N);

		// (1 N||pad(r.lem(N))
		if(bytesRead < 136) 
		{		
			//  If it is 0 bytes, it will only include padding.
			for (int i = 135; i >= bytesRead; i--)
			{
				TempPn[i] = (unsigned char)0x00;
			}
			pad1088(bytesRead, TempPn);
		}

		// (6 let S = f(S ROX (Pi || 0^C))
		for (int X = 0; X < 136; X++)
		{
			((unsigned char*)S)[X] ^= TempPn[X];
		}
		KECCAK_f_1600(*S);
	}
	while( bytesRead == 136);

	// (7 8 9
	unsigned char* pOutput = new unsigned char[32]{0};
	for (int i = 0; i < 32; i++)
	{
		pOutput[i] = ((unsigned char*)S)[i];
	}
	delete[] S;
	return pOutput;
}