#include "filehandler.h"
#include <fstream>
#include <iostream>

// Helper 1: Split one comma-separated line into fields
Row parseLine(string line) {
    Row fields;
    string word = "";
    bool inQuotes = false;

    for (int i = 0; i < line.length(); i++) {
        if (line[i] == '"') {
            inQuotes = !inQuotes;
        }
        else if (line[i] == ',' && !inQuotes) {
            fields.push_back(word);
            word = "";
        }
        else {
            word = word + line[i];
        }
    }
    fields.push_back(word);
    return fields;
}

// Helper 2: Turn a Row back into one comma-separated line
string formatLine(Row row) {
    string line = "";

    for (int i = 0; i < row.size(); i++) {
        if (i > 0) line = line + ",";

        // Check if this field has a comma inside it
        bool hasComma = false;
        for (int j = 0; j < row[i].length(); j++) {
            if (row[i][j] == ',') {
                hasComma = true;
            }
        }

        if (hasComma) {
            line = line + "\"" + row[i] + "\"";
        }
        else {
            line = line + row[i];
        }
    }
    return line;
}

// 1. Read all data rows from a TXT file (skips header line)
vector<Row> readTXT(string filename) {
    vector<Row> rows;
    ifstream file(filename);
    if (!file) return rows;

    string line;
    getline(file, line); // Skip the first header row

    while (getline(file, line)) {
        if (line != "") {
            rows.push_back(parseLine(line));
        }
    }

    file.close();
    return rows;
}

// 2. Keep the header row and overwrite all data rows
bool writeTXT(string filename, vector<Row> rows) {
    ifstream inFile(filename);
    if (!inFile) return false;

    string header;
    getline(inFile, header);
    inFile.close();

    ofstream outFile(filename);
    if (!outFile) return false;

    outFile << header << endl;
    for (int i = 0; i < rows.size(); i++) {
        outFile << formatLine(rows[i]) << endl;
    }

    outFile.close();
    return true;
}

// 3. Add one new row at the very end of the file
bool appendTXT(string filename, Row row) {
    ofstream outFile(filename, ios::app);
    if (!outFile) return false;

    outFile << formatLine(row) << endl;
    outFile.close();
    return true;
}

// 4. Linear search: find first row where row[colIndex] == value
Row findRow(vector<Row> rows, int colIndex, string value) {
    for (int i = 0; i < rows.size(); i++) {
        if (colIndex < rows[i].size() && rows[i][colIndex] == value) {
            return rows[i];
        }
    }
    return Row(); // empty Row if not found
}

// 5. Return true if any row has value in colIndex
bool rowExists(vector<Row> rows, int colIndex, string value) {
    Row found = findRow(rows, colIndex, value);
    if (found.size() > 0) return true;
    return false;
}

// 6. Find row by first column (key), change one field, and save
bool updateField(string filename, string key, int colIndex, string newValue) {
    vector<Row> rows = readTXT(filename);
    bool updated = false;

    for (int i = 0; i < rows.size(); i++) {
        if (rows[i].size() > 0 && rows[i][0] == key) {
            rows[i][colIndex] = newValue;
            updated = true;
            break;
        }
    }

    if (!updated) return false;
    return writeTXT(filename, rows);
}

// 7. Find highest ID number and return the next one with leading zeros
string generateNextId(string filename, string prefix, int digits) {
    vector<Row> rows = readTXT(filename);
    int maxNum = 0;

    for (int i = 0; i < rows.size(); i++) {
        string id = rows[i][0];
        string numPart = id.substr(prefix.length()); // e.g. "0018" from "BK-0018"
        int num = stoi(numPart);                     // convert "0018" to 18

        if (num > maxNum) {
            maxNum = num;
        }
    }

    string nextNum = to_string(maxNum + 1);          // e.g. "19"
    while (nextNum.length() < digits) {
        nextNum = "0" + nextNum;                     // pad to "0019"
    }

    return prefix + nextNum;                         // return "BK-0019"
}