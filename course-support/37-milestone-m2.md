> **Section:** NEW | **Page 37/43:** Milestone m2: a new request | **URL:** https://learn.glassworks.tech/raytracer/milestone-m2/

# Milestone m2: a new request

> **TL;DR**
> The client wants two things: **a triangle**, and **a JPEG file**. Start from your `m1`, and tag the result `m2` by **Sunday 6 December at 23:59**. We compare m1 and m2: the less of your existing code you had to change, the better your design held.

## The request

> Our partner studios build their sets out of triangles: every object is a mesh of them. Soon, we'll send you some. Before that, your ray tracer must render a triangle: three corners and a material, like any other shape.
> 
> 
> And the screening room's preview tool only opens JPEG files. Save the image as a JPEG.

`make run` should write a JPEG file of your scene, with a triangle in it.

## The rules

- **Start from `m1`.** Don't move the m1 tag: its commit was recorded at the deadline.
- **Change only what you must.** We compare m1 and m2, file by file. A new shape and a new format should each be new code, with as few changes as possible to the code that already worked. Every existing file you change is a place where your design didn't hold.
- **Test first**, as all week, with values you work out by hand.
- **A new tool needs an ADR**, as `AGENTS.md` says. Compare the options for writing JPEG files, choose one, and record why.
- **Commit in small steps**, with messages that say why.

## Where to look

- **The maths of a triangle.** A triangle lies in a plane, so you already know half of it. Scratchapixel explains two ways to test the other half: [the geometric solution](https://www.scratchapixel.com/lessons/3d-basic-rendering/ray-tracing-rendering-a-triangle/ray-triangle-intersection-geometric-solution.html), and [the Möller-Trumbore algorithm](https://www.scratchapixel.com/lessons/3d-basic-rendering/ray-tracing-rendering-a-triangle/moller-trumbore-ray-triangle-intersection.html), from a 1997 paper by Tomas Möller and Ben Trumbore. Both need one vector operation you may not have yet.
- **A library for JPEG.** Your PNG comparison is a good start: one of the libraries you looked at writes JPEG too.
- **Your own review.** The last review asked which existing files a new shape would change. Your answer is your plan.

## What you hand in

|  |  |
| --- | --- |
| **Due** | Sunday 6 December at 23:59 |
| **Tag** | `m2` |
| **Evaluated** | The changes from `m1` to `m2`, and your project at `m2` |

```bash
git tag m2
git push origin m2
```

## How you are evaluated

1. **It works.** At `m2`, the project builds in the dev container, `make test` passes, and `make run` writes a JPEG that shows a triangle. Without this, there is nothing to evaluate.
2. **It's tested.** The triangle: a hit, with its t, point and normal, a ray that misses it, and a triangle behind the ray. The JPEG saver: the file it writes can be read back.
3. **It's decided.** An ADR for the JPEG library.
4. **Your design held.** We list every file that existed at m1 and changed by m2. New files are fine. Lists of files, `main`, and a new operation in Vector are expected. Everything else needs a good reason.
5. **Your history is clear.** Small commits that say why.
