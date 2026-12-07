> **Section:** REFERENCE | **Page 18/22:** Tools and workflow | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/tools-and-workflow

# Tools and workflow

The tools change from one language to the next, and the problems they solve don't. Each entry gives the course's tool, then its usual equivalents.

## Dev container

The project's tools, described in the repository, in a container that every developer, and the CI, runs. Everyone gets the same compiler, libraries and versions, whatever their laptop.

- **In this course:** [the project setup](https://learn.glassworks.tech/raytracer/project-setup/#why-this-comes-first), against "but it works on my machine". And [what it doesn't solve](https://learn.glassworks.tech/raytracer/project-setup/#what-we-set-up): your processor stays your own.
- **In industry:** Docker Compose files that start a web app's database and back end with one command, GitHub Codespaces, and the goal of many companies for a new hire: a first pull request on the first day.

## Build system

One description of how to build the project, which generates the build for each platform.

- **In this course:** [CMake and its presets](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-3-ask-about-the-choices), with the code in one library that the tests and the program share.
- **In industry:** Vite or webpack for a web app, Gradle for Android, Xcode projects or Swift Package Manager for iOS.

## Task runner

Short, memorable commands for what you do all day: build, run, test, clean.

- **In this course:** [`make build`, `make run`, `make test`, `make clean`](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-6-make-the-commands-easy-to-remember), asked for by analogy with npm scripts.
- **In industry:** npm scripts, such as `npm run dev` and `npm test`, which the course started from. Some teams use Make, just or Taskfile, even for JavaScript projects.

## Test framework and test runner

The framework is the library you write tests with. The runner finds the tests, runs them and reports pass or fail.

- **In this course:** [Catch2, run by CTest](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-3-ask-about-the-choices), and [an ADR that says why](https://learn.glassworks.tech/raytracer/project-setup/reference-files#an-example-adr).
- **In industry:** Jest or Vitest for JavaScript, where one tool does both jobs, pytest for Python, JUnit for Java and Kotlin, XCTest for iOS.

## Pinned dependencies

Every dependency at an exact version, written in the repository, so that everyone builds the same code. Upgrading is a change you make on purpose.

- **In this course:** Catch2 [pinned to a tag](https://learn.glassworks.tech/raytracer/project-setup/reference-files#an-example-adr), and LodePNG, which has no releases, pinned to a commit, both downloaded by CMake.
- **In industry:** `package-lock.json` pins every version of a JavaScript project, and tools such as Dependabot or Renovate open pull requests to upgrade them, one at a time, with the tests run on each.

## Small commits that say why

One step per commit, with a message that says why, not just what. Commit only on green: your last commit is always a safe place to come back to.

- **In this course:** commit only on green, after every step, and "small commits that say why" in m2's rules and on every week 2 project.
- **In industry:** teams that review every pull request ask for it, and `git bisect` relies on it: it finds the commit that broke something, and a small one shows why. Many teams follow a convention for messages, such as Conventional Commits: `fix: refuse expired coupons`.

## Branches

A line of work kept apart from `main` until you decide to merge it, or to delete it.

- **In this course:** the spike, on a branch, so that throwing it away was one command, and `main` only held code you'd decided to keep.
- **In industry:** feature branches and pull requests are how almost every team works. An experiment on a branch is a proof of concept that costs nothing to drop.

## Tags

A name attached to one commit, which doesn't move when you add commits.

- **In this course:** every milestone, from [`m0`](https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation#git-tags-a-reference) on. What's evaluated is the commit the tag points to.
- **In industry:** release tags, such as `v2.3.0`, often start the CI job that publishes a package to npm or an app to the stores. Semantic versioning gives the numbers a meaning: see [versions](https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications#versions-errata-and-freezes).

## What stays out of the repository

Build folders, downloads and outputs are not source code. `.gitignore` keeps them out.

- **In this course:** `build/` from the first day, and `image.png`, "an output, not source code".
- **In industry:** `node_modules/`, `dist/` and `.env` in a web project: dependencies, build outputs, and secrets that must never reach the repository.

## Continuous integration

A server that builds the project and runs the tests on every pull request, on a clean machine, before anyone can merge.

- **In this course:** [CI for the project](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-7-prepare-for-open-source), in the same dev container, with its own ADR.
- **In industry:** GitHub Actions or GitLab CI on every pull request, often with a rule that blocks the merge until it's green. Running it in the developers' own container removes "it passes on my machine".
