#version 330 core

uniform sampler2D temperatureLUT;

in float vTemperature;
in float vPointSize;

out vec4 fColor;

void main() {
    vec2 circCoord = 2.f * gl_PointCoord - 1.f;
    float radius = length(circCoord);
    // Discard pixels not in the unit circle
    if (radius > 1.f) {
        discard;
    }

    float glow = pow(0.1f / radius, 2.3f);
    glow *= 1.f - smoothstep(0.3f, 1.f, radius);
       
    // Add color
    vec3 luminanceWeights = vec3(0.2126f, 0.7152f, 0.0722f);
    float u = (vTemperature - 1000.f) / 29000.f; // -1,000 because the temperature LUT starts at 1,000ºK
    vec3 color = texture(temperatureLUT, vec2(u, 0.5f)).rgb; 
    color = glow * color / dot(color, luminanceWeights);
	
    // Tonemapping
    color = tanh(min(color, vec3(10.f)));
    
    fColor = vec4(color, 1.f);
}