> **Section:** NEW | **Page 30/43:** From one pixel to an image | **URL:** https://learn.glassworks.tech/raytracer/from-pixel-to-image/

# From one pixel to an image

> **TL;DR**
> In this session, we went from [the spike's single pixel](/raytracer/the-pinhole-spike/) to a whole image, saved as a PNG file you can open. The camera now gives a ray for every pixel, an `Image` holds the colours, and a library writes the file. We compared four libraries, chose LodePNG, and recorded why in an ADR. Then we hid LodePNG behind an interface of our own, so that changing library or format later means writing one new class. That interface brought four letters of SOLID into play for the first time, so we ended with a tech lead's review. Redo it in your own project with [the step by step](/raytracer/from-pixel-to-image/step-by-step).

## Where we are

After [the pinhole spike](/raytracer/the-pinhole-spike/), Camera, Ray, Sphere and Colour fit together, and every class has its tests. `make run` prints the colour of one pixel: `(1, 0, 0)`.

The client's words end like this:

> For each pixel, the camera sends a ray from the eye through the centre of the pixel. […] When every pixel has a colour, we have an image, and we save it to a file.

Three things are missing: **which ray goes through which pixel**, **an image to hold the colours**, and **a file**. This time we know what we want, and the maths gives every number, so we're back to test-driven development from the first step.

## A library, behind an interface of ours

A PNG file is compressed, and has a checksum on every block. Writing that ourselves would take days, so we use a library. Choosing one is a decision like any other: we compare the options against what the project needs, and write the choice down in an ADR.

Then a question a tech lead asks about any library: **what if we change our minds?** Another library may be faster, and a film studio will one day want another format. If the library's functions are called from everywhere, changing it means changing everything. So we put it behind two things of our own:

| What | Its job | Its name |
| --- | --- | --- |
| **One class that wraps the library** | Outside, it speaks our language: an image, a file name, an error when it fails. Inside, it speaks the library's | The **Adapter** pattern |
| **One interface that every saver shares** | Code that saves needs "a saver", not which one. A new format is a new class, and nothing else changes | The **Strategy** pattern |

An interface is worth its cost when you can name the second implementation. Here we can: film studios use a format called EXR. With Vector, we couldn't, so Vector has none.

## What you'll learn

- How to turn a pixel's column and row into a point on the screen, and why it takes a 0.5, a turn of the y axis and a pixel size
- How to write a loop inside a loop over an image, and in which order it visits the pixels
- Why an odd, non-square test image and an off-centre pixel catch mistakes that a symmetric picture hides
- Why `5 / 2` is 2 in C++
- How to compare libraries, choose one, and record the choice in an ADR
- What `virtual`, `= 0` and `override` mean, and how they make an interface in C++
- Which parts of SOLID apply once there is an interface

## Next

- [Step by step](/raytracer/from-pixel-to-image/step-by-step): redo the session in your own project.
- [Reference files](/raytracer/from-pixel-to-image/reference-files): the files at the end of the session, to compare with yours.
