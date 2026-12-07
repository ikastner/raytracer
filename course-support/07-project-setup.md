> **Section:** MILESTONE 1 | **Page 7/22:** Project setup | **URL:** https://learn.glassworks.tech/raytracer/project-setup/

# Project setup

> **[TIP: TL;DR]**
> Before you write a ray tracer, make sure your project builds, runs and tests the same way on any machine. This chapter explains why that matters, then walks you through [the setup from the live session](https://learn.glassworks.tech/raytracer/project-setup/step-by-step). If you missed the session or a step of it, you can redo everything from these pages. There is no deadline, but you need this setup to continue the project.

## Why this comes first

Every developer has heard "but it works on my machine". Behind that sentence is a project where each person installed their own tools, in their own versions, on their own operating system.

The cost shows up quickly:

- **Joining takes too long.** A new contributor spends days installing tools before they can change a single line.
- **Bugs depend on who runs the code.** A test passes for you and fails for a colleague, because you use different compilers. You lose hours before you even start on the real problem.
- **Nobody trusts the tests.** Once failures may come from the environment, people start ignoring them.
- **Knowledge stays in one head.** If only one person knows how to build the project, the project depends on that person.

Your client wants a ray tracer it can maintain for years, with contributions from its partner studios. Those studios will not all use the same machines. In this room alone, there are probably Macs, Windows PCs and Linux laptops, with different processors. A setup that only works on yours is not good enough.

## A tech lead's job

One of a tech lead's main responsibilities is to make sure the whole team works in a stable, consistent way. Nobody asks for this work, and everybody pays when it is missing. A good tech lead solves a problem once, for everyone, and writes the solution down in the repository.

This week you work alone, but act as the tech lead of your own project. In week 2, [you will contribute to each other's projects](https://learn.glassworks.tech/raytracer/#week-2-group). Your setup is what your classmates will have to use.

## What we set up

| What the team needs | What we use |
| --- | --- |
| The same tools on every machine | A **dev container** |
| One description of how to build, for every platform | **CMake** and its presets |
| Proof that the setup works | A **Hello World** program |
| Tests that are easy to write and run, for TDD | **Catch2** and **CTest** |
| Commands that are easy to remember | A **Makefile** |
| A record of why we chose all this | **Architecture decision records** |
| AI assistants that respect these decisions | **`AGENTS.md`** and **`CLAUDE.md`** |
| Everything an outside contributor needs | A licence, contribution guide, templates and CI |

> **[NOTE: What a dev container does not solve]**
> A dev container gives everyone the same Linux, compiler and tools, but your processor stays your own: a recent Mac runs the ARM version of the image, and most PCs run the x86-64 version. The container also runs Linux, so working in it does not test a native macOS or Windows build. Keep this in mind when you compare render times, or compare images pixel by pixel, between machines.

## How we use AI here

You don't know C++ yet, and you may never have set up a C++ project. AI can help you get started, but two risks come with it:

- If you ask for the whole project, you drown in code you can't read or check.
- If you accept everything it suggests, the AI has made your design decisions for you.

So we use it to **bootstrap the start of the project, not the whole project**, and we keep the decisions for ourselves. We ask for a little, ask it to explain its choices, and write down the decisions we keep. It's the same rule as in the discovery phase: an AI's answers are leads, and you check them.

## Next

- [Step by step](https://learn.glassworks.tech/raytracer/project-setup/step-by-step): redo the live session in your own project.
- [Reference files](https://learn.glassworks.tech/raytracer/project-setup/reference-files): a complete working setup to compare with yours.
