# Night Sky
Night Sky is my final project for CSCI 200: Foundations of Programming at the Colorado School of Mines. It takes date, time, latitude and longitude as input, and renders the stars that would be seen at that time and location using OpenGL. 
<p align="center">
  <img height="600" alt="A macOS window rendering stars of various colors" src="https://github.com/user-attachments/assets/25d06929-c6f1-4a18-9ca8-789c4e198d2f" />
  <br>
  <em>The stars as seen from the center of campus at the Colorado School of Mines on Nov 29, 2026.</em>
</p>


# Compiling
If on Mac or Linux, install sdl3 with Homebrew: `brew install sdl3`. If on Windows, download a development (devel) release of SDL3 for your system from https://github.com/libsdl-org/SDL/releases, decompress it and place it in the dependencies folder, and name it "sdl3_windows". Also, copy the x86 dll from x86_64-w64-mingw32/bin to the project root.

Then, download the latest release of glm from https://github.com/g-truc/glm/releases, decompress it and place it in dependencies. Make sure it is named "glm".

Finally, download GLAD from https://gen.glad.sh/#generator=c&api=gl%3D3.3&profile=gl%3Dcore%2Cgles1%3Dcommon, decompress it and place it in dependencies. Make sure it is named "glad".

From there, run `make`, wait for it to compile, and run the Night_Sky executable. 

# Usage
Upon running Night Sky, you will be prompted to enter a location and a date and time. The location should be a latitude followed by a letter for the cardinal direction, then a longitude followed by a letter for the cardinal direction. For example, 39.74974N 105.22252W.

The date and time should be specified in year-month-day hour:second with a 24 hour format for the time. For example, 2026-12-24 22:00 or 2027-1-1 00:00.

Clicking the window will capture your cursor and cause subsequent inputs to rotate the camera. To release your cursor, right click, press escape, or close the window.

# Star Data
The star positions are read from gaiadr3.csv, which can be exported from the Flatiron Institute's mirror of the Gaia satellite's Data Release 3* (https://flathub.flatironinstitute.org/v2beta/?init_catalog=gaiadr3). The columns must be (in order), the source id (source_id), right ascension (ra), declination (dec), brightness (phot_g_mean_mag), and color (bp_rp). I filtered to sources with phot_g_mean_mag < 6, which is a rough approximation of stars that can be seen with the naked eye.

\* Gaia is a satellite launched by the European space agency, it was active from 2014 - 2025. It traveled to the L2 lagrange point (one of five points where the gravity from earth and the sun cancel out) and spun in circles with specific precession to continiously catalogue the sky. It collected so much data that it is still being processed and will continue to be processed into at least 2030.
