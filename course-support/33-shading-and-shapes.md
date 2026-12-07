> **Section:** NEW | **Page 33/43:** Light, shade and a second shape | **URL:** https://learn.glassworks.tech/raytracer/shading-and-shapes/

# Light, shade and a second shape

> **TL;DR**
> In this session, we turned [the flat red disc](/raytracer/from-pixel-to-image/) into a ball lit by the sun, standing on a floor. Lambert's law went into a Material, and the sphere got one: a sphere *has* a material, it isn't a kind of one. Then a second shape, a plane, joined the sphere behind one interface, Shape, and a Scene finds the nearest hit among any shapes. [The SOLID table of the Vector class](/raytracer/the-vector-class/step-by-step#step-16-review-it-yourself-then-ask) said that O, L, I and D would come with the second shape, so a tech lead's review checked exactly that. At the end, you [tag your project `m1`](/raytracer/shading-and-shapes/milestone-m1). Redo it in your own project with [the step by step](/raytracer/shading-and-shapes/step-by-step).

## Where we are

After [the last session](/raytracer/from-pixel-to-image/), the camera sends a ray through every pixel, and a PNG file holds the picture: a red disc on black. It's a sphere, but it looks flat, because every pixel that hits it gets the same red.

The client [explained how we see](/raytracer/understanding-the-domain/#how-we-see):

> Light leaves a source, such as the sun or a lamp, and travels in straight lines in every direction. When it hits a surface, some colours are absorbed and the rest bounce off.

We have the things. This session adds the light, and then a second thing in the world: a floor for the ball to stand on.

## Two ideas, one for each half

| Idea | In one sentence | Here |
| --- | --- | --- |
| **Composition** | An object is built from other objects, and hands them part of its job | A sphere *has a* material, and the material knows how a surface takes the light. Shapes **+** materials, rather than a subclass for every shape **×** material |
| **Polymorphism** | One call, and the object decides which code runs | `shape->hit(ray)` runs the sphere's maths or the plane's. The code that draws the picture only knows "a shape" |

The second idea is what the open/closed principle asks for: **a new shape should be a new class, and nothing else.** At the end of the session, the review checks it by asking which existing files a new shape would change.

## What you'll learn

- How Lambert's law works, and why the brightness of a surface is max(0, N·L)
- How to find the normal of a sphere and of a plane
- Why a sphere has a material rather than being a kind of sphere, and what delegation is
- What `std::optional`, a `struct`, `std::unique_ptr` and `std::move` are for
- How one interface lets the rest of the code ignore which shape it's talking to
- Which parts of SOLID apply with two shapes
- Why a test that runs and fails is different from a link error, and why the order of shapes in a test matters

## Next

- [Step by step](/raytracer/shading-and-shapes/step-by-step): redo the session in your own project.
- [Reference files](/raytracer/shading-and-shapes/reference-files): the files at the end of the session, to compare with yours.
- [Milestone m1](/raytracer/shading-and-shapes/milestone-m1): how to hand in your project at the end of the week.
