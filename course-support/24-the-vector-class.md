> **Section:** NEW | **Page 24/43:** The Vector class | **URL:** https://learn.glassworks.tech/raytracer/the-vector-class/

# The Vector class

> **TL;DR**
> In this session, we wrote the first class of the ray tracer, `Vector`, live, with an AI assistant doing the typing. We wrote every test before its code and watched it fail before making it pass. Then we reviewed the result as a tech lead would, against SOLID, DRY and Clean Code, and gave the project a structure that can grow. Redo it in your own project with [the step by step](/raytracer/the-vector-class/step-by-step). There is no deadline, but every class from now on is built on `Vector`.

## Why Vector comes first

In the [domain model](/raytracer/understanding-the-domain/#from-the-explanation-to-a-domain-model), Ray, Sphere and Camera are all made of vectors. A ray is an origin and a direction, a sphere has a centre, and a camera has an eye. All of them need the operations from the client's talk: add, subtract, scale, dot, length and normalise. Nothing else can be written until those work.

## AI types, we decide, and the tests check

You don't know C++ yet, so an AI assistant writes most of the code. That raises a question: how do you know the code is right?

The answer is **test-driven development** (TDD), in three moves:

| Move | What you do |
| --- | --- |
| **Red** | Write a test that fails. It says what you want |
| **Green** | Write the least code that makes it pass |
| **Refactor** | Clean up, while the tests stay green |

With an AI, writing the test first matters even more. If the AI writes the code and then its tests, the tests agree with the code, right or wrong. So **the expected values come from the maths, never from running the code**. Here, they're the numbers you worked out by hand in [the client's talk](/raytracer/understanding-the-domain/#operations).

You keep three decisions for yourself: **the numbers, the names and the next step**. The AI does the typing, one small step at a time, and you read everything it writes.

## What you'll learn

- Red, Green, Refactor, and why a green test only proves what it checks
- Three kinds of red: the compiler, the linker and a failing test
- Why C++ splits a class into a header and a cpp file
- What `&` and `const` mean in `const Vector& other`, and how C++ makes a Vector immutable
- How `a + b` can call your own code, and why `2.0 * d` can't be a method
- Why you never compare doubles with `==`
- How to review code as a tech lead, including which principles don't apply yet
- How to organise a project so that it can grow

## Next

- [Step by step](/raytracer/the-vector-class/step-by-step): redo the session in your own project.
- [Reference files](/raytracer/the-vector-class/reference-files): the files at the end of the session, to compare with yours.
