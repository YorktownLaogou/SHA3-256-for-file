#include <iostream>
#include <iomanip>
#include <stdio.h>
#include "SHA3-256.h"

#pragma warning(disable : 4996)

void print_hash_hex(unsigned char* h, size_t len)
{
	for (size_t i = 0; i < len; i++)
		std::cout << std::hex   << std::setfill('0') << std::setw(2) << std::uppercase << static_cast<int>(h[i]);
	std::cout << std::dec << "\n";
}

void main()
{
	char FileNmae[_MAX_PATH]{0};
	scanf("%s" , FileNmae);


	FILE* file = fopen(FileNmae , "r");

	

	unsigned char* SHA3_256 = SPONGE_SHA256_FILE(file);

	print_hash_hex(SHA3_256 , 32);
	

}