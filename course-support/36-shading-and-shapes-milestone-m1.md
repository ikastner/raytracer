> **Section:** NEW | **Page 36/43:** Milestone m1 | **URL:** https://learn.glassworks.tech/raytracer/shading-and-shapes/milestone-m1

# Milestone m1

> **TL;DR**
> By **Sunday 22 November at 23:59**, your project is tagged `m1` on GitHub: the ray tracer at the end of week 1, with its tests green.

## What you hand in

|  |  |
| --- | --- |
| **Due** | Sunday 22 November at 23:59 |
| **Tag** | `m1` |
| **Evaluated** | Your whole project, as it stands at the tag |

Anything you commit after the tag is not part of this milestone, even if it is on your main branch. Your project must still be shared with `glassworks`, as for [m0](/raytracer/veille-perspective/livrable-et-evaluation).

## What m1 contains

m1 is your ray tracer at the end of the week, after [the step by step](/raytracer/shading-and-shapes/step-by-step) of this session:

- **The code**: Material, Hit, Shape, Sphere, Plane and Scene, with `trace` and `render` working on a Scene, and `main` rendering the ball on its floor to `image.png`.
- **The tests**: `make test` passes in the dev container.
- **The documents**: your ADRs from the week, including the PNG library and "a shape has a material", and your domain model, up to date.

Your code doesn't have to match ours line for line. It has to work, be tested, and be yours to explain.

## Before the deadline

1. Run `make test` and `make run` in the dev container, one last time.
2. Commit and push everything.
3. Create the tag, and push it:

```bash
git tag m1
git push origin m1
```

1. Check that the tag is on GitHub:

```bash
git ls-remote --tags origin
```

To move a tag before the deadline, see [the m0 page](/raytracer/veille-perspective/livrable-et-evaluation#move-a-tag).

## How you are evaluated

m1 is evaluated together with the next milestone, **m2**, which will be announced at the m1 deadline. m1 is its starting point.
