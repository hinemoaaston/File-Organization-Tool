#include <fstream>
#include <filesystem>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
using namespace std;
namespace fs = std::filesystem;


fs::path finish(const map<string, set<string>>& sortedFolders, string folderToOrganize) {
	fs::path oldFolder = folderToOrganize;
	fs::path newFolder = oldFolder.parent_path() / (oldFolder.stem().string() + "(organized)");
	fs::copy(oldFolder, newFolder, fs::copy_options::recursive);

	for (const auto& [folder, files] : sortedFolders) {
		fs::create_directories(newFolder / folder);
		for (const auto& file : files) {
			fs::path filePath = file;
			fs::path from = newFolder / file;
			fs::path to = newFolder / folder / filePath.filename();
			fs::rename(from, to);
		}
	}

	for (const auto& item : fs::directory_iterator(newFolder)) {
		string dir = item.path().filename().string();
		if (sortedFolders.find(dir) == sortedFolders.end()) {
			fs::remove_all(item.path());
		}
	}
	return newFolder;
}

string _sort(const string& extension) {
    vector<string> docTypes = {".txt", ".rtf", ".docx", ".doc", ".pdf", ".odt", ".xlsx", ".pptx", ".csv"};
    vector<string> imageTypes = {".jpg", ".JPG", ".jpg~", ".png", ".gif", ".svg", ".webp"};
    vector<string> audioVideoTypes = {".mp3", ".wav", ".flac", ".mp4", ".mov", ".wmv"};
    vector<string> appTypes = {".exe", ".dmg", ".apk", ".bat"};
    vector<string> codeTypes = {".html", ".css", ".js", ".php", ".py", ".cpp", ".h"};

    if (find(docTypes.begin(), docTypes.end(), extension) != docTypes.end()) {
        return "Docs";
    }
    else if (find(imageTypes.begin(), imageTypes.end(), extension) != imageTypes.end()) {
        return "Image";
    }
    else if (find(audioVideoTypes.begin(), audioVideoTypes.end(), extension) != audioVideoTypes.end()) {
        return "Audio-Video";
    }
    else if (find(appTypes.begin(), appTypes.end(), extension) != appTypes.end()) {
        return "Applications-Programs";
    }
    else if (find(codeTypes.begin(), codeTypes.end(), extension) != codeTypes.end()) {
        return "Code";
    }
    else {
        return "Other";
    }
}

map<string, set<string>> sort(const fs::path& folderPath, const fs::path& rootPath) {
    map<string, set<string>> sorted;
    try {
        for (const auto& item : fs::directory_iterator(folderPath)) {
            if (item.is_regular_file()) {
                string ext = item.path().extension().string();
                string type = _sort(ext);
				string relativePath = fs::relative(item.path(), rootPath).string();
                sorted[type].insert(relativePath);
            }
            else if (item.is_directory()) {
                auto subMap = sort(item.path(), rootPath);

                for (const auto& [key, vec] : subMap) {
                    sorted[key].insert(vec.begin(), vec.end());
                }
            }
        }
    }
    catch (const fs::filesystem_error& e) {
        cerr << "Skipping folder: " << folderPath << "\n";
        cerr << "Reason: " << e.what() << endl;
    }
    return sorted;
}

void writeMap(const map<string, set<string>>& m, ofstream& outFile) {
    for (const auto& [category, items] : m) {
        outFile << category << ": " << endl;
        for (const string& item : items) {
            outFile << "     " << item << endl;
        }
        outFile << endl;
    }
}

void writeFolder(const fs::path& folderPath, ofstream& outFile, int depth = 0) {
    // Given a folder, write all the files (w/their type) and folders inside of it to an output (unsorted order)
    for (int i = 0; i < depth; i++) outFile << "     ";
    outFile << "[Folder] " << folderPath.filename() << endl;

    for (const auto& item : fs::directory_iterator(folderPath)) {
        if (item.is_regular_file()) {
            for (int i = 0; i < depth + 1; i++) outFile << "     ";
            outFile << "[File] " << item.path().filename() << endl;
        }
        else if (item.is_directory()) {
            writeFolder(item.path(), outFile, depth + 1);
        }
    }
}


int main() {
    // 1. Scan — Looks through all your files, reads info about them (name, type), then shows how the given folder looks
    // 2. Sort — It figures out where each file belongs. .jpg files go to Photos, .pdf files go to Documents, .mp4 files go to Videos, etc.
    // 3. Check for duplicates — Finds files that are identical and removes them
    // 4. Preview first — Before moving anything, it shows you exactly what it's going to do so you don't accidentally lose files
    // 5. Move the files — Then it actually sorts everything into clean folders
    // 6. Undo if needed — If something went wrong, you can run it again to reverse everything


    // Get the folder you want to organize
    string folderToOrganize;
    cout << "\nEnter the path to the folder you'd like to organize: ";
    getline(cin, folderToOrganize);

    fs::path folderPath = folderToOrganize;
    if (!fs::exists(folderPath)) {
        cerr << "Folder does not exist" << endl;
        return 1;
    }

    // 1. Scan — Looks through all your files, reads info about them (name, type), then shows how the given folder looks
    ofstream outFile("/Users/hinemoaaston/Documents/cs 235/FreeCodingProject/originalFolder.txt");
    if (!outFile) {
        cerr << "Error finding \"originalFolder.txt\"" << endl;
        return 1;
    }
    cout << "\nScanning all files and folders to " << folderPath.filename() << "\n";
    writeFolder(folderPath, outFile);
    outFile.close();
    cout << "...Scanned to \"originalFolder.txt\"..." << endl;


    // 2. Sort — It figures out where each file belongs. .jpg files go to Photos, .pdf files go to Documents, .mp4 files go to Videos, and Other
    // 3. Check for duplicates — Finds files that are identical and removes them
    map<string, set<string>> sorted = sort(folderPath, folderPath);

    // 4. Preview first — Before moving anything, it shows you exactly what it's going to do so you don't accidentally lose files
    cout << "\nFetching preview" << "\n";
    ofstream outFile2("/Users/hinemoaaston/Documents/cs 235/FreeCodingProject/newFolders.txt");
    if (!outFile2) {
        cerr << "Error finding \"newFolders.txt\"" << endl;
        return 1;
    }
    writeMap(sorted, outFile2);
    outFile2.close();
    cout << "...Preview printed to \"newFolders.txt\"..." << endl;

    // 5. Move the files — Then it actually sorts everything into clean folders
	fs::path completeFolder = finish(sorted, folderToOrganize);

    // 6. Undo if needed — If something went wrong, you can run it again to reverse everything


	// More ideas to improve this program
    	// 1. write test files
		// 2. make a copy of the folder you want to organize
		// 3. still haven't made an undo button/plug-in
    return 0;
};
