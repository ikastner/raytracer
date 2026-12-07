> **Section:** REFERENCE | **Page 22/22:** Technology choices and technical debt | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/technology-choices-and-debt

# Technology choices and technical debt

Every project chooses tools it didn't write, and takes shortcuts it will pay for later. The course made both kinds of choice on purpose, and wrote them down. [Week 3](https://learn.glassworks.tech/raytracer/#week-3-group-and-individual) is about the second kind: the last entries on this page will grow with it.

## Build or buy

Writing something yourself, or using what exists. The time you don't spend on a solved problem goes to the one only you can solve.

- **In this course:** why not write it ourselves? A PPM file takes ten lines, and nobody can open it. A PNG writer takes days, and bugs. So, a library.
- **In industry:** almost no one writes their own authentication, payments or date handling in a web app. Teams use a service or a library, and spend their time on what makes their product different.

## Comparing options

Criteria first, written down before you look, then every option against the same criteria, then a choice, recorded in an ADR. Choosing between two good options is still a decision.

- **In this course:** four PNG libraries, against a licence, nothing to install, our build, a readable interface, and a living project. Then the JPEG library of m2, and a JSON library in week 2.
- **In industry:** React Native or Flutter, Postgres or MongoDB, on criteria the team wrote before the comparison, rather than on what's popular this month. The table ends up in an ADR, and the next person to ask "why?" reads it.

## Wrapping a dependency

A library you chose can be replaced, if only one class knows about it. See [Adapter](https://learn.glassworks.tech/raytracer/engineering-glossary/design-patterns#adapter), and [dependency inversion](https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles#dependency-inversion).

- **In this course:** "what if we change our minds?", a tech lead's question about any library.
- **In industry:** the day a vendor raises its prices or shuts down its service, a team that wrapped it changes one module. A team that called it from everywhere changes everything.

## Choosing code you'll depend on

Before you build on someone else's project, look at it as you would at an open-source dependency: does it build, are its tests green, can you read it, and how much did it change between releases?

- **In this course:** choosing one ray tracer among your m2s, for your group in week 2.
- **In industry:** choosing a package, a starter template, or the internal service your feature will call. At an internship, it's also how you read the codebase you join.

## Technical debt

A shortcut, taken now, that makes every later change cost more until it's repaid. The metaphor is Ward Cunningham's: a loan, with interest. Debt you chose, with a reason and a note, is a decision. Debt nobody noticed is a surprise.

- **In this course:** each **park** of a tech lead's review is debt taken on purpose: a decision postponed, with a reason, not forgotten. A spike's leftovers are mostly decisions that nobody took. Week 3 is about handling it.
- **In industry:** tech debt tickets in a team's backlog, chosen and planned like features. And code nobody dares change, because nobody knows what depends on it: the debt nobody wrote down.

## Existing code

Most code you'll work on was written by someone else, often without tests. Michael Feathers defines legacy code as code without tests. The first job is to pin down what it does, then to change it safely.

- **In this course:** [characterisation tests](https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring#characterisation-tests) after the spike, then a group's chosen ray tracer that most of the group didn't write. Week 3 is about [working with old or defective code](https://learn.glassworks.tech/raytracer/#choix-technologiques-et-dette-technique).
- **In industry:** almost every internship starts in an existing codebase. Adding tests around the part you have to change, before changing it, is the habit that makes it safe.

## Measure before you optimise

Find out where the time goes before you try to save it. Intuition is usually wrong about it. Donald Knuth's "premature optimization is the root of all evil" warns against optimising what you haven't measured.

- **In this course:** `time make run` on the partner's set, with the time, the pixels and the triangles written down, and how long each part took, in your controller's summary. Week 3 adds [measuring tools and diagnostics](https://learn.glassworks.tech/raytracer/#choix-technologiques-et-dette-technique).
- **In industry:** the Performance panel of Chrome's developer tools and Lighthouse for a web page, Xcode's Instruments and Android Studio's profiler for an app, and a database's `EXPLAIN` for a slow query.

## A better algorithm, or more machines

More machines divide the time by their number, at best. A better algorithm or data structure can divide it by much more.

- **In this course:** [promised on the home page](https://learn.glassworks.tech/raytracer/#choix-technologiques-et-dette-technique), for week 3: good algorithms and data structures can be faster than a multithreaded approach.
- **In industry:** an index on a database table turns a query that reads a million rows into one that reads a few. A `Map` lookup replaces a loop inside a loop. Fixing an "N+1" query, which asks the database once per item of a list, beats any bigger server.
