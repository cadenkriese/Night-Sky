#ifndef LOCATION_H
#define LOCATION_H

class Location {
public:
    /**
     * @brief constructs a location that holds a latitude and longitude
     *
     * @param latitude the latitude of the location
     * @param longitude the longitude of the location
     */
    Location(double latitude, double longitude);

    double getLatitude() const;
    double getLongitude() const;

private:
    double _latitude;
    double _longitude;
};

#endif  // LOCATION_H
