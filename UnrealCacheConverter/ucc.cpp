#include "ucc.h"

bool debug = true;

void main() {
	bool bChose = false; // while user has not inputted a valid response
	char cChoice; // first character of input from user
	int  iOption; // converted character

	bool bRepeat = false; // while user wants to keep converting folders
	char cYesNo; // verification character to convert another directory
	while (!bChose) {
		cout << "Please choose which game you would like to\nconvert and save cache files for\n";
		cout << "	1-Current Directory\n";
		cout << "	2-Unreal Tornament 2004 (Program Files)\n";
		cout << "	3-Red Orchestra (Steam)\n";
		cout << "	4-Killing Floor (Steam)\n";
		cin >> setw(1) >> cChoice;
		iOption = atoi(&cChoice);
		if (1 <= iOption && iOption <= 4)
			bChose = true;
		switch (iOption) {
			case 1:
				CurrentWorkingDirectory();
				break;
			
			case 2:
				CheckFolders(iOption);
				break;
			
			case 3:
				CheckFolders(iOption);
				break;
			
			case 4:
				CheckFolders(iOption);
				break;
			
			default:
				cout << "Invalid choice! Please try again.\n\n";
				break;
		}

		/**
		 * Loop to ask user whether he/she wants to run the program again
		 */
		bRepeat = false;
		while (!bRepeat) {
			cout << "\nWould you like to convert the cache for another game? (y/n)\n";
			cin >> setw(1) >> cYesNo;
			if (cYesNo == 'y') {
				bRepeat = true;
				bChose = false;
			} else if (cYesNo == 'n') {
				bRepeat = true;
				cout << "Press any key to exit...\n";
			} else {
				bRepeat = false;
				cout << "Invalid response!\n";
			}
		}
	}
	cin.sync();
	cin.get();
}

void CheckFolders(short sID) {
	const char *progra = "\\Program Files (x86)\\";
	DWORD exists = GetFileAttributes(progra); // http://msdn.microsoft.com/en-us/library/aa364944%28v=VS.85%29.aspx
	char *files;
	if (exists == INVALID_FILE_ATTRIBUTES) {
		cout << "C:\\Program Files (x86)\\ does not exist!" << endl;
		files = "\\Program Files\\";
	} else {
		cout << "C:\\Program Files (x86)\\ exists!" << endl;
		files = (char *) progra;
	}

	switch (sID) {
		case 2:
			GameDir(files,sID);
			break;
		
		case 3:
			GameDir(files,sID);
			break;
		
		case 4:
			GameDir(files,sID);
			break;
		
		default:
			cout << "Fatal Error!\n";
	}
	//delete[] files;
}

/**
 * CurrentWorkingDirectory()
 * 
 * 
 */
void CurrentWorkingDirectory() {
	DWORD buffer = 256;
	LPTSTR cwd = new TCHAR[256];
	GetCurrentDirectory(buffer,cwd); // http://msdn.microsoft.com/en-us/library/aa364934%28v=VS.85%29.aspx

	//char *cwdc = new char[256];
	//strcpy_s(cwdc,buffer,cwd);
	strcat_s(cwd,256,"\\Cache");

	cout << cwd << endl;
	CheckCache(cwd);

	//delete[] cwdc;
	delete[] cwd;
}

void GameDir(const char *cRoot,
			 short sID) {
	if (!(1 < sID && sID <= 4))
		return;

	char *cBuffer = new char[256];
	cout << sizeof(&cBuffer) << endl;
	strcpy_s(cBuffer,256,cRoot); // http://msdn.microsoft.com/en-us/library/td1esda9%28VS.80%29.aspx
	if (debug)
		cout << "Copied!\n";

	char *cDirectory = new char[64];
	char *cName = new char[32];
	//char *cDirectory = new char(64);
	//char *cName = new char(32);
	switch (sID) {
		case 2:
			cDirectory = "UT2004\\Cache";
			cName = "Unreal Tournament";
			break;
		
		case 3:
			cDirectory = "Steam\\steamapps\\common\\red orchestra\\Cache";
			cName = "Red Orchestra";
			break;
		
		case 4:
			cDirectory = "Steam\\steamapps\\common\\killingfloor\\Cache";
			cName = "Killing Floor";
			break;
		
		default:
			cout << "Fatal error!\n";
			break;
	}
	if (debug)
		cout << "Copied!\n";

	if (debug)
		cout << cDirectory << endl;

	strcat_s(cBuffer,256,cDirectory);

	if (debug)
		cout << "Copied!\n";

	/*errno_t enStrCat;
	try {
		enStrCat = strcat_s(cBuffer [256], cDirectory);
		if (enStrCat == EINVAL)
			throw "Destination or Source NULL!";
		else if (enStrCat == ERANGE) 
			throw "Buffer size out of range!";
	} catch (char *ex) {
		cout << "Exception caught: " << ex << endl;
	} */

	//const char *full = new const char[256];
	//full = cBuffer;
	
	if (debug)
		cout << cBuffer << endl;

	DWORD dwExists = GetFileAttributes(cBuffer);
	if (dwExists == INVALID_FILE_ATTRIBUTES) {
		cout << cName << " Installation not located at " << cBuffer << endl;
	} else {
		cout << cName << " Installation found at " << cBuffer << endl;
		CheckCache(cBuffer);
	}
	delete [] cDirectory;
	delete [] cName;
	delete [] cBuffer;
}

void CheckCache(const char *cCacheDir) {
	char *cCacheFile = new char[256];
	cout << sizeof(&cCacheFile) << endl;
	strcpy_s(cCacheFile,256,cCacheDir);
	strcat_s(cCacheFile,256,"\\cache.ini");
	if (debug)
		cout << cCacheFile << endl;

	char *cCacheLog = new char[256];
	strcpy_s(cCacheLog,256,cCacheDir);
	strcat_s(cCacheLog,256,"\\ucc.log");
	if (debug)
		cout << cCacheLog << endl;

	LPCSTR lpCacheDir = new char[256];
	lpCacheDir = cCacheFile;
	DWORD exists = GetFileAttributes(lpCacheDir);
	if (exists == INVALID_FILE_ATTRIBUTES) {
		cout << "Cache file not located at: " << cCacheFile << endl;
	} else {
		cout << "Cache file found at: " << cCacheFile << endl;
		ConvertCache(cCacheDir,cCacheFile,cCacheLog);
	}

	delete[] cCacheFile;
	delete[] cCacheLog;
}

void ConvertCache(const char *cCacheDir,
				  const char *cCacheFile,
				  const char *cCacheLog) {
	LPCTSTR lpNewDir = cCacheDir;
	SetCurrentDirectory(lpNewDir); // http://msdn.microsoft.com/en-us/library/aa365530%28v=VS.85%29.aspx

	fstream fCacheFile;
	fCacheFile.open(cCacheFile, ios::in | ios::out);
	fstream fCacheLog;
	fCacheLog.open(cCacheLog, ios::in | ios::app);

	string line; // Temporary location for each line of cache.ini
	char *cCStr; // Temporary location for each line converted to a c_str()
	const char *cEquals; // Variable to check that an '=' exists in the line
	char *cHash, // The hash code of the file given by cache.ini
		 *cFile, // The corresponding map name for the hash code
		 *token1,
		 *token2;
	char *cHashCode = new char[64];
	char *cFileName = new char[128];

	int result = 0; // Result of renaming
	if (fCacheFile.is_open()) {
		getline(fCacheFile,line);
		while (!fCacheFile.eof()) {
			getline(fCacheFile,line);
			cEquals = strchr(line.c_str(),(int) '=');
			if (cEquals != NULL) {
				cCStr = (char *) line.c_str();

				cHash = strtok_s(cCStr,"=",&token1); // http://msdn.microsoft.com/en-us/library/ftsafwz3%28VS.80%29.aspx
				if (debug)
					cout << cHash << endl;

				cFile = strtok_s(cCStr,"=",&token2);
				if (debug)
					cout << cFile << endl;
				
				cin.get();

				// Copy the hash to a larger string
				strcpy_s(cHashCode,64,cHash);
				strcat_s(cHashCode,64,".uxx");
				strcpy_s(cFileName,128,cFile);

				//result = rename(cHashCode,cFileName);
				
				time_t rawtime;
				struct tm *timeinfo;
				char *cDateTime = new char[32];
				
				time(&rawtime);
				//timeinfo = localtime(&rawtime); 
				localtime_s(timeinfo,&rawtime); // http://msdn.microsoft.com/en-us/library/a442x3ye%28v=vs.80%29.aspx
				//localtime_s(timeinfo,&rawtime);
				strftime(cDateTime,32,"%Y-%m-%d %H:%M:%S - ",timeinfo); // http://www.cplusplus.com/reference/clibrary/ctime/strftime/

				if (result == 0) {
					cout << cDateTime << "Renamed " << cHashCode << " to " << cFileName << endl;
					fCacheLog << cDateTime << "Renamed " << cHashCode << " to " << cFileName << endl;
				} else {
					cout << cDateTime << "Failed to rename " << cHashCode << " to " << cFileName << endl;
					fCacheLog << cDateTime << "Failed to rename " << cHashCode << " to " << cFileName << endl;
				}
			}
		}
	} else {
		cout << "Error opening cache file!\n";
	}
	fCacheFile.close();
	fCacheLog.close();
	fCacheFile.clear();
	//remove(cCacheFile);

	//fCacheFile.open(cCacheFile,ios::in | ios::out | ios::trunc);
	//fCacheFile << "[Cache]" << endl;
	//fCacheFile.close();
}