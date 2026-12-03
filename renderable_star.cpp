#include "renderable_star.h"

RenderableStar::RenderableStar(float ALTITUDE, float AZIMUTH, float MAGNITUDE, float TEMPERATURE) : _ALTITUDE(ALTITUDE), _AZIMUTH(AZIMUTH), _MAGNITUDE(MAGNITUDE), _TEMPERATURE(TEMPERATURE) {
}

float RenderableStar::getAltitude() const {
    return _ALTITUDE;
}

float RenderableStar::getAzimuth() const {
    return _AZIMUTH;
}

float RenderableStar::getMagnitude() const {
    return _MAGNITUDE;
}

float RenderableStar::getTemperature() const {
    return _TEMPERATURE;
}
