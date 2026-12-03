#include "renderer.h"

#include "camera.h"
#include "input_helper.h"

#include <stdexcept>
#include <string>
#include <vector>

#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

const float VERTICAL_FOV = 45.f;  // In degrees

Renderer::Renderer(SDL_Window* const P_Window, const size_t MAX_STARS) : _pWindow(P_Window) {
    SDL_GetWindowSizeInPixels(_pWindow, &_viewportWidth, &_viewportHeight);

    makeShaderProgram();
    makeBuffers(MAX_STARS);
    loadTemperatureLUT();
    glEnable(GL_FRAMEBUFFER_SRGB);    // Use sRGB color space in OpenGL
    glEnable(GL_PROGRAM_POINT_SIZE);  // Allow modifying point size from vertex shader
    glEnable(GL_BLEND);               // Enable blending to let overlapping stars accumulate light
    glBlendFunc(GL_ONE, GL_ONE);      // Even (1:1) blending
}

Renderer::~Renderer() {
    glDeleteBuffers(1, &_vertexBufferObject);
    glDeleteVertexArrays(1, &_vertexArrayObject);
    glUseProgram(0);  // Stop using the program before deleting it
    glDeleteProgram(_shaderProgram);
    glDeleteTextures(1, &_temperatureLUTTexture);
}

void Renderer::draw(const vector<RenderableStar>& STARS, const Camera& CAMERA) {
    glViewport(0, 0, _viewportWidth, _viewportHeight);

    glClearColor(0.f, 0.f, 0.f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(_shaderProgram);

    const glm::mat4 VIEW = CAMERA.getView();
    const int VIEW_LOC = glGetUniformLocation(_shaderProgram, "view");
    glUniformMatrix4fv(VIEW_LOC, 1, GL_FALSE, glm::value_ptr(VIEW));

    const glm::mat4 PROJECTION = glm::perspective(glm::radians(VERTICAL_FOV), (float) _viewportWidth / (float) _viewportHeight, 0.1f, 100.0f);
    const int PROJ_LOC = glGetUniformLocation(_shaderProgram, "projection");
    glUniformMatrix4fv(PROJ_LOC, 1, GL_FALSE, glm::value_ptr(PROJECTION));

    glBindBuffer(GL_ARRAY_BUFFER, _vertexBufferObject);
    glBufferSubData(GL_ARRAY_BUFFER, 0, (long) (STARS.size() * sizeof(RenderableStar)), STARS.data());

    glBindVertexArray(_vertexArrayObject);
    glDrawArrays(GL_POINTS, 0, (int) STARS.size());

    SDL_GL_SwapWindow(_pWindow);
}

void Renderer::resizeViewport() {
    SDL_GetWindowSizeInPixels(_pWindow, &_viewportWidth, &_viewportHeight);
}

unsigned int Renderer::compileShader(const string SHADER_FILE, const GLenum TYPE) const {
    const string SHADER_SOURCE = InputHelper::readFile(SHADER_FILE);
    const char* const P_SHADER_SOURCE_C_STR = SHADER_SOURCE.c_str();
    unsigned int shader;
    shader = glCreateShader(TYPE);
    glShaderSource(shader, 1, &P_SHADER_SOURCE_C_STR, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        throw runtime_error("Shader compilation failed: " + string(infoLog));
    }

    return shader;
}

void Renderer::makeShaderProgram() {
    const unsigned int VERTEX_SHADER = compileShader("shaders/star.vert", GL_VERTEX_SHADER);
    const unsigned int FRAGMENT_SHADER = compileShader("shaders/star.frag", GL_FRAGMENT_SHADER);

    _shaderProgram = glCreateProgram();

    glAttachShader(_shaderProgram, VERTEX_SHADER);
    glAttachShader(_shaderProgram, FRAGMENT_SHADER);
    glLinkProgram(_shaderProgram);

    int success;
    char infoLog[512];
    glGetProgramiv(_shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(_shaderProgram, 512, NULL, infoLog);
        throw runtime_error("Shader program creation failed: " + string(infoLog));
    }

    glUseProgram(_shaderProgram);
    glDeleteShader(VERTEX_SHADER);
    glDeleteShader(FRAGMENT_SHADER);
}

void Renderer::makeBuffers(const size_t MAX_STARS) {
    glGenBuffers(1, &_vertexBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, _vertexBufferObject);

    glGenVertexArrays(1, &_vertexArrayObject);
    glBindVertexArray(_vertexArrayObject);

    glBufferData(GL_ARRAY_BUFFER, (long) (MAX_STARS * sizeof(RenderableStar)), NULL, GL_STATIC_DRAW);

    // Vertex buffer structure
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(RenderableStar), (void*) 0);                    // Altitude & Azimuth
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(RenderableStar), (void*) (2 * sizeof(float)));  // Magnitude
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(RenderableStar), (void*) (3 * sizeof(float)));  // Color

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
}

void Renderer::loadTemperatureLUT() {
    // The Temperature LUT is a look up table of RGB values corresponding to
    // radiation from a black body at 1,000ºK to 30,000ºK generated using code
    // adapted from Dr. Dan Bruton, http://www.midnightkite.com/color.html
    SDL_Surface* const P_LUT = SDL_LoadPNG("TemperatureLUT.png");

    if (P_LUT == nullptr) {
        throw runtime_error("SDL_LoadPNG() error: " + string(SDL_GetError()));
    }

    _temperatureLUTTexture = 0;
    glGenTextures(1, &_temperatureLUTTexture);
    glBindTexture(GL_TEXTURE_2D, _temperatureLUTTexture);

    // Use linear interpolation to approximate values between pixels
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // CLAMP_TO_EDGE repeats the outer color infinitely, which causes
    // stars with a temperature below 1,000ºK or above 30,000ºK to be
    // the same color as a 1,000ºK or 30,000ºK star, respectively
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_SRGB8, P_LUT->w, P_LUT->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, P_LUT->pixels);

    SDL_DestroySurface(P_LUT);
}
