> **Section:** REFERENCE | **Page 11/22:** Discovery and requirements | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements

# Discovery and requirements

Before any code, you need to know what problem you're solving, for whom, and how you'll know it's solved. These are the techniques of the [research session](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research), and their standard names. The session's [Names to know](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#names-to-know) gives a reference for each one.

## Discovery

The phase of a project where you understand the problem before you commit to building anything.

- **In this course:** the [research session](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research) and the [discovery report](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report), your first deliverable.
- **In industry:** agencies and product teams run a discovery phase before they quote or plan a build, and the UK government's service manual makes it a formal step. At an internship, it's your first week: reading the code and the documentation, and asking questions before you take a ticket.

## Desk research and primary research

Desk research, or secondary research, uses existing sources. Primary research collects what only people can tell you, first-hand.

- **In this course:** your own research [on ray tracing, C++ and existing renderers](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#axis-1-your-own-research), then [the client interview](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#axis-2-the-client-interview). Each one helped you ask better questions in the other.
- **In industry:** a product manager reads competitors' pricing pages and reviews before talking to users. A UX researcher runs user interviews. Both feed the same specification.

## Requirements elicitation

Extracting needs from the people who have them. What a client asks for is often a solution, and the need is behind it.

- **In this course:** the [client interview](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#axis-2-the-client-interview), and the needs you backed up with quotes in your report.
- **In industry:** the meeting where a client asks an agency for "an app like Uber, but for dog walking". The job is to find out what they actually need, which is rarely a copy of Uber.

## The known/unknown matrix

Sorts what you know from what you don't: known knowns, known unknowns, unknown knowns (assumptions you haven't noticed) and unknown unknowns.

- **In this course:** the [first step of your research](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#start-from-what-you-already-have), starting from the vague words of the problem: "fast enough to render a whole film".
- **In industry:** the list of assumptions and risks at a project's kick-off. A risk register is a team's known unknowns, written down, with someone in charge of each one.

## Ubiquitous language

One vocabulary, shared by the developers and the people of the domain, and used in the code too. It comes from *Domain-Driven Design*, by Eric Evans.

- **In this course:** the glossary you [started while researching](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#know-where-to-look) and grew with the client's talk. Then the names in the code: `sphere.isHitBy(ray)`, because "the names come from the client's words".
- **In industry:** if the business says "basket" and the code says `Cart`, every conversation between them needs a translation, and some get lost in it. Teams that practise Domain-Driven Design keep one word for each idea, in the code, the tickets and the meetings.

## Competitive analysis

Comparing existing products on the same criteria, in one table. In research, the same idea is called a state of the art.

- **In this course:** the [state of the art](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#state-of-the-art) of your discovery report, with every price dated and sourced.
- **In industry:** the "build or buy" question before any new feature. Comparing three authentication services, or three map providers for a mobile app, on the same criteria is the same table.

## The CRAAP test

Five criteria to judge a source: currency, relevance, authority, accuracy and purpose.

- **In this course:** [keeping your research under control](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#keep-your-research-under-control), and again when you compared PNG libraries: who wrote the page, and when?
- **In industry:** choosing an npm package. Who maintains it? When was the last release? Is the benchmark in its README written by its own author? A Stack Overflow answer about React from 2016 fails on currency.

## Spike

A short investigation, with a time limit, that answers one question. Its result is what you learned. Any code is a by-product. The word comes from Extreme Programming.

- **In this course:** first [your research](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#keep-your-research-under-control), with the interview as its time limit. Then the pinhole spike: one question, 45 minutes, on a branch, no tests, and notes as its result. You then kept the code and stabilised it, rather than throwing it away.
- **In industry:** "spike" tickets in Scrum teams, with a time box, and a proof of concept before a team commits to a library or a vendor. The answer goes in the ticket or in an ADR. The prototype's code is usually thrown away.

## Semi-structured interview

Prepared questions, with the freedom to follow the conversation when it goes somewhere useful.

- **In this course:** [the client interview](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#prepare): ranked questions, grouped by theme, in English, with follow-ups on what was just said.
- **In industry:** user interviews follow a discussion guide, not a script. So does a good meeting with a stakeholder at an internship.

## The Mom Test

Rob Fitzpatrick's three rules: talk about their life instead of your idea, ask about specifics in the past instead of opinions about the future, and listen more than you talk.

- **In this course:** [Ask about what the client does and has experienced](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#prepare): "How did you find out about the last render that failed?", rather than "Would you use a dashboard?"
- **In industry:** founders testing a start-up idea, and product managers who ask users about the last time they did something rather than "Would you use this feature?" The polite yes to the second question proves nothing.

## Funnel technique

Within a theme, move from open questions to closed ones: open, probe, confirm.

- **In this course:** ["What happens when a render fails?"](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#prepare), then "How often?", then "So you lose a night's work each time?"
- **In industry:** a support engineer with a bug report: "What happened?", then "Which browser?", then "So it only fails on Safari, is that right?"

## Five Whys

Asking why, again and again, to get from a symptom to its root cause.

- **In this course:** [digging beneath a requested solution](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#run-the-interview) during the interview: if the client says "we need X", ask what problem X solves.
- **In industry:** blameless post-mortems after a production incident. The site went down. Why? A migration locked a table. Why did it run at peak time? And so on, until the answer is a process to fix, not a person to blame.

## Active listening

Paying full attention, and rephrasing what you heard to check you understood.

- **In this course:** ["If I understand correctly, …"](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#run-the-interview), during the interview.
- **In industry:** reading a ticket back to the product owner before you start: "So the export must include archived orders too, right?" It's cheaper than a pull request that does the wrong thing.

## Affinity diagram

Clustering raw notes into themes, to see what they say together.

- **In this course:** [summarising the interview](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#summarise) by theme, rather than in the order it was said.
- **In industry:** UX research synthesis, with sticky notes on a Miro or FigJam board, and agile retrospectives, where the team groups its notes before it discusses them.

## Requirements traceability

Linking each requirement to where it came from, so anyone can check it, and your own ideas can't pass as the client's.

- **In this course:** in your [interview summary](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#client-interview-summary), every need cites the question and answer that prove it.
- **In industry:** every pull request linked to its ticket or issue, as in "Fixes #42", so that a year later, anyone can find out why a line of code exists.

## Functional and non-functional requirements

Functional requirements say what the software does. Non-functional requirements say how well it does it: performance, reliability, maintainability. Constraints are imposed from outside. ISO/IEC 25010 lists the qualities to check.

- **In this course:** [classifying the needs](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#summarise) from the interview. "Readable, tested, documented" and "fast enough to render a whole film" are [non-functional](https://learn.glassworks.tech/raytracer/#the-problem). "You will use C++" is a constraint.
- **In industry:** a login page must log users in, which is functional. It must answer in under a second, work with a screen reader and resist attacks, which are non-functional. It must use the company's existing identity provider, which is a constraint.

## Measurable requirements

A requirement you can check with a number. "Fast" isn't one. "A given number of minutes per frame, at a given resolution, on given hardware" is.

- **In this course:** [making needs measurable](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#summarise), and later the client's requirement that a lost tile is given to another worker within 30 seconds.
- **In industry:** service level objectives, such as "99.9% of API requests answer in under 300 ms". Google's Core Web Vitals turn "a fast web page" into numbers, such as its main content showing within 2.5 seconds.

## MoSCoW

Prioritising needs into Must, Should, Could and Won't.

- **In this course:** [setting priorities](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research#summarise) once the needs are classified.
- **In industry:** cutting a client's wish list down to a minimum viable product on a fixed budget, and choosing what goes into the next sprint.

## Problem statement

One sentence: who has the problem, what it is, and why it matters. It describes the problem, not a solution.

- **In this course:** the [first section](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#problem-statement) of your discovery report, with the form *[who] needs [what] because [why], but [obstacle]*.
- **In industry:** user stories ("As a nurse, I want…, so that…"), and the problem section that opens a design doc, a pitch or a grant application.
