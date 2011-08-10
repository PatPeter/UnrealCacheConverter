#include "ucc.hpp"

void main() {
	UCC converter;
	bool bChose = false; // while user has not inputted a valid response
	char cChoice; // first character of input from user
	int  iOption; // converted character

	bool bRepeat = false; // while user wants to keep converting folders
	char cYesNo; // verification character to convert another directory
	while (!bChose) {
		cout << "[UCC] Please choose which game you would like to\nconvert and save cache files for\n";
		cout << "	1-Current Directory\n";
		cout << "	2-Unreal Tornament 2004 (Program Files)\n";
		cout << "	3-Red Orchestra (Steam)\n";
		cout << "	4-Killing Floor (Steam)\n";
		cin >> setw(1) >> cChoice;
		iOption = atoi(&cChoice);
		if (1 <= iOption && iOption <= 4) {
			bChose = true;
			converter.GameDir(iOption);
		} else {
			cout << "[UCC] Invalid choice! Please try again.\n";
		}

		/**
		 * Loop to ask user whether he/she wants to run the program again
		 */
		bRepeat = true;
		do { // If a normal while it will always happen twice
			cout << "[UCC] Would you like to convert the cache for another game? (y/n)\n";
			cin >> setw(1) >> cYesNo;
			if (cYesNo == 'y') {
				bChose = false;
				bRepeat = false;
			} else {
				bChose = true;
				bRepeat = false;
			} /* else if (cYesNo == 'n') {
				bRepeat = true;
				cout << "Press any key to exit...\n";
			} else {
				bRepeat = false;
				cout << "Invalid response!\n";
			}*/

		} while (bRepeat);
	}
}
/**
 * CHANGELOG
 * 2011-08-11 03:09 - Finished Unreal Cache Converter Alpha.
 * 2011-08-13 21:48 - Fixed bug where inputting an incorrect number would cause the yes/no to loop.
 */