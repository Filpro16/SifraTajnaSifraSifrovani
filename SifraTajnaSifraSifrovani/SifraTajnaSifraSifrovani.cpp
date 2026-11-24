#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "clsCrypto.h"

int main()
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