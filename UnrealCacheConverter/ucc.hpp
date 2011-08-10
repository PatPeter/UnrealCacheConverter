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
 * 2. GameDir() calls ConvertCache()
 */
class UCC {
	public:
		void GameDir(short sID);
	private:
		string m_sDriveLetter;
		fstream m_fCacheFile;
		fstream m_fCacheLog;
		void ConvertCache(string cCacheDir, string cCacheFile, string cCacheLog);
		// Tools
		string GetCWD();
		bool FolderExists(string folder);
		bool CreateFolder(string folder);
		vector<string> StringToVector(string source,string delimiter);
};

void UCC::GameDir(short sID) {
	m_sDriveLetter = getenv("SystemDrive"); // http://stackoverflow.com/questions/810273/how-can-i-get-the-system-drive-letter

	string sRoot = m_sDriveLetter + "\\Program Files (x86)\\"; // 21 characters
	if (!FolderExists(sRoot))
		sRoot = m_sDriveLetter + "\\Program Files\\"; // 15 characters

	string sDirectory;
	string sName;
	vector<string> vTemp;
	switch (sID) {
		case 1:
			sDirectory = GetCWD();
			vTemp = StringToVector(sDirectory,"\\");
			sName = vTemp.at(vTemp.size() - 1); // Retrieve the name of the current folder
			sRoot = sDirectory; // Do not self-concatenate onto sRooot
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

	/**
	 * Check that the game's root folder exists with the Cache folder and
	 * prep the filenames for fstreams
	 */
	string sCacheFile;
	string sCacheLog;
	if (FolderExists(sRoot + "\\Cache\\cache.ini")) {
		/**
		 * Check that all content folders exist.
		 */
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

		cout << "[UCC] Installation for game \"" << sName << "\" found at:\n" << sRoot << endl;
		sRoot = sRoot + "\\Cache\\";
		sCacheFile = sRoot + "\\cache.ini";
		sCacheLog = sRoot + "\\ucc.log";
		if (FolderExists(sRoot)) {
			cout << "[UCC] Cache file found at:\n" << sRoot << endl;
			cout << "[UCC] Press any button to continue with the conversion..." << endl;
			cin.sync();
			cin.get();
			ConvertCache(sRoot,sCacheFile,sCacheLog);
		} else {
			cout << "[UCC] Cache file not located at:\n" << sCacheFile << endl;
		}
	} else {
		cout << "[UCC] Installation for game \"" << sName << "\" not located at:\n" << sRoot << endl;
	}
}

void UCC::ConvertCache(string sCacheDir,
					   string sCacheFile,
					   string sCacheLog) {
	LPCTSTR lpNewDir = sCacheDir.c_str();
	SetCurrentDirectory(lpNewDir); // http://msdn.microsoft.com/en-us/library/aa365530%28v=VS.85%29.aspx

	m_fCacheFile.open(sCacheFile, ios::in | ios::out);
	m_fCacheLog.open(sCacheLog, ios::in | ios::app);

	string sLine;  // Temporary line

	string sHash; // Hash code on the left side of the '='
	string sFile; // Filename on the right side of the '='

	string sName; // Name of the file, no extension
	string sExt;  // Extension of the file

	vector<string> vTemp; // Temporary vector
	string sFromDir; // Current location of file
	string sToDir; // New name for file
	int result = 0; // Result of renaming

	time_t rawtime;
	struct tm *timeinfo = new tm();
	char *cDateTime = new char[32];

	if (m_fCacheFile.is_open()) {
		getline(m_fCacheFile,sLine);
		while (!m_fCacheFile.eof()) {
			getline(m_fCacheFile,sLine);

			time(&rawtime);
			localtime_s(timeinfo,&rawtime); // http://msdn.microsoft.com/en-us/library/a442x3ye%28v=vs.80%29.aspx
			strftime(cDateTime,32,"%Y-%m-%d %H:%M:%S - ",timeinfo); // http://www.cplusplus.com/reference/clibrary/ctime/strftime/

			if (sLine.find("=") != string::npos) {
				vTemp = StringToVector(sLine,"=");
				#if (DEBUG)
				for (unsigned int i = 0; i < vTemp.size(); i++)
					cout << "i: " << i << " " << vTemp.at(i) << endl;
				#endif

				/**
				 * Assign cHash and cFile to Vector values, otherwise call error and break
				 */
				if (vTemp.size() == 2) {
					sHash = vTemp.at(0);
					sFile = vTemp.at(1);
					#if (DEBUG)
					cout << sHash << endl;
					cout << sFile << endl;
					#endif
				} else if (vTemp.size() == 1) {
					sHash = vTemp.at(0);
					cout << "[UCC] " << cDateTime << "Failed to rename " << sHash << endl;
					m_fCacheLog << cDateTime << "Failed to rename " << sHash << endl;
					break;
				} else {
					cout << "[UCC] " << cDateTime << "Failed to rename " << sLine << endl;
					m_fCacheLog << cDateTime << "Failed to rename " << sLine << endl;
					break;
				}

				/**
				 * Assign sName and sExt to Vector values, otherwise call error and break
				 */
				sHash = sHash + ".uxx"; // Append the cache extension for renaming.
				vTemp = StringToVector(sFile,"."); // Determine the file type based on extension.
				if (vTemp.size() == 2) {
					sName = vTemp.at(0);
					sExt = vTemp.at(1);
					#if (DEBUG)
					cout << sName << endl;
					cout << sExt << endl;
					#endif
				} else if (vTemp.size() == 1) {
					sName = vTemp.at(0);
					cout << "[UCC] " << cDateTime << "File does not have extension: " << sHash << endl;
					m_fCacheLog << cDateTime << "File does not have extension: " << sHash << endl;
					break;
				} else {
					cout << "[UCC] " << cDateTime << "Line does not have a filename: " << sLine << endl;
					m_fCacheLog << cDateTime << "Line does not have a filename: " << sLine << endl;
					break;
				}

				/**
				 * If-statement switch with strings to determine destination of file
				 */
				if (sExt == "ukx") { // Animations
					sToDir = sCacheDir + "..\\Animations\\" + sFile;
					sFile = "..\\Animations\\" + sFile;
				} else if (sExt == "rom") { // Maps
					sToDir = sCacheDir + "..\\Maps\\" + sFile;
					sFile = "..\\Maps\\" + sFile;
				} else if (sExt == "uax") { // Sounds
					sToDir = sCacheDir + "..\\Sounds\\" + sFile;
					sFile = "..\\Sounds\\" + sFile;
				} else if (sExt == "usx") { // StaticMeshes
					sToDir = sCacheDir + "..\\StaticMeshes\\" + sFile;
					sFile = "..\\StaticMeshes\\" + sFile;
				} else if (sExt == "u") { // System
					sToDir = sCacheDir + "..\\System\\" + sFile;
					sFile = "..\\System\\" + sFile;
				} else if (sExt == "utx") { // Textures
					sToDir = sCacheDir + "..\\Textures\\" + sFile;
					sFile = "..\\Textures\\" + sFile;
				}

				sFromDir = sCacheDir + sHash;
				result = MoveFile(sFromDir.c_str(),sToDir.c_str());

				if (result != 0) {
					cout << "[UCC] " << cDateTime << "Renamed " << sHash << " to " << sFile << endl;
					m_fCacheLog << cDateTime << "Renamed " << sHash << " to " << sFile << endl;
				} else {
					cout << "[UCC] " << cDateTime << "Failed to rename " << sHash << " to " << sFile << endl;
					m_fCacheLog << cDateTime << "Failed to rename " << sHash << " to " << sFile << endl;
				}
			} else {
				cout << "[UCC] " << cDateTime << "Line does not contain an equals sign: " << sLine << endl;
				m_fCacheLog << cDateTime << "Line does not contain an equals sign: " << sLine << endl;
			}
		}
	} else {
		cout << "[UCC] Error opening cache file!\n";
	}
	m_fCacheFile.close();
	m_fCacheLog.close();
	m_fCacheFile.clear();

	DeleteFile(sCacheFile.c_str());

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
 * @return string The Current Working Directory.
 */
string UCC::GetCWD() {
	LPTSTR cwd = new TCHAR[256];
	GetCurrentDirectory((DWORD) 256,cwd); // http://msdn.microsoft.com/en-us/library/aa364934%28v=VS.85%29.aspx
	return (string) cwd;
}

/**
 * FolderExists()
 * 
 * @return bool true/false success/failure
 */
bool UCC::FolderExists(string folder) {
	DWORD exists = GetFileAttributes((const char *) folder.c_str()); // http://msdn.microsoft.com/en-us/library/aa364944%28v=VS.85%29.aspx
	if (exists == INVALID_FILE_ATTRIBUTES)
		return false;
	else
		return true;
}

/**
 * CreateFolder()
 * 
 * @return bool true/false success/failure
 */
bool UCC::CreateFolder(string folder) {
	if (CreateDirectory(folder.c_str(),NULL) == 0) { // http://msdn.microsoft.com/en-us/library/b6801kcy.aspx
		return false;
	} else {
		return true;
	}
}

/**
 * FolderExists()
 * 
 * @param source The string to tokenize.
 * @param delimiter The delimiter to tokenize the string on.
 * @return vector<string> Fully tokenized string.
 */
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
/**
 * CHANGELOG
 * 2011-08-11 03:09 - Finished Unreal Cache Converter Alpha.
 * 2011-08-13 21:56 - Fixed bug where it would not check for Cache\cache.ini (in CWD) and instead create it, throwing an error.
 * 2011-08-13 23:39 - Added Drive Letter prefix to non-CWD directories.
 */