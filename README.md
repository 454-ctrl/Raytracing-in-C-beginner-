Ray Tracer in C

A simple ray tracer written from scratch in C, no libraries. It renders a 256×256 scene and writes it out as a PPM image.

What it does:

Shoots a ray through every pixel from a camera
Draws a sky gradient from the ray's direction (blue fading to white at the horizon)
Intersects rays with spheres using the quadratic formula, including a large sphere as the ground
Keeps the nearest hit so objects occlude each other correctly
Applies diffuse lighting (surface normal · light direction) to shade the red sphere
Casts shadow rays toward the light to get the shadow on the ground
