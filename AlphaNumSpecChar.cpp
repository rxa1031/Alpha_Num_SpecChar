// Program to fetch ordered "Alphabet, Number, Special Char" from parent string

#include<cstdint>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<conio.h>

/* Expected Input Str */
char acInputStr[] = "lakjsd102983)!*@#*)@!0912830alkjsdlkA)!(@129lkQAA!@)(0128leioeuo";

// Expected output: Alpha, Num. SpecChar, ...
const char cFind[] = "l1)a0!k2*j9@s8#d3*";

const int32_t s32InputStrLen = (int32_t)(sizeof(acInputStr) - 1);

int32_t MethodNoSTL()
{
	typedef enum {
		Alpha = 0,
		Num,
		SpecChr
	}tnCpyType;

	// Array to sore final string
	char acFinalString[s32InputStrLen];
	memset(acFinalString, 0, s32InputStrLen);

	// Arrray itterators
	int32_t s32Location = -1;
	int32_t s32StrIndex = -1;
	while (s32StrIndex < s32InputStrLen)
	{
		s32StrIndex++;
		uint32_t i = 0;
		tnCpyType nCpyType = Alpha;
		while (i < s32InputStrLen)
		{
			if (NULL == acInputStr[i])
			{
				i++;
				continue;
			}
			tnCpyType nCurrentCharType;
			if (('a' <= acInputStr[i] && 'z' >= acInputStr[i]) || ('A' <= acInputStr[i] && 'Z' >= acInputStr[i]))
			{
				nCurrentCharType = Alpha;
			}
			else if ('0' <= acInputStr[i] && '9' >= acInputStr[i])
			{
				nCurrentCharType = Num;
			}
			else
			{
				nCurrentCharType = SpecChr;
			}
			if (nCurrentCharType == nCpyType)
			{
				s32Location++;
				acFinalString[s32Location] = acInputStr[i];
				acInputStr[i] = NULL;
				if (Alpha == nCurrentCharType)
				{
					nCpyType = Num;
				}
				else if (Num == nCurrentCharType)
				{
					nCpyType = SpecChr;
				}
				else if (SpecChr == nCurrentCharType)
				{
					nCpyType = Alpha;
					break;
				}
			}
			i++;
		}
	}
	std::cout << std::endl << acFinalString << std::endl;
	return 0;
}

int32_t MethodWithSTL()
{
	std::string StrAlpha, StrNum, StrSpecChar;

	// Store Alphabets, Numbers, and Special Characters as part of different strings
	for(unsigned char ucChar : acInputStr)
	{
		if (std::isalpha(ucChar))
		{
			StrAlpha.push_back(ucChar);
		}
		else if (std::isdigit(ucChar))
		{
			StrNum.push_back(ucChar);
		}
		else
		{
			StrSpecChar.push_back(ucChar);
		}
	}

	// To Create the output string, find the least number of chracters available amonst the three strings
	size_t szMin = std::min( { StrAlpha.size(), StrNum.size(), StrSpecChar.size() } );
	std::string OutString = "";
	for (size_t location = 0; location < szMin; location++)
	{
		OutString.push_back(StrAlpha[location]);
		OutString.push_back(StrNum[location]);
		OutString.push_back(StrSpecChar[location]);
	}
	std::cout << std::endl << OutString << std::endl;
	return 0;
}

int32_t main()
{
	if (0 >= s32InputStrLen)
	{
		std::cout << "\r\nCheck string length greater than allowed string length\r\n";
		return -1;
	}
	int32_t s32RetVal = -1;
	std::cout << "\r\nInput:\r\n" "'S' or 's' to execute code tahat uses STL\r\n" "'N' or 'n' to execute non-STL code\r\n";
	const unsigned char ucGetKey = _getche();
	if ('s' == (ucGetKey | 0x20))
		s32RetVal = MethodWithSTL();
	else if ('n' == (ucGetKey | 0x20))
		s32RetVal = MethodNoSTL();
	else
		std::cout << "\r\nBad input\r\n";
	return s32RetVal;
}