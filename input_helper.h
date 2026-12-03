#ifndef INPUT_HELPER_H
#define INPUT_HELPER_H

#include "location.h"
#include "star.h"

#include <chrono>
#include <string>
#include <vector>

class InputHelper {
private:
    /**
     * @brief Splits a string into substrings using a deliminator
     */
    static std::vector<std::string> tokenizeString(const std::string&, const char&);

    /**
     * @brief Parses a location coordinate, like latitude or longitude in degrees, using a trailing letter to indicate the positive direction
     *
     * @param INPUT the string to be parsed
     * @param POSITIVE_DIRECTION the trailing character that, if found, indicates the coordinate is positive.
     * @param NEGATIVE_DIRECTION the trailing character that, if found, indicates the coordinate is negative.
     * @param MAX_VALUE the maximum acceptable value
     * @param output the value of the coordinate from -MAX_VALUE to MAX_VALUE
     *
     * @return true for success, false for failure
     */
    static bool parseLocationCoordinate(const std::string& INPUT, const char POSITIVE_DIRECTION, const char NEGATIVE_DIRECTION, const double MAX_VALUE, double& output);

    /**
     * @brief runs stod, or, if the input is empty, returns the default.
     *
     * @param INPUT the string to convert to a double
     * @param DEFAULT_VALUE the value to return if the string is empty
     */
    static double stodWithDefault(const std::string& INPUT, const double DEFAULT_VALUE);

public:
    /**
     * @brief Prompts for a location from an input string of the form 39.74974N 105.22252W, for example
     */
    static Location promptForLocation();

    /**
     * @brief Prompts for a time in the format YYYY-mm-dd HH:MM
     */
    static std::chrono::system_clock::time_point promptForTime();

    /**
     * @brief loads the given path and parses it as a CSV with columns source_id,ra,dec,phot_g_mean_mag,bp_rp
     */
    static std::vector<Star> loadStarsFromCSV(const std::string&);

    /**
     * @brief reads the entire file at the given path into a single string
     */
    static std::string readFile(const std::string&);
};

#endif  // INPUT_HELPER_H
