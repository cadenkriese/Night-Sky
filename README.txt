Night Sky
Caden Kriese, CSCI 200, Section A, Fall 2026

PROBLEM DESCRIPTION
Night Sky takes a latitude, longitude, date, and time as input and renders the stars in the night sky as seen at that location and time. It reads star positions from a data file that I exported from the GAIA satellite Data Release 3 (DR3).

PROGRAM DOCUMENTATION
To run Night Sky, simply run make and run the resulting executable. The dependencies for Windows are bundled in the dependencies folder. glm and stb_image are header only dependencies, whereas SDL3 has DLLs. For Mac and Linux, it is assumed that SDL3 has been installed with Homebrew (https://brew.sh).

When executing the program, you will be prompted to enter a location and a date and time. The location should be a latitude followed by a letter for the cardinal direction, then a longitude followed by a letter for the cardinal direction. For example, "39.74974N 105.22252W" without quotations.
For the date and time, it should be specified in year-month-day hour:second with a 24 hour format for the time. For example, 2026-12-24 22:00 or 2027-1-1 00:00.

For extension, I would recommend adding UI controls using ImGui, some features this would enable include:
    - The time could be changed with sliders or text input. This would require recomputing the RenderableStar vector which may cause a noticeable hitch.
    - Animation could be added with pause play rewind and fastforward buttons to see how the stars move throughout the night. This would require recomputing the RenderableStar vector on every frame, which may make the framerate very poor. I would consider shifting the calculation in star.cpp to be in star.vert. There is nothing inherently stopping this as each calculation is unique to the star so it may be run in parralel on the GPU to reach an interactive framerate with animation.
    - The location could be changed without rebooting the program by entering it in a text box. This would also require recomputing the RenderableStar vector, which may cause a noticeable hitch.

Between my original design and my implementation, I added RenderableStar, a new class designed to draw a clean distinction between a type used for general calculations and one used for rendering. Star uses doubles to maintain high accuracy when computing, then RenderableStar converts those to floats for efficient rendering. At the scale of rendering a few thousand stars with GL_Points, this is admittedly unlikely to make much of a difference, but it is my understanding that separating render types and using lower precision floating point representations when possible are both good practices for GPU programming, so I implemented them.
I also added some additional methods to InputHelper for handling location, and a dedicated Location class. 
I decided to implement Camera with Euler angles instead of quaternions, mainly for simplicity and the fact that there isn't a huge benefit to quaternions because I don't let the camera go past 90º vertical or -90º when looking down (which would be very disorienting). I still rely heavily on the glm headers to manage the projection and view matrix calculation math for me, though.
Finally, much of the state that was originally in Renderer is now no longer in Renderer. I chose to keep this state out of Renderer in line with the single responsibility principle of SOLID. I realized it does not need to keep track of latitude or longitude or many of the other members I initially had in my class diagram, it just needs to receive what it needs to draw one frame, which is why it accepts a RenderableStar vector and camera as const references in the draw method.

CLASS DESCRIPTION 

CLASS DESCRIPTION: What was your custom class you created? What data and functionality was encapsulated? How did creating the class help the struture of your program?

LIST DATA STRUCTURE
I used a vector to hold Stars. An array would give minimal benefit and is a poor fit because the number of stars in the csv file is not known ahead of time, which is why a vector is a better fit.
I used the Star vector to iterate through the Stars, calculate their RenderableStar version, filter those RenderableStars based on which ones are above the horizon (altitude > 0º), and finally feed to OpenGL as a vertex buffer which then gets rendered through my vertex and fragment shaders.
For the handoff to OpenGL, a vector is very helpful because OpenGL expects a contiguous block of memory. If this were a linked list, for example, I would have to iterate through the entire list and copy each item into the buffer. Whereas with the contiguous storage of a vector, I can simply update the buffer with the vector's .data() function.

FILE I/O
The star positions are read from gaiadr3.csv, which I exported from the Flatiron Institute's mirror of the Gaia satellite's Data Release 3* (https://flathub.flatironinstitute.org/v2beta/?init_catalog=gaiadr3). I included the position which are the right ascension (ra) and declination (angles), brightness (phot_g_mean_mag) and color (bp_rp).

* Gaia is a satellite launched by the European space agency, it was active from 2014 - 2025. It traveled to the L2 lagrange point (one of five points where the gravity from earth and the sun cancel out) and spun in circles with specific precession to continiously catalogue the sky. It collected so much data that it is still being processed and will continue to be processed into at least 2030. Its database has billions of stars, but I filtered for ones with a magnitude <6 (lower is brighter) which is my ballpark estimate of the stars we can see with a naked eye. That filter drops the billions of entries down to a convenient ~6,000.

FILE I/O: Where was File I/O incorporated? Why was it necessary to the context of your program?

PROJECT MODIFICATIONS: Include at least a one-paragraph description of what changes were made in the final implementation that differed from the initial description. Why were these changes necessary?

REFLECTIONS

Include at least a one-paragraph description of what you learned from this project. It might help to think about what problems you encountered, and what you would do differently if you had to do another project.