#ifndef LOCATION_H
#define LOCATION_H

class Location {
public:
    Location(double, double);
    double getLatitude() const;
    double getLongitude() const;

private:
    double _latitude;
    double _longitude;
};

#endif  // LOCATION_H
