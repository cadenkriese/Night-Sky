#ifndef RENDERABLE_STAR_H
#define RENDERABLE_STAR_H

class RenderableStar {
public:
    /**
     * @brief Constructs a renderable star
     *
     * @param altitude the altitude of the star with respect to the observer
     * @param azimuth the azimuth of the star with respect to the observer
     * @param magnitude the brightness of the star with respect to the observer
     * @param temperature the temperature of the star
     */
    RenderableStar(float altitude, float azimuth, float magnitude, float temperature);

    float getAltitude() const;
    float getAzimuth() const;
    float getMagnitude() const;
    float getTemperature() const;

private:
    const float _ALTITUDE;
    const float _AZIMUTH;
    const float _MAGNITUDE;
    const float _TEMPERATURE;
};

#endif  // RENDERABLE_STAR_H
