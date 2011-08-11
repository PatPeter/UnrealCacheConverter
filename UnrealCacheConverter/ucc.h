// C++
#include <iostream>
#include <iomanip> // setw()
#include <string>
#include <fstream>
#include <string>
#include <vector>

// C
#include <cstdlib> // atoi()
#include <cstdio>  // rename()
#include <ctime>

// Windows API
#include <windows.h>

using namespace std;

/**
 * Timeline
 * 
 * 1. main() calls GameDir()
 * 2. GameDir() calls CheckFolders()
 * 3. CheckFolders() returns to GameDir(), which calls CheckCache()
 * 4. CheckCache() calls ConvertCache()
 */
class UCC {
	public:
		UCC ();
		~UCC ();
		void GameDir(short sID);
		//void CheckArchitecture(short sID);
	private:
		fstream m_fCacheFile;
		fstream m_fCacheLog;
		//void CheckFolders(string sRoot);
		void ConvertCache(string cCacheDir, string cCacheFile, string cCacheLog);
		// Tools
		string GetCWD();
		bool FolderExists(string folder);
		bool CreateFolder(string folder);
		vector<string> StringToVector(string source,string delimiter);
};

UCC::UCC() {

}

UCC::~UCC() {

}

/*void UCC::CheckArchitecture(short sID) {
	//GameDir(sID, pf);
	/*switch (sID) {
		case 1:
			GetCWD();
			break;

		case 2:
			GameDir(sID, pf);
			break;
		
		case 3:
			GameDir(sID, pf);
			break;
		
		case 4:
			GameDir(sID, pf);
			break;
		
		default:
			cout << "[UCC] Fatal Error!\n";
	}
	//delete[] files;
}*/

void UCC::GameDir(short sID) {
	string sRoot = "\\Program Files (x86)\\"; // 21 characters
	if (!FolderExists(sRoot))
		sRoot = "\\Program Files\\"; // 15 characters

	/*char *cBuffer = new char[256];
	#if (DEBUG)
	cout << sizeof(&cBuffer) << endl;
	#endif

	//strcpy_s(cBuffer,256,cRoot.c_str()); // http://msdn.microsoft.com/en-us/library/td1esda9%28VS.80%29.aspx
	#if (DEBUG)
	cout << "Copied!\n";
	#endif*/

	string sDirectory;
	string sName;
	vector<string> vTemp;
	//char *cDirectory = new char[64];
	//char *cName = new char[32];
	switch (sID) {
		case 1:
			sDirectory = GetCWD();
			vTemp = StringToVector(sDirectory,"\\");
			sName = vTemp.at(vTemp.size() - 1);
			sRoot = sDirectory;
			break;

		case 2:
			sDirectory = "UT2004";
			sName = "Unreal Tournament";
			sRoot = sRoot + sDirectory;
			break;
		
		case 3:
			sDirectory = "Steam\\steamapps\\common\\red orchestra";
			sName = "Red Orchestra";
			sRoot = sRoot + sDirectory;
			break;
		
		case 4:
			sDirectory = "Steam\\steamapps\\common\\killingfloor";
			sName = "Killing Floor";
			sRoot = sRoot + sDirectory;
			break;
		
		default:
			cout << "[UCC] You have inputted a character or string of characters that surpassed the check.!\n";
			return;
	}

	/*#if (DEBUG)
	cout << "Copied!\n";
	cout << cDirectory << endl;
	#endif

	strcat_s(cBuffer,256,cDirectory);
	strcat_s(cBuffer,256,"\\Cache");

	#if (DEBUG)
	cout << "Copied!\n";
	cout << cBuffer << endl;
	#endif*/

	string folders [] = {"\\Animations\\",
						 "\\Cache\\",
						 "\\Maps\\",
						 "\\Sounds\\",
						 "\\StaticMeshes\\",
						 "\\System\\",
						 "\\Textures\\"};
	string sTemp;
	for (short i = 0; i < sizeof(folders)/sizeof(string); i++) { // http://www.dev102.com/2009/01/12/c-tip-how-to-get-array-length/
		sTemp = sRoot + folders[i];
		if (!FolderExists(sTemp))
			CreateFolder(sTemp);
	}

	string sCacheFile;
	string sCacheLog;
	if (FolderExists(sRoot)) {
		//cout << "[UCC] " << cName << " Installation found at " << cBuffer << endl;
		cout << "[UCC] Installation for game \"" << sName << "\" found at:\n" << sRoot << endl;
		sRoot = sRoot + "\\Cache\\";
		sCacheFile = sRoot + "\\cache.ini";
		sCacheLog = sRoot + "\\ucc.log";
		if (FolderExists(sRoot)) {
			cout << "[UCC] Cache file found at:\n" << sRoot << endl;
			cout << "Press any button to continue with the conversion..." << endl;
			cin.sync();
			cin.get();
			ConvertCache(sRoot,sCacheFile,sCacheLog);
		} else {
			cout << "[UCC] Cache file not located at:\n" << sCacheFile << endl;
		}
	} else {
		//cout << "[UCC] " << cName << " Installation not located at " << cBuffer << endl;
		cout << "[UCC] Installation for game \"" << sName << "\" not located at:\n" << sRoot << endl;
	}
}

/*void UCC::CheckFolders(string sRoot) {
	string animations = sRoot + "\\Animations\\";
	if (!FolderExists(animations))
		CreateFolder(animations);
	string cache = sRoot + "\\Cache\\";
	if (!FolderExists(cache))
		CreateFolder(cache);
	string maps = sRoot + "\\Maps\\";
	if (!FolderExists(maps))
		CreateFolder(maps);
	string sounds = sRoot + "\\Sounds\\";
	if (!FolderExists(sounds))
		CreateFolder(sounds);
	string staticmeshes = sRoot + "\\StaticMeshes\\";
	if (!FolderExists(staticmeshes))
		CreateFolder(staticmeshes);
	string system = sRoot + "\\System\\";
	if (!FolderExists(system))
		CreateFolder(system);
	string textures = sRoot + "\\Textures\\";
	if (!FolderExists(textures))
		CreateFolder(textures);
}*/

/*void UCC::CheckCache(string cCacheDir) {
	char *cCacheFile = new char[256];
	char *cCacheLog = new char[256];

	#if (DEBUG)
	cout << sizeof(&cCacheFile) << endl;
	#endif

	strcpy_s(cCacheFile,256,cCacheDir.c_str());
	strcpy_s(cCacheLog,256,cCacheDir.c_str());
	
	#if (DEBUG)
	cout << cCacheFile << endl;
	#endif

	strcat_s(cCacheFile,256,"\\cache.ini");
	strcat_s(cCacheLog,256,"\\ucc.log");

	#if (DEBUG)
	cout << cCacheLog << endl;
	#endif

	if (FolderExists(cCacheFile)) {
		cout << "[UCC] Cache file found at:\n" << cCacheFile << endl;
		cout << "Press any button to continue with the conversion..." << endl;
		cin.sync();
		cin.get();
		ConvertCache(cCacheDir.c_str(),cCacheFile,cCacheLog);
	} else {
		cout << "[UCC] Cache file not located at:\n" << cCacheFile << endl;
	}

	delete[] cCacheFile;
	delete[] cCacheLog;
}*/

void UCC::ConvertCache(string sCacheDir,
					   string sCacheFile,
					   string sCacheLog) {
	LPCTSTR lpNewDir = sCacheDir.c_str();
	SetCurrentDirectory(lpNewDir); // http://msdn.microsoft.com/en-us/library/aa365530%28v=VS.85%29.aspx

	m_fCacheFile.open(sCacheFile, ios::in | ios::out);
	m_fCacheLog.open(sCacheLog, ios::in | ios::app);

	string line; // Temporary location for each line of cache.ini
	//char *cCStr; // Temporary location for each line converted to a c_str()
	/*const char *cEquals; // Variable to check that an '=' exists in the line
	char *cHash, // The hash code of the file given by cache.ini
		 *cFile; // The corresponding map name for the hash code
	char *cHashCode = new char[64];
	char *cFileName = new char[128];*/
	string sHash;
	string sFile;
	string sName;
	string sExt;
	vector<string> temp;
	string sFromDir;
	string sToDir;
	
	time_t rawtime;
	struct tm *timeinfo = new tm();
	char *cDateTime = new char[32];

	int result = 0; // Result of renaming
	if (m_fCacheFile.is_open()) {
		getline(m_fCacheFile,line);
		while (!m_fCacheFile.eof()) {
			getline(m_fCacheFile,line);

			time(&rawtime);
			//timeinfo = localtime(&rawtime); 
			localtime_s(timeinfo,&rawtime); // http://msdn.microsoft.com/en-us/library/a442x3ye%28v=vs.80%29.aspx
			strftime(cDateTime,32,"%Y-%m-%d %H:%M:%S - ",timeinfo); // http://www.cplusplus.com/reference/clibrary/ctime/strftime/

			//cEquals = strchr(line.c_str(),(int) '=');
			if (line.find("=") != string::npos) { // cEquals != NULL
				temp = StringToVector(line,"=");
				#if (DEBUG)
				for (unsigned int i = 0; i < temp.size(); i++)
					cout << "i: " << i << " " << temp.at(i) << endl;
				#endif

				/**
				 * Assign cHash and cFile to Vector values, otherwise call error and break
				 */
				if (temp.size() == 2) {
					sHash = temp.at(0);
					sFile = temp.at(1);
				} else if (temp.size() == 1) {
					sHash = temp.at(0);
					cout << cDateTime << "Failed to rename " << sHash << endl;
					m_fCacheLog << cDateTime << "Failed to rename " << sHash << endl;
					break;
				} else {
					cout << cDateTime << "Failed to rename " << line << endl;
					m_fCacheLog << cDateTime << "Failed to rename " << line << endl;
					break;
				}

				//cCStr = (char *) line.c_str();

				//cHash = strtok_s(cCStr,"=",&token);
				#if (DEBUG)
				cout << cHash << endl;
				#endif

				//cFile = strtok_s(NULL,"=",&token);
				#if (DEBUG)
				cout << cFile << endl;
				cin.sync();
				cin.get();
				#endif

				// Copy the hash to a larger string

				/*strcpy_s(cHashCode,64,cHash);
				strcat_s(cHashCode,64,".uxx");
				strcpy_s(cFileName,128,cFile);*/

				sHash = sHash + ".uxx"; // Append the cache extension for renaming.
				temp = StringToVector(sFile,"."); // Determine the file type based on extension.
				if (temp.size() == 2) {
					sName = temp.at(0);
					sExt = temp.at(1);
					cout << sName << endl;
					cout << sExt << endl;
				} else if (temp.size() == 1) {
					sName = temp.at(0);
					cout << cDateTime << "File does not have extension: " << sHash << endl;
					m_fCacheLog << cDateTime << "File does not have extension: " << sHash << endl;
					break;
				} else {
					cout << cDateTime << "Line does not have a filename: " << line << endl;
					m_fCacheLog << cDateTime << "Line does not have a filename: " << line << endl;
					break;
				}

				if (sExt == "ukx") { // Animations
					sToDir = sCacheDir + "..\\Animations\\" + sFile;
				} else if (sExt == "rom") { // Maps
					sToDir = sCacheDir + "..\\Maps\\" + sFile;
				} else if (sExt == "uax") { // Sounds
					sToDir = sCacheDir + "..\\Sounds\\" + sFile;
				} else if (sExt == "usx") { // StaticMeshes
					sToDir = sCacheDir + "..\\StaticMeshes\\" + sFile;
				} else if (sExt == "u") { // System
					sToDir = sCacheDir + "..\\System\\" + sFile;
				} else if (sExt == "utx") { // Textures
					sToDir = sCacheDir + "..\\Textures\\" + sFile;
				}

				sFromDir = sCacheDir + sHash;
				result = MoveFile(sFromDir.c_str(),sToDir.c_str());
				//result = rename(cHashCode,cFileName);

				if (result != 0) {
					cout << cDateTime << "Renamed " << sHash << " to " << sFile << endl;
					m_fCacheLog << cDateTime << "Renamed " << sHash << " to " << sFile << endl;
				} else {
					cout << cDateTime << "Failed to rename " << sHash << " to " << sFile << endl;
					m_fCacheLog << cDateTime << "Failed to rename " << sHash << " to " << sFile << endl;
				}
			} else {
				cout << cDateTime << "Line does not contain an equals sign: " << line << endl;
				m_fCacheLog << cDateTime << "Line does not contain an equals sign: " << line << endl;
			}
		}
	} else {
		cout << "[UCC] Error opening cache file!\n";
	}
	m_fCacheFile.close();
	m_fCacheLog.close();
	m_fCacheFile.clear();

	DeleteFile(sCacheFile.c_str());
	//remove(cCacheFile);

	m_fCacheFile.open(sCacheFile,ios::in | ios::out | ios::trunc);
	m_fCacheFile << "[Cache]" << endl;
	m_fCacheFile.close();
}

/**
 * Tools
 */

/**
 * GetCWD()
 * 
 * 
 */
string UCC::GetCWD() {
	DWORD buffer = 256;
	LPTSTR cwd = new TCHAR[256];
	GetCurrentDirectory(buffer,cwd); // http://msdn.microsoft.com/en-us/library/aa364934%28v=VS.85%29.aspx
	
	return (string) cwd;
	delete[] cwd;
}

bool UCC::FolderExists(string folder) {
	const char *ccFolder = folder.c_str();
	DWORD exists = GetFileAttributes(ccFolder); // http://msdn.microsoft.com/en-us/library/aa364944%28v=VS.85%29.aspx
	if (exists == INVALID_FILE_ATTRIBUTES)
		return false;
	else
		return true;
}

bool UCC::CreateFolder(string folder) {
	if (CreateDirectory(folder.c_str(),NULL) == 0) { // http://msdn.microsoft.com/en-us/library/b6801kcy.aspx
		return false;
	} else {
		return true;
	}
}

vector<string> UCC::StringToVector(string source,string delimiter) {
	vector<string> v;
	char *src = (char *) source.c_str();
	char *delim = (char *) delimiter.c_str();
	char *temp;
	char *next;

	#if (DEBUG)
	cout << src << endl;
	cout << delim << endl;
	#endif
	
	temp = strtok_s(src,delim,&next); // http://msdn.microsoft.com/en-us/library/ftsafwz3%28VS.80%29.aspx
	do {
		v.insert(v.end(), temp);
		temp = strtok_s(NULL,delim,&next);
	} while (temp != NULL);

	return v;
}