#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <string>
#include <vector>
using namespace std;

typedef vector<string> Row;

vector<Row> readTXT(string filename);
bool writeTXT(string filename, vector<Row> rows);
bool appendTXT(string filename, Row row);
Row findRow(vector<Row> rows, int colIndex, string value);
bool rowExists(vector<Row> rows, int colIndex, string value);
bool updateField(string filename, string key, int colIndex, string newValue);
string generateNextId(string filename, string prefix, int digits = 4);

#endif