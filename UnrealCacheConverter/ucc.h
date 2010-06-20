// C++
#include <iostream>
#include <iomanip> // setw()
#include <string>
#include <fstream>

// C
#include <cstdlib> // atoi()
#include <cstdio>  // rename()
#include <ctime>

// Windows API
#include <windows.h>

typedef std::basic_string<TCHAR, std::char_traits<TCHAR>> tstring;

using namespace std;

void CheckFolders(short sID);
void CurrentWorkingDirectory();
void GameDir(const char *cRoot, short sID);
void CheckCache(const char *cCacheDir);
void ConvertCache(const char *cCacheDir, const char *cCacheFile, const char *cCacheLog);