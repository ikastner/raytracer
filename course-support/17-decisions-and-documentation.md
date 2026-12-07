> **Section:** REFERENCE | **Page 17/22:** Decisions and documentation | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/decisions-and-documentation

# Decisions and documentation

Six months from now, someone will ask why the project is the way it is. By then, nobody will remember. These are the ways the course wrote decisions down, next to the code.

## Architecture decision record

A short, numbered document, kept in the repository, that records one decision: its context and alternatives, the decision, its status, and its consequences, including the bad ones. The format is Michael Nygard's. A decision you change is marked superseded, not deleted, because the history is part of the value.

- **In this course:** [the first ADRs](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-4-write-your-decisions-down), for the dev container, CMake and Catch2, then one for every new tool and every design choice: the folders, the PNG library, Colour, the coordinates, "a shape has a material". The AI writes **Proposed**, and only you write **Accepted**, once you can defend every sentence.
- **In industry:** many companies keep ADRs in `docs/adr/`, and some publish theirs. They answer the question you'll ask in your first week at an internship: "Why do we use this database?" Without one, the answer is whoever was there at the time, if they're still around.

## Left out, and when it would be worth it

What you deliberately didn't do, and what would change your mind. It turns "we didn't think of it" into "we decided, for now".

- **In this course:** namespaces, one library per folder, an `include/` folder, each with the problem that would make it worth it. Writing that down, said the step, is the tech lead's job.
- **In industry:** the "non-goals" and "alternatives considered" sections of a design doc, and the "out of scope" line of a ticket.

## Domain model

A map of the concepts of the client's domain, what each one holds, and how they relate. You draw it before the code, so that the code has something to follow, and the client should be able to read it. Its usual form is a UML class diagram.

- **In this course:** from the explanation to a domain model, by underlining the nouns and circling the verbs of the client's talk. Then it changed with the code: a Colour box after the spike, ImageSaver after the first image, Material, Shape and Scene after the second shape.
- **In industry:** the diagram of a web app's data, drawn with the business before the database. Teams that follow Domain-Driven Design draw it in workshops with the people of the domain, sometimes with sticky notes in an event-storming session.

## Diagrams as code

A diagram written as text, in the repository, so that it's reviewed and versioned like the code it describes.

- **In this course:** your domain model in Mermaid, in `docs/domain/`, which GitHub draws.
- **In industry:** Mermaid diagrams in READMEs and pull requests, PlantUML in a company wiki, and architecture diagrams kept next to the services they describe. A diagram in a slide deck goes out of date the week it's drawn.

## Documentation in the repository

The project's documents live with its code: the discovery report, the domain model, the ADRs, the instructions for AI assistants and for contributors.

- **In this course:** [`docs/discovery/`](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#set-up-your-project) first, "the usual home for a project's documentation", then `docs/adr/` and `docs/domain/`, the README, `AGENTS.md` and `CONTRIBUTING.md`.
- **In industry:** "docs as code": Markdown in the repository, reviewed in pull requests and published by CI. The site you're reading is written this way.

## The tech lead's review

Reading code you didn't write, against principles, and deciding what goes in. For each finding: **fix, park, keep or reject**, with a reason. Review it yourself first, then compare with an AI's review, and check its claims: a review can be wrong too.

- **In this course:** at the end of every session: Vector, what the spike left behind, the first interface, the second shape. "Each park is a decision postponed, with a reason, not forgotten."
- **In industry:** pull request reviews in any team. Comments marked as blocking or as a "nit", a "won't fix" label on an issue, and a ticket in the backlog for each park, so that it's postponed and not lost.

## The tech lead's job

Making sure the whole team works in a stable, consistent way. A good tech lead solves a problem once, for everyone, and writes the solution down in the repository.

- **In this course:** [acting as the tech lead of your own project](https://learn.glassworks.tech/raytracer/project-setup/#a-tech-leads-job): a setup that your classmates could use in week 2, with only your README to go on.
- **In industry:** the engineer who writes the onboarding guide, sets up the linter and the CI, and answers a question once, in the README, rather than ten times in the team's chat. In a large company, a platform team does it for every team.
