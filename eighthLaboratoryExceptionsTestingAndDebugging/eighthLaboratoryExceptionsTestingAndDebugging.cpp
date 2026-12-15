/****************************************************
 * Автор:   Сабитов Ильнур                          *
 * Задание: Исключения, тестирование и отладка      *
 * Вариант: 28                                      *
 ****************************************************/

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// Converts one file line into a parcel mass
int parseMass(const string& text, int lineNumber) {
  size_t used;
  int mass;

  if (text.empty()) {
    throw invalid_argument(
      "Line " + to_string(lineNumber) + " is empty");
  }

  try {
    mass = stoi(text, &used);
  }
  catch (const invalid_argument&) {
    throw invalid_argument(
      "Line " + to_string(lineNumber) + ": integer is expected");
  }
  catch (const out_of_range&) {
    throw out_of_range(
      "Line " + to_string(lineNumber) + ": number does not fit into int");
  }

  // The whole line must be the number, a tail is a format error
  if (used != text.size()) {
    throw invalid_argument(
      "Line " + to_string(lineNumber) + ": extra characters after the number");
  }

  return mass;
}

// Reads every line of the file and collects the required totals
void readParcels(const string& path, int heavyThreshold, int& totalMass,
  int& heavyCount, int& parcelCount) {
  const int maxLineCount = 100;
  const int minMass = 1;
  const int maxMass = 30;

  ifstream input(path);
  string line;
  int lineNumber;
  int mass;

  if (!input) {
    throw runtime_error("Cannot open file: " + path);
  }

  lineNumber = 0;
  parcelCount = 0;
  totalMass = 0;
  heavyCount = 0;

  while (getline(input, line)) {
    ++lineNumber;
    if (lineNumber > maxLineCount) {
      throw out_of_range(
        "Line " + to_string(lineNumber) + ": no more than "
        + to_string(maxLineCount) + " lines allowed");
    }

    mass = parseMass(line, lineNumber);
    if (mass < minMass || mass > maxMass) {
      throw out_of_range(
        "Line " + to_string(lineNumber) + ": mass must be from "
        + to_string(minMass) + " to " + to_string(maxMass) + " kg");
    }

    totalMass = totalMass + mass;
    if (mass > heavyThreshold) {
      ++heavyCount;
    }
    ++parcelCount;
  }

  // A regular end of file is not an error, a failed read is
  if (input.bad()) {
    throw runtime_error("Read error while working with file: " + path);
  }

  if (parcelCount == 0) {
    throw runtime_error("File has no lines: " + path);
  }
}

int main() {
  const int heavyThreshold = 10;

  string path;
  int totalMass;
  int heavyCount;
  int parcelCount;

  // Input block: the file name comes as a separate line
  cout << "Enter the input file path: ";
  if (!getline(cin, path) || path.empty()) {
    cerr << "Cannot read the file path\n";
    return 1;
  }

  try {
    readParcels(path, heavyThreshold, totalMass, heavyCount, parcelCount);

    // Output block: only after all lines were read successfully
    cout << "Parcels read: " << parcelCount << "\n"
      << "Total mass: " << totalMass << " kg\n"
      << "Parcels heavier than " << heavyThreshold << " kg: " << heavyCount << "\n";
  }
  catch (const invalid_argument& error) {
    cerr << "Invalid number format: " << error.what() << "\n";
    return 1;
  }
  catch (const out_of_range& error) {
    cerr << "Value out of range: " << error.what() << "\n";
    return 1;
  }
  catch (const exception& error) {
    cerr << "Operation cannot be completed: " << error.what() << "\n";
    return 1;
  }

  return 0;
}