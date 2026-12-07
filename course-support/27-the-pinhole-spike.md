> **Section:** NEW | **Page 27/43:** The pinhole spike | **URL:** https://learn.glassworks.tech/raytracer/the-pinhole-spike/

# The pinhole spike

> **TL;DR**
> In this session, we connected the classes of [the domain model](/raytracer/understanding-the-domain/#from-the-explanation-to-a-domain-model) for the first time, to compute the colour of a single pixel. Nobody knew yet what those classes should look like, so we ran a **spike**: a short experiment, without tests, that answers one question. It answered yes, and it showed us a bug that we would not have thought to test for. Then we kept the code and stabilised it: folders, tests with numbers from the maths, the colour decision moved out of `main`, a review and a merge. Redo it in your own project with [the step by step](/raytracer/the-pinhole-spike/step-by-step). The next sessions build on it.

## Where we are

The [domain model](/raytracer/understanding-the-domain/#from-the-explanation-to-a-domain-model) has five boxes, and the first one, [Vector](/raytracer/the-vector-class/), is done. The others form a chain, in the client's words: the camera sends a ray, we ask the sphere whether the ray hits it, and the pixel takes the colour of the sphere.

None of them shows anything on its own. We only find out whether the model works once they are all connected.

## Not sure where to go? Find out first

With Vector, we wrote every test first, because the maths gave every answer. This time, we didn't know the shape of the classes. What does `isHitBy` take, and what does it return? Does the camera give a ray, or a direction? Who colours the pixel? Writing the first test would have meant guessing.

**Test-driven development needs to know what you want. When you don't, find out first.** That's a **spike**, a word you met in [the research session](/raytracer/veille-perspective/how-to-research#keep-your-research-under-control): a short experiment, with a time limit, that answers one question. Ours was:

> Do the classes of our domain model fit together, to give the colour of one pixel?

The smallest scene that answers it is one ray, one sphere and one pixel. The ray comes from a **pinhole camera**: every ray leaves from a single point, the eye, like light through a pinhole.

A spike has rules:

| Rule | Why |
| --- | --- |
| One question, and a time limit | So that it ends |
| No tests yet | We don't know yet what to test |
| Everything wired together in `main` | The simplest place, for now |
| One class per entity, with a header and a cpp file | It's the domain model we're testing, so it has to be in the code |
| On a branch | If the answer is no, we delete it |

It ends in one of two ways:

- **Throw it away**, and write the code again test-first. That's what Extreme Programming recommends.
- **Spike and stabilise**, as Dan North calls it: keep the code, then add the tests and tidy it up.

We stabilised ours. That's the harder of the two, because tests written after the code tend to agree with the code, bugs included.

## What you'll learn

- How to turn a domain model into classes, and leave out what isn't needed yet
- What a spike is for, its rules, and the two ways to end one
- The ray-sphere equation with vectors, in 3D, and how to work it out for a given sphere
- How to build a class out of other objects
- Why tests written after the code need numbers from the maths, and need to be seen failing
- Why the arrows between folders must go one way
- Why a test that compares the code with itself proves nothing

## Next

- [Step by step](/raytracer/the-pinhole-spike/step-by-step): redo the session in your own project.
- [Reference files](/raytracer/the-pinhole-spike/reference-files): the files at the end of the session, to compare with yours.
