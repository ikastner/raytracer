> **Section:** REFERENCE | **Page 19/22:** Working with AI | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/working-with-ai

# Working with AI

An AI assistant wrote most of the course's code, and you stayed in charge of it. These are the habits that made that possible. None of them is about one tool: they hold for any assistant, and for the next one.

## Bootstrap the start, not the whole project

Use an assistant to get started on what you don't know yet, a little at a time, and keep the design decisions for yourself.

- **In this course:** [how we use AI here](https://learn.glassworks.tech/raytracer/project-setup/#how-we-use-ai-here). Ask for the whole project, and you drown in code you can't check. Accept everything, and the AI has made your design decisions for you.
- **In industry:** asking an assistant to set up a new app, a CI workflow or a test configuration is everyday work. Asking it for a whole feature produces a pull request that nobody in the team can review.

## AI types, you decide

You keep three decisions: **the numbers, the names and the next step.** The AI does the typing, one small step at a time, and you must be able to explain every line.

- **In this course:** AI types, we decide, and the tests check, from the Vector class on. The shape of a header is a design decision, so it comes from you.
- **In industry:** your name is on the pull request, whoever typed it. "Why did you do it this way?" needs an answer other than "the AI did".

## A good request

Context, a limit, and the needs: what this is, what's out of scope, and what you want, with nothing more.

- **In this course:** [your first request](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-2-send-your-first-request), after [deciding what you need](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-1-decide-what-you-need) without naming tools. Then prompts that say "Only the test" or "Don't change any number in the tests".
- **In industry:** the same three parts make a good ticket for a colleague. A request with no limit gets more than you asked for, from a person or from an AI.

## One small step, read, predict, run

Send one small request, read every change before you accept it, predict what the tests will say, then run them.

- **In this course:** the six moves of every step, with the assistant set to ask before each edit.
- **In industry:** small pull requests get real reviews, and huge ones get "looks good to me". An assistant's change is no different: if it's too big to read, it's too big to accept.

## An answer is a lead, not a source

An AI can invent titles, links, facts and claims about your own code, with total confidence. Check what you keep against a source you can cite, or by running it.

- **In this course:** [use AI to get your bearings, not as a source](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#keep-your-research-under-control). Then in the code: the "probably fine for a one-pixel spike" about a sphere behind the eye, and an invented detail of a licence in an ADR. "An AI's warning is a lead, not a verdict."
- **In industry:** package names that don't exist, functions missing from the version you use, confident answers about a licence. Check the official documentation before you build on an answer.

## Instructions that last

A new session remembers nothing of the last one. Rules it must follow go in a file in the repository, which every session reads.

- **In this course:** [`AGENTS.md`, and `CLAUDE.md`](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-5-make-future-sessions-read-them), which points to it: the commands, the ADRs to respect, then how we work, because DRY applies to prompts too.
- **In industry:** teams commit these files with the code, so that every developer's assistant follows the same rules. `AGENTS.md` is read by several tools, and others have their own, such as `.github/copilot-instructions.md` for GitHub Copilot.

## Tests an AI writes after its code

If an AI writes the code, then its tests, the tests agree with the code, right or wrong. The expected values have to come from somewhere else.

- **In this course:** why the test comes first, and after the spike, why "write tests for Sphere" would have recorded the bug.
- **In industry:** an assistant asked to "add tests" to existing code writes [characterisation tests](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring#characterisation-tests), bugs included. Take the expected values from the ticket's acceptance criteria.

## An AI's review can be wrong

An AI's review is a second opinion, not a verdict. Review first yourself, then check its line numbers and its claims, including "no issues".

- **In this course:** a review that said `trace` calls `isHitBy` twice, when it calls it once, and one that said "no issues" while a branch had no test. And a reviewer that doesn't catch its own habits, such as comments that repeat the code.
- **In industry:** AI review bots on pull requests are common, and so are their false alarms and the bugs they miss. A human still approves the merge.
