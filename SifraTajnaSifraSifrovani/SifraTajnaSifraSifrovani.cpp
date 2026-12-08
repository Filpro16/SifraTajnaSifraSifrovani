#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "clsCrypto.h"

int main()
{
	clsCrypto crypto;


	if (!crypto.SetPass("1234567890abcdef")) printf("Chyba hesla\n");
	if (!crypto.Encrypt("c:\\temp\\test01.txt", "c:\\temp\\test01_enc.bin")) printf("Chyba Encrypt\n");
	if (!crypto.Decrypt("c:\\temp\\test01_enc.bin", "c:\\temp\\test01_dec.txt")) printf("chyba Decrypt\n");

	printf("hotovo\n");
	system("pause");
}
