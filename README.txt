Night Sky
Caden Kriese, CSCI 200, Section A, Fall 2026

PROBLEM DESCRIPTION
Night Sky takes a latitude, longitude, date, and time as input and renders the stars in the night sky as seen at that location and time. It reads star positions from a data file that I exported from the GAIA satellite Data Release 3 (DR3).

PROGRAM DOCUMENTATION
To run Night Sky, simply build with make and run the resulting executable. There are three dependencies, SDL3 OpenGL, and OpenGL Math (glm). glm is a header only library which is included in the dependencies folder. Official SDL3 DLLs for Windows are also in the dependencies folder. For Mac and Linux, it is assumed that SDL3 has been installed with Homebrew (https://brew.sh).

When executing the program, you will be prompted to enter a location and a date and time. The location should be a latitude followed by a letter for the cardinal direction, then a longitude followed by a letter for the cardinal direction. For example, "39.74974N 105.22252W" without quotation marks.
The date and time should be specified in year-month-day hour:second with a 24 hour format for the time. For example, 2026-12-24 22:00 or 2027-1-1 00:00.

For extension, I recommend adding UI controls using Dear ImGui, some features this would enable include:
    - The time could be changed with sliders or text input. This would require recomputing the RenderableStar vector which may cause a noticeable hitch.
    - Animation could be added with pause play rewind and fastforward buttons to see how the stars move throughout the night. This would require recomputing the RenderableStar vector on every frame, which may make the framerate very poor. I would consider shifting the calculation in star.cpp to be in star.vert. There is nothing inherently stopping this as each calculation is unique to the star so it may be run in parralel on the GPU to reach an interactive framerate with animation.
    - The location could be changed without rebooting the program by entering it in a text box. This would also require recomputing the RenderableStar vector, which may cause a noticeable hitch.

CLASS DESCRIPTION 
The most interesting custom class for this project is Star, which encapsulates the data needed to identify, locate and color a single star in the sky. Its private members align exactly with the columns in the csv file I exported from the Gaia data. It also contains the method getRenderableStar, which is the crux of this entire program. It combines the Gaia data with the user's input to determine where the star is for a given observer, which is then fed to the vertex shader to ultimately determine where the pixels appear on screen. The resulting code to generate the visibleStars vector in main.cpp is simple and legible because of this encapsulation; I simply call getRenderableStar on each Star and check if the resulting altitude is above 0º for that observer to determine if it is visible.

LIST DATA STRUCTURE
I used a vector to hold Stars. An array would give minimal benefit and is a poor fit because the number of stars in the csv file is not known ahead of time, which is why a vector, which handles resizes for me, is a better fit.
I used the Star vector to iterate through the Stars, calculate their RenderableStar version, filter those RenderableStars based on which ones are above the horizon (altitude > 0º), and finally feed to OpenGL as a vertex buffer which then gets rendered through my vertex and fragment shaders.
For the handoff to OpenGL, a vector is very helpful because OpenGL expects a contiguous block of memory. If this were a linked list, for example, I would have to iterate through the entire list and copy each item into the buffer. Whereas with the contiguous storage of a vector, I can simply update the buffer with the vector's .data() method.

FILE I/O
The star positions are read from gaiadr3.csv, which I exported from the Flatiron Institute's mirror of the Gaia satellite's Data Release 3* (https://flathub.flatironinstitute.org/v2beta/?init_catalog=gaiadr3). I included the position which are the right ascension (ra) and declination (angles), brightness (phot_g_mean_mag) and color (bp_rp). File I/O was necessary becuse it's the most convenient way to load the data into memory, and it allows people to filter the Gaia data differently than I did and view different sets of the stars.

* Gaia is a satellite launched by the European space agency, it was active from 2014 - 2025. It traveled to the L2 lagrange point (one of five points where the gravity from earth and the sun cancel out) and spun in circles with specific precession to continiously catalogue the sky. It collected so much data that it is still being processed and will continue to be processed into at least 2030. Its database has billions of stars, but I filtered for ones with a magnitude <6 (lower is brighter) which is my ballpark estimate of the stars we can see with a naked eye. That filter cut the billions of entries down to a convenient ~6,000.

PROJECT MODIFICATIONS
Between my original design and my implementation, I added RenderableStar, a new class designed to draw a clean distinction between a type used for general calculations and one used for rendering. Star uses doubles to maintain high accuracy when computing, then RenderableStar converts those to floats for efficient rendering. At the scale of rendering a few thousand stars with GL_Points, this is admittedly unlikely to make much of a difference, but it is my understanding that separating render types and using lower precision floating point representations when possible are both good practices for GPU programming, so I implemented them.
I also added some additional methods to InputHelper for handling location, and a dedicated Location struct. 
I decided to implement Camera with Euler angles instead of quaternions, mainly for simplicity and the fact that there isn't a huge benefit to quaternions because I don't let the camera go past 90º vertical or -90º when looking down (which would be very disorienting). I still rely heavily on the glm headers to manage the projection and view matrix calculation math for me, though.
Finally, much of the state that was originally in Renderer is now no longer in Renderer. I chose to keep this state out of Renderer in line with the single responsibility principle of SOLID. I realized it does not need to keep track of latitude or longitude or many of the other members I initially had in my class diagram, it just needs to receive what it needs to draw one frame, which is why it accepts a RenderableStar vector and camera as const references in the draw method.

REFLECTIONS
Night Sky was a great opportunity to integrate the concepts discussed throughout CSCI 200 and explore a personal interest. I expected this to be much more difficult than it actually was, which surprised me. I thought I was going to have to spend weeks understanding the and modeling the Earth's orbit around the sun, so you can imagine my shock and relief when I found the approximation equations from the U.S. Naval Observatory. Working with SDL3 was great as well, as it strongly resembles SFML. OpenGL was more tricky, but after completing a few of the relevant tutorials in the Getting Started section on https://learnopengl.com/ I was prepared to implement this (basic) rendering system on my own, having a background in Metal also helped. I have a much better grasp of those libraries, and got great practice in building a rendering pipeline and thinking critically aboout how to effectively share work between the CPU and GPU.
