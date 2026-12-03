/* CSCI 200: Final Project: Night Sky
 *
 * Author: Caden Kriese
 *
 * Renders the stars in the sky given a date, time, and location on Earth
 */

#include "camera.h"
#include "input_helper.h"
#include "location.h"
#include "renderable_star.h"
#include "renderer.h"
#include "star.h"

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include <SDL3/SDL.h>
#include <glad/gl.h>

using namespace std;

const float MOUSE_SENSITIVITY = 0.003f;

void make_window_with_opengl(SDL_Window*& pWindow, SDL_GLContext& glContext) {
    // Set OpenGL version to 3.3 Core Profile
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

    // Use sRGB color space
    SDL_GL_SetAttribute(SDL_GL_FRAMEBUFFER_SRGB_CAPABLE, 1);

    // Handle scaling for high resolution displays
    const float DISPLAY_SCALE = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    // Create a window with SDL
    const SDL_WindowFlags WINDOW_FLAGS = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;
    pWindow = SDL_CreateWindow("Night Sky", (int) (1280 * DISPLAY_SCALE), (int) (720 * DISPLAY_SCALE), WINDOW_FLAGS);
    if (pWindow == nullptr) {
        throw runtime_error("SDL_CreateWindow() error: " + string(SDL_GetError()));
    }
    glContext = SDL_GL_CreateContext(pWindow);
    if (glContext == nullptr) {
        throw runtime_error("SDL_CreateContext() error: " + string(SDL_GetError()));
    }

    SDL_GL_MakeCurrent(pWindow, glContext);
    SDL_GL_SetSwapInterval(1);  // Enable vsync
    SDL_SetWindowPosition(pWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(pWindow);
}

int main() try {
    // Set up SDL
    SDL_SetAppMetadata("Night Sky", "1.0", "codes.caden.night-sky");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        cerr << "SDL_Init() error: " << SDL_GetError() << endl;
        return 1;
    }

    // Prompt for input
    const Location LOCATION = InputHelper::promptForLocation();
    const chrono::system_clock::time_point TIME = InputHelper::promptForTime();
    // Load star positions from data file
    const vector<Star> STARS = InputHelper::loadStarsFromCSV("gaiadr3.csv");

    // Convert stars to renderable ones, filter for stars above the horizon (altitude of 0º)
    vector<RenderableStar> visibleStars;

    for (size_t i = 0; i < STARS.size(); i++) {
        const RenderableStar RENDERABLE_STAR = STARS.at(i).getRenderableStar(LOCATION, TIME);
        if (RENDERABLE_STAR.getAltitude() > 0) {
            visibleStars.push_back(RENDERABLE_STAR);
        }
    }

    // Make a window
    SDL_Window* pWindow;
    SDL_GLContext glContext;
    make_window_with_opengl(pWindow, glContext);
    // GLAD manages loading OpenGL functions from graphics drivers
    if (!gladLoadGL((GLADloadfunc) SDL_GL_GetProcAddress) || !GLAD_GL_VERSION_3_3) {
        throw runtime_error("Could not load OpenGL 3.3");
    }

    // Put Renderer in a dedicated scope so it is destructed before the OpenGL cleanup
    {
        Renderer renderer(pWindow, STARS.size());
        Camera camera;
        bool relativeMouseMode = false;  // Is the mouse captured and being used to control the camera

        // Draw loop
        bool done = false;
        while (!done) {
            // Input handling
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    done = true;
                }
                if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                    done = true;
                }
                // Update OpenGL viewport dimensions when a resize occurs
                if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                    renderer.resizeViewport();
                }
                if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                    relativeMouseMode = !relativeMouseMode;
                    SDL_SetWindowRelativeMouseMode(pWindow, relativeMouseMode);
                }
                if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
                    relativeMouseMode = false;
                    SDL_SetWindowRelativeMouseMode(pWindow, relativeMouseMode);
                }
                if (event.type == SDL_EVENT_MOUSE_MOTION && relativeMouseMode) {
                    camera.setYaw(camera.getYaw() + MOUSE_SENSITIVITY * event.motion.xrel);
                    camera.setPitch(camera.getPitch() - MOUSE_SENSITIVITY * event.motion.yrel);
                }
            }

            // Skip drawing when the window is minimized
            if (SDL_GetWindowFlags(pWindow) & SDL_WINDOW_MINIMIZED) {
                SDL_Delay(10);
                continue;
            }

            // Draw
            renderer.draw(visibleStars, camera);
        }
    }

    // Cleanup
    SDL_GL_DestroyContext(glContext);
    SDL_DestroyWindow(pWindow);
    SDL_Quit();

    return 0;
} catch (const runtime_error& ERR) {
    // make_window_with_opengl() and some methods in Renderer
    // can throw runtime errors, which all get caught here
    // and terminate the program
    cerr << ERR.what() << endl;
    return 1;
} catch (const invalid_argument& ERR) {
    // The CSV loading conversions throw an invalid argument
    // for malformed CSV data
    cerr << "Invalid argument in CSV data: " << ERR.what() << endl;
    return 1;
} catch (const out_of_range& ERR) {
    cerr << "Invalid format of CSV data: " << ERR.what() << endl;
    return 1;
}
