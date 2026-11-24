#include "clsCrypto.h"
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
//------------------------------------------------------------------------------------
//konstruktor
//------------------------------------------------------------------------------------


clsCrypto::clsCrypto(void)
{
	p_chPass = "";
	lintPassPoss = 0;
	p_mFileSource = NULL;
	p_mFileDest = NULL;
}

//------------------------------------------------------------------------------------
//destruktor
//------------------------------------------------------------------------------------


clsCrypto::~clsCrypto(void)
{

}

//------------------------------------------------------------------------------------
//Ñastaveni hesla
//------------------------------------------------------------------------------------

bool clsCrypto::SetPass(const char* chPass)
{

}

bool clsCrypto::Encrypt(const char* chSource, const char* chDest)
{

}

bool clsCrypto::Decrypt(const char* chSource, const char* chDest)
{

}

char clsCrypto::EncryptXOR(char chSource)
{
	FILE* p_mFileSource;
	FILE* p_mFileDest;
	char lchBuffer;
	int lintCount;

	fopen_s(&p_mFileSource, "c:\\temp\\test01.txt", "r");
	fopen_s(&p_mFileDest, "c:\\temp\\test01_dest.txt", "w");

	do {
		lintCount = fread_s(&lchBuffer, sizeof(char), 1, 1, p_mFileSource);

		if (lintCount > 0)
		{
			printf("%c", lchBuffer);

			fwrite(&lchBuffer, sizeof(char), 1, p_mFileDest);
		}

	} while (lintCount > 0);

	fflush(p_mFileDest);

	fclose(p_mFileSource);
	fclose(p_mFileDest);
}

char clsCrypto::DecryptXOR(char chSource)
{
	return EncryptXOR(chSource);
}
