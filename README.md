Hi!

This is a modified version of my ball-bounce project which uses the same collision logic to create a speed game where you control a ball.

---

Project structure:

Starts in main.cpp, where raylib is set up and the window loop begins.

mathlib.cpp and mathlib.h contain maths stuff like edges and vectors and functions that come with them

ball has the ball that bounces along with calculating collisions between objects etc

---

Compiling guide:

g++ main.cpp mathlib.cpp objectlib.cpp windowlib.cpp ball.cpp object.cpp -o app -lraylib -lopengl32 -lgdi32 -lwinmm

aka, all the .cpp files after g++, in the raylib w64devkit

---

Formatting:

I will try to use this throughout but I won't promise anything!

Apart from variables which I will use CamelCase.

https://lefticus.gitbooks.io/cpp-best-practices/content/03-Style.html

---

Credit:

- Raylib used for basic stuff. (Window, sound, etc.)
