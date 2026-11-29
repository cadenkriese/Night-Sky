#include "input_helper.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "location.h"
#include "star.h"

using namespace std;

vector<string> InputHelper::tokenizeString(const string& STR, const char& DELIMINATOR) {
    vector<string> result;
    size_t tokenStart = 0;
    size_t currentDeliminator = STR.find(DELIMINATOR);
    
    while (currentDeliminator != string::npos) {
        result.push_back(STR.substr(tokenStart, currentDeliminator - tokenStart));
        tokenStart = currentDeliminator + 1;
        currentDeliminator = STR.find(DELIMINATOR, tokenStart);
    }
    
    // Add the last token that the while loop misses
    result.push_back(STR.substr(tokenStart, string::npos));
    
    return result;
}

bool InputHelper::parseLocationCoordinate(const string& INPUT, const char POSITIVE_DIRECTION, const char NEGATIVE_DIRECTION, double& output) {
    if (INPUT.size() < 2) {
        return false; // Need at least one number and letter
    }
    
    char direction = INPUT.back();
    double sign;
    if (direction == POSITIVE_DIRECTION) {
        sign = 1.0;
    } else if (direction == NEGATIVE_DIRECTION) {
        sign = -1.0;
    } else {
        return false;
    }
    
    string coordinateStr = INPUT.substr(0, INPUT.size() - 1);
    try {
        size_t parsedCharCount = 0;
        double coordinate = stod(coordinateStr, &parsedCharCount);

        // Ensure there aren't any extra random letters in the input
        if (parsedCharCount != coordinateStr.size()) {
            return false;
        }

        // Ensure valid bounds (0-180º before sign is assigned)
        if (coordinate < 0 || coordinate > 180) {
            return false;
        }

        output = sign * coordinate;
        return true;
    } catch (...) {
        return false;
    }
}

vector<Star> InputHelper::loadStarsFromCSV(const string& fileName) {
    vector<Star> stars;
    ifstream dataIn(fileName);
    
    if (dataIn.fail()) {
        throw runtime_error("Could not load stars from file: " + fileName);
    }
    
    string firstLine;
    getline(dataIn, firstLine);
    const vector<string> firstLineTokens = tokenizeString(firstLine, ',');
    if (firstLineTokens[0] != "source_id") {
        throw runtime_error("invalid or missing source_id column in " + fileName + " \"" + firstLineTokens[0] + "\"");
    } else if (firstLineTokens[1] != "ra") {
        throw runtime_error("invalid or missing ra column in " + fileName + " \"" + firstLineTokens[1] + "\"");
    } else if (firstLineTokens[2] != "dec") {
        throw runtime_error("invalid or missing dec column in " + fileName + " \"" + firstLineTokens[2] + "\"");
    } else if (firstLineTokens[3] != "phot_g_mean_mag") {
        throw runtime_error("invalid or missing phot_g_mean_mag column in " + fileName + " \"" + firstLineTokens[3] + "\"");
    } else if (firstLineTokens[4] != "bp_rp") {
        throw runtime_error("invalid or missing bp_rp column in " + fileName + " \"" + firstLineTokens[4] + "\"");
    }
    
    string currentLine;
    while (getline(dataIn, currentLine)) {
        vector<string> tokens = tokenizeString(currentLine, ',');
        // TODO consider try catch
        size_t sourceId = stoull(tokens[0]);
        double rightAscension = stod(tokens[1]);
        double declination = stod(tokens[2]);
        double magnitude = stod(tokens[3]);
        double color = stod(tokens[4]);
        
        Star star(sourceId, rightAscension, declination, magnitude, color);
        stars.push_back(star);
    }
    
    return stars;
}

string InputHelper::readFile(const string& fileName) {
    ifstream dataIn(fileName);
    
    if (dataIn.fail()) {
        throw runtime_error("Could not load file: " + fileName);
    }

    string output;
    string currentLine;
    while (getline(dataIn, currentLine)) {
        output.append(currentLine + "\n");
    }

    return output;
}

Location InputHelper::promptForLocation() {
    string input;
    double latitude;
    double longitude;
    
    while (true) {
        cout << "Enter a latitude and longitude in the form 39.74974N 105.22252W > ";
        if (!getline(cin, input)) {
            cout << endl;
            throw std::runtime_error("Input ended");
        }

        vector<string> tokens = tokenizeString(input, ' ');
        if (tokens.size() != 2) {
            continue; // Require exactly two arguments separated by a space
        }

        // If parsing fails, try again.
        if (!parseLocationCoordinate(tokens[0], 'N', 'S', latitude)) {
            continue; 
        }
        if (!parseLocationCoordinate(tokens[1], 'E', 'W', longitude)) {
            continue;
        }
        
        return Location(latitude, longitude);
    }
}

chrono::system_clock::time_point InputHelper::promptForTime() {
    tm tm{};
    string currentLine;
    cout << "Enter a date and time in your timezone (YYYY-mm-dd HH:MM) > ";
    while (getline(cin, currentLine)) {
        istringstream currentLineStream( currentLine );
        currentLineStream >> get_time(&tm, "%Y-%m-%d %H:%M");

        if (currentLineStream.fail()) {
            cout << "Enter a date and time in your timezone (YYYY-mm-dd HH:MM) > ";
        } else { // Success
           return chrono::system_clock::from_time_t(mktime(&tm));
        }

    }
    
    cout << endl;
    throw std::runtime_error("Input ended");
}
