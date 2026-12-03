#include "input_helper.h"

#include "location.h"
#include "star.h"

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

vector<string> InputHelper::tokenizeString(const string& STR, const char& DELIMITER) {
    vector<string> result;
    size_t tokenStart = 0;
    size_t currentDelimiter = STR.find(DELIMITER);

    while (currentDelimiter != string::npos) {
        result.push_back(STR.substr(tokenStart, currentDelimiter - tokenStart));
        tokenStart = currentDelimiter + 1;
        currentDelimiter = STR.find(DELIMITER, tokenStart);
    }

    // Add the last token that the while loop misses
    result.push_back(STR.substr(tokenStart, string::npos));

    return result;
}

bool InputHelper::parseLocationCoordinate(const string& INPUT, const char POSITIVE_DIRECTION, const char NEGATIVE_DIRECTION, const double MAX_VALUE, double& output) {
    if (INPUT.size() < 2) {
        return false;  // Need at least one number and letter
    }

    const char DIRECTION = INPUT.back();
    double sign;
    if (DIRECTION == POSITIVE_DIRECTION) {
        sign = 1.0;
    } else if (DIRECTION == NEGATIVE_DIRECTION) {
        sign = -1.0;
    } else {
        return false;
    }

    const string COORD_STR = INPUT.substr(0, INPUT.size() - 1);
    try {
        size_t parsedCharCount = 0;
        const double COORD = stod(COORD_STR, &parsedCharCount);

        // Ensure there aren't any extra random letters in the input
        if (parsedCharCount != COORD_STR.size()) {
            return false;
        }

        // Ensure valid bounds (0-MAX_VALUEº before sign is assigned)
        if (COORD < 0 || COORD > MAX_VALUE) {
            return false;
        }

        output = sign * COORD;
        return true;
    } catch (...) {
        return false;
    }
}

double InputHelper::stodWithDefault(const string& INPUT, const double DEFAULT_VALUE) {
    if (INPUT == "") {
        return DEFAULT_VALUE;
    } else {
        return stod(INPUT);
    }
}

vector<Star> InputHelper::loadStarsFromCSV(const string& FILE_NAME) {
    vector<Star> stars;
    ifstream dataIn(FILE_NAME);

    if (dataIn.fail()) {
        throw runtime_error("Could not load stars from file: " + FILE_NAME);
    }

    string firstLine;
    getline(dataIn, firstLine);
    const vector<string> FIRST_LINE_TOKENS = tokenizeString(firstLine, ',');
    if (FIRST_LINE_TOKENS.at(0) != "source_id") {
        throw runtime_error("invalid or missing source_id column in " + FILE_NAME + " \"" + FIRST_LINE_TOKENS.at(0) + "\"");
    } else if (FIRST_LINE_TOKENS.at(1) != "ra") {
        throw runtime_error("invalid or missing ra column in " + FILE_NAME + " \"" + FIRST_LINE_TOKENS.at(1) + "\"");
    } else if (FIRST_LINE_TOKENS.at(2) != "dec") {
        throw runtime_error("invalid or missing dec column in " + FILE_NAME + " \"" + FIRST_LINE_TOKENS.at(2) + "\"");
    } else if (FIRST_LINE_TOKENS.at(3) != "phot_g_mean_mag") {
        throw runtime_error("invalid or missing phot_g_mean_mag column in " + FILE_NAME + " \"" + FIRST_LINE_TOKENS.at(3) + "\"");
    } else if (FIRST_LINE_TOKENS.at(4) != "bp_rp") {
        throw runtime_error("invalid or missing bp_rp column in " + FILE_NAME + " \"" + FIRST_LINE_TOKENS.at(4) + "\"");
    }

    string currentLine;
    while (getline(dataIn, currentLine)) {
        const vector<string> TOKENS = tokenizeString(currentLine, ',');
        const size_t SOURCE_ID = stoull(TOKENS.at(0));
        const double RIGHT_ASCENSION = stod(TOKENS.at(1));
        const double DECLINATION = stod(TOKENS.at(2));
        const double MAGNITUDE = stod(TOKENS.at(3));
        // Some entries are missing a color value
        const double COLOR = stodWithDefault(TOKENS.at(4), 0.0);

        const Star STAR(SOURCE_ID, RIGHT_ASCENSION, DECLINATION, MAGNITUDE, COLOR);
        stars.push_back(STAR);
    }

    return stars;
}

string InputHelper::readFile(const string& FILE_NAME) {
    ifstream dataIn(FILE_NAME);

    if (dataIn.fail()) {
        throw runtime_error("Could not load file: " + FILE_NAME);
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
            continue;  // Require exactly two arguments separated by a space
        }

        // If parsing fails, try again.
        if (!parseLocationCoordinate(tokens[0], 'N', 'S', 90.0, latitude)) {
            continue;
        }
        if (!parseLocationCoordinate(tokens[1], 'E', 'W', 180.0, longitude)) {
            continue;
        }

        return Location(latitude, longitude);
    }
}

chrono::system_clock::time_point InputHelper::promptForTime() {
    string currentLine;
    cout << "Enter a date and time in your timezone (YYYY-mm-dd HH:MM) > ";
    while (getline(cin, currentLine)) {
        tm parsedTime{};
        parsedTime.tm_isdst = -1; // -1 means daylight savings should be derived from the date
        istringstream currentLineStream(currentLine);
        currentLineStream >> get_time(&parsedTime, "%Y-%m-%d %H:%M");

        if (currentLineStream.fail()) {
            cout << "Enter a date and time in your timezone (YYYY-mm-dd HH:MM) > ";
        } else {  // Success
            return chrono::system_clock::from_time_t(mktime(&parsedTime));
        }
    }

    cout << endl;
    throw std::runtime_error("Input ended");
}
