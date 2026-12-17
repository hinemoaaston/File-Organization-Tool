// top of tests.cpp
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <set>
#include <map>
#include <algorithm>
#include <vector>
using namespace std;
namespace fs = std::filesystem;

// Forward declarations only — defined in main.cpp
string _sort(const string& extension);
map<string, set<string>> sort(const fs::path& folderPath);

// ... rest of your tests