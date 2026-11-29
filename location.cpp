#include "location.h"

// TODO integrate requirements of -90º to 90º lat and -180º to 180º long
Location::Location(double latitude, double longitude) : _LATITUDE(latitude), _LONGITUDE(longitude) {}

double Location::getLatitude() const {
    return _LATITUDE;
}

double Location::getLongitude() const {
    return _LONGITUDE;
}