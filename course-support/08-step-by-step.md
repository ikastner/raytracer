> **Section:** MILESTONE 1 | **Page 8/22:** Step by step | **URL:** https://learn.glassworks.tech/raytracer/project-setup/step-by-step

# Step by step

> **[TIP: TL;DR]**
> Eight steps take your project from a repository holding only your report to one that builds, runs and tests with `make`, records its decisions, and is ready for contributors. Commit after each step. There is no deadline, but you need this setup to continue the project.

An AI's answer changes from one run to the next, so your files will not match ours exactly. That's fine. Each step tells you what to check. If your result goes wrong and you can't fix it, compare with the [reference files](https://learn.glassworks.tech/raytracer/project-setup/reference-files) or copy them.

## Before you start

You need:

- **Your GitHub project** from the [discovery report](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#set-up-your-project), cloned on your machine. Commit and push your report before you start.
- **[Docker Desktop](https://www.docker.com/products/docker-desktop/)**, or Docker Engine on Linux. It must be running.
- **An editor that supports dev containers:** [VS Code](https://code.visualstudio.com/) with the *Dev Containers* extension, or [Zed](https://zed.dev/).
- **An AI assistant that can edit the files in your project.** We used Claude, with the Sonnet model at Medium effort. Run it on your own machine, from the project folder. The container sees the same files.

> **[WARNING: On Windows]**
> Clone your project inside WSL, not in a Windows folder, and open it from there. Otherwise Git may convert the line endings of files like the `Makefile`, and they will no longer work in the Linux container.

## Step 1: Decide what you need

Before asking for anything, write down what you want. Ask for too much and you will not be able to check what comes back.

We asked ourselves these questions:

| Question | Objective |
| --- | --- |
| We all have different laptops. How does everyone compile the same code? | Compile on every platform |
| What have we used for this in the past? Could it work again? | Dev containers? |
| How do we know the setup works? | Hello World, with instructions to compile and run it |
| The client wants tested code. How do we test from day one? | A testing framework, for TDD |

Notice what is not on the list:

- **Ray tracing.** Rays, scenes and images can wait.
- **Tool names.** The objectives say what we need. We don't know C++ tools yet, so we let the AI suggest some, and we question its suggestions in step 3.

## Step 2: Send your first request

A good request has three parts:

- **Context:** what this repository is.
- **Limit:** only the bootstrap, not the ray tracer.
- **Needs:** your objectives, nothing more.

Here is the one we used:

```text
This repository is to be a student project for the implementation of a raytracer, using C++.
For the moment, all I am interested in is bootstrapping a C++ project, so forget about the exact details of raytracing for now.
What I need is:
- a cross platform strategy for compiling (I've used dev-containers in the past with VSCode or Zed)
- a sample Hello World demo, with clear instructions on how to compile and run it
- a testing framework that will allow us to perform TDD (documented in the readme)
```

Now open the project in its dev container:

- **VS Code:** run *Dev Containers: Reopen in Container* from the command palette.
- **Zed:** accept the "Open in Dev Container" prompt, or run `projects: open dev container`.

The first start can take several minutes, because Docker builds the image and CMake downloads the test framework. From now on, **run the project's commands in your editor's terminal, inside the container.**

Follow the instructions in your new README. With our setup, they were:

```bash
cmake --preset unix-debug            # configure (first time only)
cmake --build --preset unix-debug    # compile
./build/unix-debug/raytracer         # run
ctest --preset unix-debug            # test
```

**Check:**

- The program prints `Hello, World!`.
- The tests pass:
  ```text
100% tests passed, 0 tests failed out of 2
```
- The README explains how to compile, run and test.
- `git status` shows nothing unexpected, and your discovery report has not changed.

Then commit:

```bash
git add .
git commit -m "Bootstrap the C++ project"
```

## Step 3: Ask about the choices

You asked for no tools by name, so the AI picked some. Ours chose CMake, CTest and Catch2. If yours chose others, use their names in the prompts below.

You can't keep what you can't explain, so ask, without changing any code:

```text
You set up this project with CMake, CTest and Catch2. I am new to C++ and have never used them.
What is each one, what problem does it solve, and how do they work together when I build and run the tests?
Keep it to a few sentences each, and don't change any code.
```

Check the answer against this summary:

| Tool | Its job |
| --- | --- |
| **CMake** | Describes the build. Generates the build files for each platform. |
| **CTest** | Comes with CMake. Runs the test programs and reports pass or fail. |
| **Catch2** | A C++ library. You write your tests with it. |

Then ask the question that matters:

```text
What are the main alternatives to each of these, and what would make each choice wrong for this project?
```

Treat the answers as leads, and check them in the official documentation: [CMake](https://cmake.org/cmake/help/latest/), [CTest](https://cmake.org/cmake/help/latest/manual/ctest.1.html), [Catch2](https://github.com/catchorg/Catch2) and [dev containers](https://containers.dev/).

## Step 4: Write your decisions down

Six months from now, someone will ask why the project uses CMake. By then, nobody will remember.

An **architecture decision record** (ADR) answers that question. It is a short, numbered document, kept in the repository. [Michael Nygard's format](https://cognitect.com/blog/2011/11/15/documenting-architecture-decisions) has five parts:

| Part | What it says |
| --- | --- |
| **Title** | The decision, in a few words |
| **Context** | The problem, the needs and the alternatives |
| **Decision** | What we will do |
| **Status** | Proposed, Accepted, Deprecated or Superseded |
| **Consequences** | What follows from the decision, including the bad parts |

If you change your mind later, keep the old ADR and mark it as superseded by a new one. The history is part of the value.

First, write down **your own reason** for each choice. "The AI picked it" is not a reason. If you are stuck, ask yourself what the client needs, or start from our reasons below and make them your own.

| Decision | A reason | A cost |
| --- | --- | --- |
| Dev container | Same tools on every laptop and for every contributor | Everyone needs Docker |
| CMake | Common in C++ projects, works across platforms | One more language to learn |
| Catch2 | Tests are short and easy to read | Adds to the build time |

Then let the AI do the typing, and replace the three placeholders with your reasons:

```text
Write one architecture decision record for each choice already made in this project, in docs/adr/:
- 0001-dev-container.md
- 0002-cmake.md (including CTest)
- 0003-catch2.md

Use Michael Nygard's format: Title, Context, Decision, Status, Consequences. Keep each one short. Mention the alternatives in Context, and include the downsides in Consequences.
Set every Status to Proposed. We will accept them ourselves after reading them.

Our reasons:
- Dev container: <your reason>
- CMake: <your reason>
- Catch2: <your reason>

Use only these reasons and what is in this repository. If something is missing, ask me instead of inventing it.
```

The AI writes **Proposed**. Only you can write **Accepted**. Read each ADR and ask yourself whether you could defend every sentence. Correct what you can't defend, then change its status to `Accepted` by hand. There is [an example in the reference files](https://learn.glassworks.tech/raytracer/project-setup/reference-files#an-example-adr).

**Check:** your project has three ADRs in `docs/adr/`, each with status `Accepted` and at least one downside.

```bash
git add docs/adr
git commit -m "Record the first architecture decisions"
```

## Step 5: Make future sessions read them

A new AI session has no memory of this one. It could undo your decisions without knowing they exist, so tell it where to look:

- **`AGENTS.md`** holds instructions for AI coding tools in general.
- **`CLAUDE.md`** is the file Claude Code reads. Having it import `AGENTS.md` avoids keeping two copies. If you use another tool, check which file it reads.

```text
Create an AGENTS.md at the root of this project, and a CLAUDE.md containing only the line @AGENTS.md.
Keep AGENTS.md short. It must say:
- the commands to build, run and test the project
- our architecture decisions are in docs/adr/: read them before changing the build, the tools or the test setup
- never go against an accepted ADR: to change a decision, write a new ADR with status Proposed and ask me
- never set an ADR to Accepted
```

**Check:** start a new session and ask it to replace Catch2 with another framework. It should point to your ADR and propose a new one, not just make the change. Then tell it not to go ahead, and discard anything it wrote.

```bash
git add AGENTS.md CLAUDE.md
git commit -m "Point AI assistants to our decisions"
```

## Step 6: Make the commands easy to remember

The commands are long, and you will type them all day. If you know npm, you are used to `npm run build`, so start from there:

```text
I feel like it is difficult to remember the build and launch commands. Is there any equivalent in C++ to the "npm run clean", "npm run build", or "npm run start" that we can use as shortcuts for the building process when I want to build or run by hand? Include one for starting the tests.
```

It may suggest changes to the CMake setup. Read them, and accept them if they make sense to you. We did, and the commands were still too hard to remember. The first answer is not the last, so say what's wrong and ask again:

```text
it is still too verbose. I just want a short memorable command like "run" or "test", or "clean"
```

We ended up with a `Makefile`, and these commands work in the container:

```bash
make build   # configure and compile
make run     # build, then run
make test    # build, then run the tests
make clean   # delete the build folder
```

This is a new decision, so `AGENTS.md` should now apply. Our AI wrote a fourth ADR with status Proposed, which we read and accepted. If yours did not, ask for one.

**Check:**

- `make run` prints `Hello, World!`.
- `make test` ends with `100% tests passed`.
- `docs/adr/` has a fourth ADR, and you have accepted it.
- `AGENTS.md` lists the short commands. If it doesn't, ask for them to be added.

```bash
git add .
git commit -m "Add short commands to build, run and test"
```

From now on, these are the only commands you need day to day.

> **[NOTE: Working on Windows without the container?]**
> `make` is not available there by default. The presets from our setup give you the equivalent commands, listed in the [reference files](https://learn.glassworks.tech/raytracer/project-setup/reference-files#windows-without-the-container).

## Step 7: Prepare for open source

The client wants a project that its partner studios can contribute to. You are not opening yours yet, but you can prepare it now. This time, the AI lists what's missing first, and changes nothing until you agree:

```text
We want this project to be ready for open source contributions later. We are not opening it yet, so don't publish anything or change the repository's visibility.

First, look at what is already here and list what an outside contributor would still need to build the project, run the tests and submit a change. Give one sentence on why each item is needed. Don't change anything until I have confirmed the list.

I expect the list to include:
- a licence
- CONTRIBUTING.md: setting up the dev container, the make commands, how we work with TDD, and how we use the ADRs in docs/adr/
- a code of conduct
- pull request and issue templates
- CI that builds the project and runs the tests on every pull request, using the same dev container

Rules:
- Don't choose the licence. Compare the main options in a few lines, and I will decide.
- Don't invent contact details, names or project policies. Ask me for them.
- Follow the accepted ADRs in docs/adr/. If a new tool or service is needed, write a new ADR with status Proposed.
- Only add what I confirm, and update the README and AGENTS.md to point to the new files.
```

Go through the list and ask yourself whether you need each item, and why. **The licence is your decision:** think about what the client and its partner studios need.

**Check:**

- Your project has the files you confirmed, and the README points to them.
- Your repository's visibility has not changed.
- The new CI has its own ADR, which you have read and accepted.
- After you push, a small pull request starts the CI, and the build and tests pass.

```bash
git add .
git commit -m "Prepare the project for contributors"
git push
```

## Step 8: Check the whole setup

The real test of a setup is a machine that has never seen it. Clone your project into a new folder, open it in its dev container, and run:

```bash
make run
make test
```

Better still, ask a classmate with a different kind of laptop to do the same. If it works for them with only your README to go on, you have done the job of a tech lead.

## If something goes wrong

### Git has lost your credentials in the container

VS Code passes your machine's SSH agent through to the container, but the agent needs your key loaded. Run the command for your system **on your own machine, not in the container**, using your own key's filename:

```bash
# macOS
ssh-add --apple-use-keychain ~/.ssh/id_ed25519

# Linux or WSL
ssh-add ~/.ssh/id_ed25519
```

On Windows without WSL, start the agent first, in PowerShell as an administrator:

```powershell
Get-Service ssh-agent | Set-Service -StartupType Automatic
Start-Service ssh-agent
ssh-add $HOME\.ssh\id_ed25519
```

Then reload the editor window and check from a terminal in the container:

```bash
ssh-add -l                # should list your key
ssh -T git@github.com     # should greet you by username
```

This only applies if your remote uses SSH (`git@...`), which `git remote -v` shows. With HTTPS, VS Code should share your machine's credential helper: make sure Git works outside the container, then reopen it.

### CMake says the cache is from a different directory

An error mentioning `CMakeCache.txt` and a different directory means that `build/` was created outside the container, perhaps by your AI assistant running CMake on your machine. Delete the folder from the container, then build again:

```bash
rm -rf build
make build
```

### The first build fails while downloading Catch2

CMake downloads Catch2 from GitHub on the first build, so you need internet access. `make clean` deletes the download too, so the next build needs internet access again.

### `make` says "missing separator"

The commands in a `Makefile` must be indented with a tab, not spaces. On Windows, this error can also come from line endings: see the warning in [Before you start](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#before-you-start).

### The container won't start

Check that Docker is running: `docker info` should print details about the server, not an error.
