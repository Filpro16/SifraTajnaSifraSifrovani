#pragma once
#include <stdio.h>
#include <string>
#include "AES.h"
class clsCrypto
{
public:
		 clsCrypto(void);		//konstruktor
		~clsCrypto(void);		//destruktor
		bool Encrypt(const char * chSource, const char * chDest);		//Enkrypce
		bool Decrypt(const char * chSource, const char* chDest);		//Dekrypce
		bool SetPass(const char * chPass);		//Nastaveni hesla
private:
	char EncryptXOR(char chSource);		//enkrypce pomoci XORU
	char DecryptXOR(char chSource);		//dekrypce podle XORU
	std::string EncryptAES(const std::string& strBlock);		//sifruj 16 bajtu
	std::string DecryptAES(const std::string& strBlock);		//desifruj 16 bajtu
	
	int lintCount;

	FILE* p_mFileSource;
	FILE* p_mFileDest;
	AES* p_mAES;




};




