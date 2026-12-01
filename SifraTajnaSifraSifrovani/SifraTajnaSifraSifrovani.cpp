#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include "clsCrypto.h"

int main()
{
	clsCrypto crypto;

	crypto.SetPass("1234567890abcdef");		//presne 16 znaku
	crypto.Encrypt("c\\temp\\test01.txt", "c:\\temp\\test01_enc.bin");
	crypto.Encrypt("c\\temp\\test01.bin", "c:\\temp\\test01_enc.txt");
}