# Ray Generation
a ray is an line in 3D space
to calculate that ray per pixel we follow below steps
calculate:
1. the camera basis vectors(to fix the camera position in world)
2. each pixel coordinates in world space
	- a complex part in ray generation step
	- which involves calculation of
		+ aspect ratio
		+ view_port width & height
		+ view_port center
	- once above params are determined, with help of these a pixel in world will be calculated
3. ray direction vector is determined using camera position as ray origin and pixel coordinates
4. finally, construct ray using line equation

# Ray Casting
- once a single pixel calculation is done and tested
- we can loop through all pixels in the given image and define the ray per pixel
- fill with any static color

# Object Construction

# Object Intersection

# Lighting & Coloring

# Shadowing
