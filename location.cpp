#include "location.h"

Location::Location(double latitude, double longitude) {
    // Clamp latitude to -90, 90
    if (latitude < -90.0) {
        latitude = -90.0;
    } else if (latitude > 90.0) {
        latitude = 90.0;
    }

    // Clamp longitude to -180, 180
    if (longitude < -180.0) {
        longitude = -180.0;
    } else if (longitude > 180.0) {
        longitude = 180.0;
    }

    _latitude = latitude;
    _longitude = longitude;
}

double Location::getLatitude() const {
    return _latitude;
}

double Location::getLongitude() const {
    return _longitude;
}
