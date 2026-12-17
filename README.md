**File Organization Tool**

A C++17 command-line tool that sorts the files in a folder into categories by file type. It works on a copy, so your original folder isn’t changed.

**How it works**
1. You enter the path to a folder.
2. The tool records the folder’s current structure in originalFolder.txt.
3. It scans all subfolders and writes the planned categories to newFolders.txt.
4. It creates <folder name>(organized) next to the original and sorts the files there.

**Categories**
Folder	File types
Docs:	.txt .rtf .doc .docx .odt .pdf .xlsx .pptx .csv
Image:	.jpg .JPG .jpg~ .png .gif .svg .webp
Audio-Video:	.mp3 .wav .flac .mp4 .mov .wmv
Applications-Programs:	.exe .dmg .apk .bat
Code:	.html .css .js .php .py .cpp .h
Other:	Everything else

**Run it**
You need a compiler that supports C++17.

g++ -std=c++17 MainCode.cpp -o organizer
./organizer

Enter the folder path without quotation marks. The two text files are saved in the directory you run the program from.

**Current limitations**
- Files with the same name in different subfolders can overwrite each other in the organized copy. Your originals remain.
- The original subfolder structure isn’t kept in the copy.
- It stops with an error if the (organized) folder already contains the same files.
- It starts sorting without asking for confirmation.
- Most extensions are case-sensitive (for example, .PDF goes to Other).
