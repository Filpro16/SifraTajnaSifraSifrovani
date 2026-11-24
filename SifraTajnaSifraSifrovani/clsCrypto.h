#pragma once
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

	FILE* p_mFileSource;
	FILE* p_mFileDest;

	char lchBuffer;
	const char* p_chPass; //heslo
	int lintCount;
	int lintPassPoss; //pozice v hesle



};




