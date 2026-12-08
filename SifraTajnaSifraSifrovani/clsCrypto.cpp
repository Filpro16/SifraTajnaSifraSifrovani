#include "clsCrypto.h"
#include <string.h>
//------------------------------------------------------------------------------------
//konstruktor
//------------------------------------------------------------------------------------


clsCrypto::clsCrypto(void)
{
	p_mAES = NULL;
	p_mFileSource = NULL;
	p_mFileDest = NULL;
}

//------------------------------------------------------------------------------------
//destruktor
//------------------------------------------------------------------------------------


clsCrypto::~clsCrypto(void)
{
	delete p_mAES;
}

//------------------------------------------------------------------------------------
//Ñastaveni hesla
//------------------------------------------------------------------------------------

bool clsCrypto::SetPass(const char* chPass)
{
	if (chPass == NULL) return false;
	size_t len = strlen(chPass);
	if (len != 16 && len != 24 && len != 32) return false;

	delete p_mAES;
	p_mAES = new AES(std::string(chPass, len));
	return true;
}

bool clsCrypto::Encrypt(const char* chSource, const char* chDest)
{
	if (p_mAES == NULL) return false;

	fopen_s(&p_mFileSource, chSource, "rb");
	fopen_s(&p_mFileDest, chDest, "wb");
	if (p_mFileSource == NULL || p_mFileDest == NULL) return false;

	unsigned char chBlock[16];
	bool lbolLast = false;

	do {
		lintCount = (int)fread(chBlock, 1, 16, p_mFileSource);

		if (lintCount < 16)
		{
			//poslední blok, doplnit na 16 bajtu hodnotou "kolik chybi"
			memset(chBlock + lintCount, 16 - lintCount, 16 - lintCount);
			lbolLast = true;
		}
		
		std::string strOut = EncryptAES(std::string((char*)chBlock, 16));
		fwrite(strOut.data(), 1, 16,p_mFileDest);
	} while (!lbolLast);

	fflush(p_mFileDest);
	fclose(p_mFileSource);
	fclose(p_mFileDest);
	return true;
}

bool clsCrypto::Decrypt(const char* chSource, const char* chDest)
{
	if (p_mAES == NULL) return false;

	fopen_s(&p_mFileSource, chSource, "rb");
	fopen_s(&p_mFileDest, chDest, "wb");
	if (p_mFileSource == NULL || p_mFileDest == NULL) return false;

	unsigned char chBlock[16];
	std::string strPrev;
	bool lbolHave = false;

	while ((lintCount = (int)fread(chBlock, 1, 16, p_mFileSource)) == 16)
	{
		std::string strPlain = DecryptAES(std::string((char*)chBlock, 16));
		if (lbolHave) fwrite(strPrev.data(), 1, 16, p_mFileDest);
		strPrev = strPlain;
		lbolHave = true;
	}

	bool lbol0k = false;
	if (lintCount == 0 && lbolHave)		//soubor mel nasobek 16 bajtu
	{
		int pad = (unsigned char)strPrev[15];
		if (pad >= 1 && pad <= 16)
		{
			fwrite(strPrev.data(),1, 16 - pad, p_mFileDest);		//bez doplnku
			lbol0k = true;
		}
	}

	fflush(p_mFileDest);
	fclose(p_mFileSource);
	fclose(p_mFileDest);
	return lbol0k;
}

char clsCrypto::EncryptXOR(char chSource)
{
	return 0;
}

char clsCrypto::DecryptXOR(char chSource)
{
	return 0;
}

std::string clsCrypto::EncryptAES(const std::string& strBlock)
{
	return p_mAES->encrypt(strBlock);
}

std::string clsCrypto::DecryptAES(const std::string& strBlock)
{
	return p_mAES->decrypt(strBlock);
}
