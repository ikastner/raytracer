> **Section:** REFERENCE | **Page 10/22:** Engineering glossary | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/

# Engineering glossary

> **[TIP: TL;DR]**
> Every engineering idea of the course, in one place: what it is, where you met it, and where you'll meet it again at work. Ray tracing itself isn't here: its words belong in your own glossary, next to your domain model. Use these pages to revise, and to put a name on what you did. It's the name a colleague will use at your internship.

## How to read an entry

Each entry has three parts:

- **What it is**, in a sentence or two.
- **In this course:** where you met it, with a link to the step.
- **In industry:** where you'll meet it again, in a web or mobile project, or in the way a company works.

The course practised these ideas in C++, on a ray tracer, but none of them belongs to either. A tech lead asks the same questions about a React component as we asked about Sphere.

## The pages

The last column is the [course objective](https://learn.glassworks.tech/raytracer/#course-objectives) that each page serves.

| Page | What it covers | Objective |
| --- | --- | --- |
| [Discovery and requirements](https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements) | Understanding the problem and the client before you build: research, interviews, needs, spikes | Research, innovation and perspective |
| [Design principles](https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles) | SOLID, DRY, Clean Code, YAGNI, acyclic dependencies | Engineering culture |
| [Object-oriented design](https://learn.glassworks.tech/raytracer/engineering-glossary/object-oriented-design) | Classes from a domain model, encapsulation, immutability, composition, delegation, interfaces, polymorphism, contracts | Engineering culture |
| [Design patterns](https://learn.glassworks.tech/raytracer/engineering-glossary/design-patterns) | Adapter, Strategy, Composite, composition root | Engineering culture |
| [Lessons from C++](https://learn.glassworks.tech/raytracer/engineering-glossary/lessons-from-cpp) | Interface and implementation, compiler and linker, references, ownership, optional values, numbers that surprise | Engineering culture |
| [Testing and refactoring](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring) | TDD, seeing a test fail, breaking the code on purpose, choosing test values, characterisation tests, refactoring | Engineering culture |
| [Decisions and documentation](https://learn.glassworks.tech/raytracer/engineering-glossary/decisions-and-documentation) | ADRs, domain models, diagrams as code, the tech lead's review | Engineering culture |
| [Tools and workflow](https://learn.glassworks.tech/raytracer/engineering-glossary/tools-and-workflow) | Dev containers, builds, tasks, tests, dependencies, Git, CI | Engineering culture |
| [Working with AI](https://learn.glassworks.tech/raytracer/engineering-glossary/working-with-ai) | Using an assistant without losing control of the project | Engineering culture |
| [Open source and specifications](https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications) | Preparing a project for contributors, pull requests and reviews, RFCs, consensus | Open-source governance and architecture |
| [Distributed systems](https://learn.glassworks.tech/raytracer/engineering-glossary/distributed-systems) | Coordinator and workers, failures and how to survive them, chaos engineering | Distributed engineering and resilience |
| [Technology choices and technical debt](https://learn.glassworks.tech/raytracer/engineering-glossary/technology-choices-and-debt) | Choosing a library, technical debt, existing code, measuring before optimising | Technology choices and technical debt |

## Five threads through the course

The same few ideas came back at every milestone, each time a little bigger.

| Thread | Where it came back |
| --- | --- |
| **Decide, then write it down** | The [problem statement](https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements#problem-statement) of the discovery report, then an [ADR](https://learn.glassworks.tech/raytracer/engineering-glossary/decisions-and-documentation#architecture-decision-record) for every tool and every design choice, then the class's [RFC](https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications#rfcs-and-design-docs): one decision, then many decisions, for many projects |
| **Prove it** | Tests with values [from the maths](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring#expected-values-come-from-the-specification), each one [seen failing](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring#see-it-fail), code [broken on purpose](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring#break-it-on-purpose), and finally every worker's result compared with [a reference](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring#acceptance-criteria-and-conformance-tests) |
| **Change by adding, not by editing** | The [open/closed principle](https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles#open-closed), from the first [interface](https://learn.glassworks.tech/raytracer/engineering-glossary/object-oriented-design#interfaces) to the second shape, then measured for real by m2 |
| **An AI's answer is a lead** | In your research, your setup, your code and your reviews: [check it](https://learn.glassworks.tech/raytracer/engineering-glossary/working-with-ai#an-answer-is-a-lead-not-a-source), and [decide yourself](https://learn.glassworks.tech/raytracer/engineering-glossary/working-with-ai#ai-types-you-decide) |
| **Use the client's words** | The [ubiquitous language](https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements#ubiquitous-language) of the interview, the [domain model](https://learn.glassworks.tech/raytracer/engineering-glossary/decisions-and-documentation#domain-model), then the names of your classes and functions: `isHitBy`, `t`, `trace` |
