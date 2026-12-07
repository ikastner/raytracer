# Raytracer Course Support — Glassworks (`learn.glassworks.tech/raytracer`)

> Complete scrape of all 22 pages of the course support.
> - [All-in-One Complete Support (`FULL-COURSE.md`)](./FULL-COURSE.md)

## Table of Contents

| # | Section | Title | File | Source URL |
|---|---|---|---|---|
| 1 | Introduction | Technical Strategy as a Tech-Lead | [`01-technical-strategy-as-a-tech-lead.md`](./01-technical-strategy-as-a-tech-lead.md) | https://learn.glassworks.tech/raytracer/ |
| 2 | Introduction | Milestones and deadlines | [`02-milestones-and-deadlines.md`](./02-milestones-and-deadlines.md) | https://learn.glassworks.tech/raytracer/milestones |
| 3 | MILESTONE 0 | Research and the client interview | [`03-research-and-the-client-interview.md`](./03-research-and-the-client-interview.md) | https://learn.glassworks.tech/raytracer/veille-perspective/ |
| 4 | MILESTONE 0 | How to research this project | [`04-how-to-research-this-project.md`](./04-how-to-research-this-project.md) | https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research |
| 5 | MILESTONE 0 | Your discovery report | [`05-your-discovery-report.md`](./05-your-discovery-report.md) | https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report |
| 6 | MILESTONE 0 | Deliverable (Milestone m0) | [`06-deliverable-milestone-m0.md`](./06-deliverable-milestone-m0.md) | https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation |
| 7 | MILESTONE 1 | Project setup | [`07-project-setup.md`](./07-project-setup.md) | https://learn.glassworks.tech/raytracer/project-setup/ |
| 8 | MILESTONE 1 | Step by step | [`08-step-by-step.md`](./08-step-by-step.md) | https://learn.glassworks.tech/raytracer/project-setup/step-by-step |
| 9 | MILESTONE 1 | Reference files | [`09-reference-files.md`](./09-reference-files.md) | https://learn.glassworks.tech/raytracer/project-setup/reference-files |
| 10 | REFERENCE | Engineering glossary | [`10-engineering-glossary.md`](./10-engineering-glossary.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/ |
| 11 | REFERENCE | Discovery and requirements | [`11-discovery-and-requirements.md`](./11-discovery-and-requirements.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements |
| 12 | REFERENCE | Design principles | [`12-design-principles.md`](./12-design-principles.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles |
| 13 | REFERENCE | Object-oriented design | [`13-object-oriented-design.md`](./13-object-oriented-design.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/object-oriented-design |
| 14 | REFERENCE | Design patterns | [`14-design-patterns.md`](./14-design-patterns.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/design-patterns |
| 15 | REFERENCE | Lessons from C++ | [`15-lessons-from-c.md`](./15-lessons-from-c.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/lessons-from-cpp |
| 16 | REFERENCE | Testing and refactoring | [`16-testing-and-refactoring.md`](./16-testing-and-refactoring.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring |
| 17 | REFERENCE | Decisions and documentation | [`17-decisions-and-documentation.md`](./17-decisions-and-documentation.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/decisions-and-documentation |
| 18 | REFERENCE | Tools and workflow | [`18-tools-and-workflow.md`](./18-tools-and-workflow.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/tools-and-workflow |
| 19 | REFERENCE | Working with AI | [`19-working-with-ai.md`](./19-working-with-ai.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/working-with-ai |
| 20 | REFERENCE | Open source and specifications | [`20-open-source-and-specifications.md`](./20-open-source-and-specifications.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications |
| 21 | REFERENCE | Distributed systems | [`21-distributed-systems.md`](./21-distributed-systems.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/distributed-systems |
| 22 | REFERENCE | Technology choices and technical debt | [`22-technology-choices-and-technical-debt.md`](./22-technology-choices-and-technical-debt.md) | https://learn.glassworks.tech/raytracer/engineering-glossary/technology-choices-and-debt |

---

> **Section:** Introduction | **Page 1/22:** Technical Strategy as a Tech-Lead | **URL:** https://learn.glassworks.tech/raytracer/

# Technical Strategy as a Tech-Lead

> **[TIP: TL;DR]**
> The overall vision of this 3-week module is to **practice the art and craft** of software engineering in a technically challenging domain. Like a sport or a musical instrument, practice makes perfect, and we will be exercising many engineering skills: from domain research, client needs extraction and domain modelling, through engineering principles like SOLID, DRY and OOP, all the way to innovation.

## The problem

It's 2035. AI writes all the code anyone could want, for free. A generation of "vibe-coders" has flooded the market with software that works on the day of the demo and that nobody can maintain afterwards. The big 3D studios learned this the hard way: their rendering tools, generated in a hurry, broke one after the other, and no one on staff could explain why.

Your client, a renowned film studio in Los Angeles, can generate as much code as it likes. What it needs is a team that delivers a **ray tracer** it can trust, maintain and extend for years. A ray tracer renders 3D images by simulating how light bounces around a scene. The studio wants one that is readable, tested, documented, open to contributions from its partner studios, and fast enough to render a whole film.

![Example of a scene rendered by a basic ray tracer with 4 levels of reflection. There is room for improvement!](https://learn.glassworks.tech/raytracer/assets/images/sphere-galaxy-on-plane-6cad59024131ff9ecd3d63695eef6c49.png)

*Example of a scene rendered by a basic ray tracer with 4 levels of reflection. There is room for improvement!*

One constraint remains from the old days: every modern language has become proprietary and costs a fortune in royalties, except one. **You will use C++.** It is still the language of production renderers, it makes you think about memory and performance, and AI-generated C++ needs a careful reviewer.

## Course Objectives

With this module, we are throwing you in the deep end. You need to speak the language of the client (English), master a technically challenging domain and use a programming language you don't know, all while building a maintainable, high-quality piece of code.

By the end of this course, you will have acquired skills in the following domains.

### Veille, innovation et perspective

- How to listen to a client, ask questions and extract needs
- Performing a review of the state of the art
- Researching what steps should be taken to accomplish the task
- Defining a vision and driving a project with measurable performance indicators
- Communicating in English

### Culture d'ingénierie

- Software engineering principles, revised and put into practice: SOLID, DRY, Clean Code
- Using AI intelligently: creating good, maintainable code without losing control
- Documenting choices
- Object-Oriented Programming, revised and put into practice: encapsulation, polymorphism, composition, ...
- Optimisation: what it is, how we do it, why we do it
- Communicating and documenting in English

### Gouvernance et architecture Open Source

- Setting up a project for Open Source
- Contributing to and participating in Open Source projects
- RFCs and community participation
- Animate an open-source project in English

### Ingénierie distribuée et résilience

- The coordinator/worker pattern
- Massively parallel work
- Fault tolerance

### Choix technologiques et dette technique

- Working with old or defective code
- Measuring tools and diagnostics
- Understand (through working proven example) that good algorithms and data structures can be faster than multithreaded approach.

## Course planning

The course has an individual component and a group component. [Milestones and deadlines](https://learn.glassworks.tech/raytracer/milestones) lists every deliverable, with when it starts and when it's due.

### Week 1: individual

Client interview, project setup, understanding the domain, research spikes.

This week, you will be closely guided by the teacher, with live-coding sessions followed by time to complete the work on your own.

You will work alone and be evaluated alone.

Your deliverable will be a GitHub project. As the course progresses, you will be asked to produce artifacts that live in this project.

### Week 2: group

Two days in class and two days remote.

During the week, you will form groups in the spirit of open source and contribute to your own and each other's projects.

The entire class will work together towards a specific goal, and you will be evaluated both individually (your contributions) and as a group (progress towards the goal).

The deliverable will continue to be a GitHub project, through history and contributions.

### Week 3: group and individual

**The first day, as a group**

- Time to prepare the final test
- Then the final interactive demonstration, in front of the entire class and requiring the active participation of the entire class

The deliverable is a live and successful demonstration.

**The rest of the week, individually**

You will concentrate on handling technical debt, diagnostics and optimisation strategies.

---

> **Section:** Introduction | **Page 2/22:** Milestones and deadlines | **URL:** https://learn.glassworks.tech/raytracer/milestones

# Milestones and deadlines

> **[TIP: TL;DR]**
> The course has five deliverables. m0, m1 and m2 are yours alone, m3 is your group's, and your contribution to the RFC is yours again. This page lists them all, with when each one starts and when it's due. Each deliverable has its own page with the details.

## At a glance

| Milestone | Deliverable | Who | Starts | Due |
| --- | --- | --- | --- | --- |
| `m0` | [Discovery report](https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation) | You | Monday 16 November | Monday 16 November at 23:00 |
| `m1` | Base project *(not yet published)* | You | Monday 16 November | Sunday 22 November at 23:59 |
| `m2` | Extending the base project *(not yet published)* | You | Monday 23 November | Sunday 6 December at 23:59 |
| `m3` | Distributed rendering *(not yet published)* | Your group | Monday 7 December | Monday 4 January at 12:30 |
| `m3-contribution` | Contribution to the RFC *(not yet published)* | You | Monday 7 December | Friday 11 December at 18:00 |

All times are Paris time. A milestone starts with its first session, except m2, which has none: its request is published at the m1 deadline, and you start the next day. A deliverable marked "not yet published" gets its link when its chapter is released.

## m0: discovery report

Before any code, your first understanding of the problem: a problem statement, a summary of the client interview, the state of the art, and what ray tracing and C++ are, in your own words. It's one document, in your own GitHub project.

- **Hand in:** the tag `m0` on your project.
- **Evaluated:** the report as it stands at the tag. A script and Claude make a first pass, then the teacher validates it.

## m1: base project

The ray tracer of week 1, built by following the course notes, from the project setup to a ball lit by the sun on a floor. It includes its tests and its documents: your ADRs and your domain model.

- **Hand in:** the tag `m1` on your project.
- **Evaluated:** together with m2. m1 is its starting point.

## m2: extending the base project

A new request from the client. You extend your m1 to meet it, applying the object-oriented design and the SOLID principles that you practised in week 1. The request, and how it's evaluated, are published at the m1 deadline.

- **Hand in:** the tag `m2` on your project.

## m3: distributed rendering

Week 2, in groups. Your group builds distributed rendering into one of its ray tracers, so that every laptop in the room can help with a render. The evaluation is a live event, in class: each group in turn runs a render in front of everyone, on everyone's laptops.

- **Hand in:** the tag `m3` on your group's project, by Monday 4 January at 12:30. The evaluation follows that afternoon. Straight after your group's render, you hand in its run folder, with the report your controller saves.
- **Evaluated:** on site, by what happens during the renders, and from your controller's report.

## m3-contribution: contribution to the RFC

Also week 2, on your own. The whole class writes one specification, the RFC, so that the groups' ray tracers can work together. Your mark is what you wrote in its repository.

- **Hand in:** there is nothing to tag. Your pull requests, reviews, comments and issues in the RFC's repository count until Friday 11 December at 18:00.
- **Evaluated:** from the repository's contribution log. A script collects what you wrote, Claude proposes a mark with quotes, and the teacher checks every mark.

---

> **Section:** MILESTONE 0 | **Page 3/22:** Research and the client interview | **URL:** https://learn.glassworks.tech/raytracer/veille-perspective/

# Research and the client interview

> **[TIP: TL;DR]**
> In this session, you find out what you are really building. You research the domain, interview the client, and write up what you learned in your own Git project. By the end of it, you can state the problem in one sentence and back up your claims with sources.

## How it runs

| What | How |
| --- | --- |
| [How to research this project](https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research) | Talk by the teacher, about 1 hour |
| Research the domain and prepare your questions for the client | On your own |
| Client interview, 1 hour maximum | Whole class, round robin |
| Set up your Git project and write your [discovery report](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report) | On your own |
| [Hand in your report](https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation) with the tag `m0` | By the deadline |

Come to the interview with a ranked list of questions, written in English. That list is the one thing you must have finished before the interview.

The interview is shared, but your notes and your report are your own: [this week, you work alone and are evaluated alone](https://learn.glassworks.tech/raytracer/#week-1-individual).

---

> **Section:** MILESTONE 0 | **Page 4/22:** How to research this project | **URL:** https://learn.glassworks.tech/raytracer/veille-perspective/how-to-research

# How to research this project

Before you write any code, you need to understand the problem. This stage of a project is called **discovery**. The [UK government's service manual](https://www.gov.uk/service-manual/agile-delivery/how-the-discovery-phase-works) sums it up: "Before you commit to building a service, you need to understand the problem that needs to be solved."

Your research has two axes, and each has a standard name:

- **Desk research**, or secondary research: what you can find out yourself from existing sources.
- **Primary research**: what you can only learn first-hand. Here, that is the client interview. Extracting needs from a client is called **requirements elicitation**.

The two feed each other. Desk research lets you ask better questions, and the client's answers tell you what to research next.

## Axis 1: your own research

### Start from what you already have

The [problem statement](https://learn.glassworks.tech/raytracer/#the-problem) is your only material for now. Go through it line by line and sort what you find into this matrix:

|  | Known | Unknown |
| --- | --- | --- |
| **You are aware of it** | **Known knowns:** facts the statement gives you. *"You will use C++."* | **Known unknowns:** your questions. *How fast is "fast enough"?* |
| **You are not aware of it** | **Unknown knowns:** assumptions you have not noticed you are making. *Where does a render run: on an artist's desk, or overnight on a render farm? You have probably already pictured one.* | **Unknown unknowns:** what has not crossed your mind. *Only broad reading and the client can reveal these.* |

Vague words are your best lead. Take "fast enough to render a whole film":

> A 90-minute film at 24 frames per second is 129,600 frames. At 1 minute per frame, one machine needs 90 days. At 1 hour per frame, it needs almost 15 years.

"Fast enough" has become a real question: how long can one frame take, at what resolution, and on how many machines? The statement contains more words like this one. Find them.

### Decide who can answer each unknown

For each unknown, ask yourself: can I find this out, or does only the client know?

| Unknown | Who can answer |
| --- | --- |
| How does a ray tracer work out the colour of a pixel? | You, through research |
| What do existing renderers cost? | You, through research |
| What does the studio render with today, and what goes wrong? | Only the client |

Do not ask the client anything a search engine can answer. It wastes their time and your credibility.

### Know where to look

Work from broad to deep:

1. **Vocabulary.** Keep a glossary of the domain's terms as you meet them. You will need these words to follow what the client says, and they make your next searches better. A vocabulary shared by the team and the client is called a **ubiquitous language**.
2. **Existing solutions.** This is your state of the art. Look for both commercial and open-source solutions, and find out how the film industry got here. Compare every product on the same criteria in one table, which is known as a **competitive analysis**. Keep asking yourself: if these exist, why does this client want another one?
3. **Technical foundations.** Read just enough for a first understanding of ray tracing and of C++. For each one, find a resource to get started and a reference to come back to.

Finding these sources is part of the work, so this page does not list them. Here are two ways to go about it.

#### Search strategically

Search in English. Your first searches will be clumsy, because you do not know the domain's words yet. Each page you read gives you better words, so search again with them.

| Strategy | Example searches |
| --- | --- |
| Start from the words of the problem statement | `rendering software used in film production` |
| Start from something you already know | `what renderer does [a studio you know] use` |
| Let one result lead to the next | `[product] alternatives`, `[product] vs [other product]` |
| Look for overviews written by researchers | `history of [topic] survey paper`, `[topic] state of the art filetype:pdf` |
| Find a way in | `[topic] from scratch`, `learn [language] tutorial`, `[language] for [a language you know] programmers` |
| Find what practitioners rely on | `[language] coding guidelines`, `[language] common pitfalls`, `best book on [topic] site:reddit.com` |
| Keep to recent pages | `[product] pricing after:2026` |

Some of these examples use **search operators**: `site:` limits results to one website, `filetype:` to one type of document and `after:` to pages updated since a given date. Once you find a good source, read what it cites: the reference list of a good survey is a search in itself.

#### Ask an AI for a map

An AI assistant can draw you a map of the domain and give you search terms. Start from these two prompts and adapt them:

```text
I am a software engineering student. A film studio has asked me to build a ray
tracer, and I know nothing about this domain yet. Give me a map of it so I can
research it myself:

1. The 15 terms I need to understand first, each with a one-line definition.
2. The main solutions used in film production today, commercial and open source,
   grouped by type, with what sets each one apart.
3. How the film industry came to work this way, in a few lines.
4. For each point, the search terms and the kind of source I should use to check it.

Do not quote prices or performance figures. Tell me when you are unsure.
```

```text
I know [the languages you know] and I have a few hours to get a first
understanding of [ray tracing / C++]. Suggest:

1. One widely recommended resource to get started and one reference to come back
   to, and why you chose them.
2. What I can safely ignore for now.
3. Three questions I should be able to answer without my notes by the end.

Only name resources you are sure exist, and tell me how to find them.
```

Treat the answers as leads. Open every product and resource yourself, because an AI can invent titles and links, and cite the original source rather than the AI.

### Keep your research under control

- **Set a time limit.** Research never feels finished, and you have until the interview. A time-limited investigation that answers a specific question is called a **spike**. Stop when more reading would no longer change your questions.
- **Record your sources as you go:** the URL, the date, and what you took from it. A price without a date is worthless.
- **Judge your sources.** The **CRAAP test** gives you five criteria: currency, relevance, authority, accuracy and purpose. A vendor's website is a good source for its own prices, and a biased one for how it compares with its competitors.
- **Use AI to get your bearings, not as a source.** It is good at explaining a concept or suggesting search terms. It can also state wrong prices and features with total confidence. Check anything you keep against a source you can cite.

## Axis 2: the client interview

The interview is **semi-structured**: you prepare your questions, but you follow the conversation when it goes somewhere useful. You have 1 hour at most, and you take turns to ask (round robin).

### Prepare

- **Start from your known unknowns**, keeping the ones only the client can answer.
- **Test each question.** What decision would the answer change? If none, drop it.
- **Rank your questions.** You will only get a few turns, and someone else may ask your best question first. Prepare more than you think you need.
- **Group them by theme:** for example, who uses the software, how the work is done today, what goes wrong, what success looks like, and what the constraints are.
- **Write them in English and say them out loud** at least once.

Ask about what the client does and has experienced, not about your ideas. This is the core of **The Mom Test**, which has three rules: talk about their life instead of your idea, ask about specifics in the past instead of generalities or opinions about the future, and talk less and listen more.

| Avoid | Why | Ask instead |
| --- | --- | --- |
| "Do you want it to be fast?" | Closed, and the answer is always yes | "How long can one frame take before it becomes a problem?" |
| "Would you use a dashboard to monitor renders?" | Pitches your idea, and a polite yes proves nothing | "How did you find out about the last render that failed? What happened next?" |
| "What features do you want?" | So broad that you get a wish list | "Walk me through how a shot gets from the artist to the final frame." |
| "What is a ray tracer?" | You can look this up | Nothing: research it yourself |

Within a theme, move from open questions to closed ones. This is the **funnel technique**:

1. Open: "What happens when a render fails?"
2. Probe: "How often does that happen?"
3. Confirm: "So you lose a night's work each time, is that right?"

### Run the interview

- **Listen to every answer, not just the ones to your questions.** A follow-up on what was just said is often better than your next prepared question. Never repeat a question that has already been answered.
- **Take notes throughout.** You will write your report from them. Note who asked what, and take down the client's exact words for anything important, especially numbers.
- **Chase vague words.** "What do you mean by reliable?" "Can you give me an example?" "How many? How often?"
- **Dig beneath a requested solution.** If the client says "we need X", ask what problem X solves. Repeatedly asking why to reach the root cause is known as the **Five Whys**. You only have one turn at a time, so when someone opens a promising thread, pick it up on your turn.
- **Check that you understood.** "If I understand correctly, ..." Rephrasing what you heard is part of **active listening**.
- **Let the client talk.** Do not fill silences, suggest answers or defend your ideas.
- **Point out contradictions politely.** Clients are not always consistent, and it is better to find out now.
- **Close with one last question:** "What should we have asked you that we didn't?" It is your best tool against unknown unknowns.

### Summarise

Do this the same day, while you still remember what your notes mean.

1. **Group your notes by theme.** Clustering raw notes into themes is known as an **affinity diagram**.
2. **Separate three things:** what the client said, what you conclude from it, and what is still open.
3. **Back up every point.** Each need points to the question and answer it came from. This is **requirements traceability**. It lets anyone check your claims, and it stops your own ideas passing as the client's.
4. **Classify and prioritise.** Split needs into functional (what the software does), non-functional (how well it does it) and constraints. **ISO/IEC 25010** is a useful checklist for the non-functional ones, with qualities such as performance efficiency, reliability and maintainability. **MoSCoW** (Must, Should, Could, Won't) is the usual way to set priorities. Today's [discovery report](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report) does not need this step.
5. **Make needs measurable** wherever the answers allow it. "Fast" is not a requirement. "A given number of minutes per frame, at a given resolution, on given hardware" is.

On a real project, you would then send this summary to the client and ask them to correct it.

## Names to know

These are the standard names for the techniques above. You do not need to read everything here, but they are the right search terms when you want to go further.

| Name | What it is |
| --- | --- |
| [Discovery](https://www.gov.uk/service-manual/agile-delivery/how-the-discovery-phase-works) | The project phase where you understand the problem before you build |
| [Primary and secondary research](https://www.qualtrics.com/articles/strategy-research/primary-vs-secondary-research/) | First-hand data versus existing sources. Secondary research is also called desk research |
| [Requirements elicitation](https://en.wikipedia.org/wiki/Requirements_elicitation) | Extracting needs from stakeholders. Part of requirements engineering, covered by [ISO/IEC/IEEE 29148](https://committee.iso.org/standard/72089.html) and the [SWEBOK](https://www.computer.org/education/bodies-of-knowledge/software-engineering) |
| [Known/unknown matrix](https://en.wikipedia.org/wiki/There_are_unknown_unknowns) | Sorts what you know from what you don't. Also called the Rumsfeld matrix |
| [Ubiquitous language](https://martinfowler.com/bliki/UbiquitousLanguage.html) | A vocabulary shared by developers and domain experts, from *Domain-Driven Design* by Eric Evans |
| [Competitive analysis](https://en.wikipedia.org/wiki/Competitor_analysis) | Comparing existing products on the same criteria |
| [Search operators](https://support.google.com/websearch/answer/2466433) | Commands that refine a search, such as `site:` and `filetype:` on Google |
| [Spike](http://www.extremeprogramming.org/rules/spike.html) | A short investigation to answer a specific question, from Extreme Programming |
| [CRAAP test](https://library.csuchico.edu/sites/default/files/craap-test.pdf) | Five criteria for judging a source, by Sarah Blakeslee at California State University, Chico |
| [Semi-structured interview](https://en.wikipedia.org/wiki/Semi-structured_interview) | Prepared questions, with freedom to follow up |
| [The Mom Test](https://www.momtestbook.com/) | Rob Fitzpatrick's book on asking questions that even your mother can't lie to you about |
| [Funnel technique](https://www.nngroup.com/articles/the-funnel-technique-in-qualitative-user-research/) | Moving from broad, open questions to narrow, closed ones |
| [Five Whys](https://en.wikipedia.org/wiki/Five_whys) | Repeatedly asking why to reach a root cause, described by Taiichi Ohno at Toyota. The number five is not a strict rule |
| [Active listening](https://en.wikipedia.org/wiki/Active_listening) | Paying full attention, and rephrasing to check you understood |
| [Affinity diagram](https://en.wikipedia.org/wiki/Affinity_diagram) | Clustering notes into themes. Also called the KJ method, after Jiro Kawakita |
| [Requirements traceability](https://en.wikipedia.org/wiki/Requirements_traceability) | Linking each requirement to where it came from |
| [ISO/IEC 25010](https://committee.iso.org/standard/78176.html) | The international standard's model of software product quality |
| [MoSCoW](https://en.wikipedia.org/wiki/MoSCoW_method) | Prioritising into Must, Should, Could and Won't, created by Dai Clegg |

---

> **Section:** MILESTONE 0 | **Page 5/22:** Your discovery report | **URL:** https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report

# Your discovery report

> **[TIP: TL;DR]**
> By the [m0 deadline](https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation), your personal GitHub project contains one document, `docs/discovery/discovery-report.md`, with five sections: problem statement, interview summary, state of the art, ray tracing and C++.

## Set up your project

Create a personal repository on GitHub, with a README. You will use it for the rest of the module, so choose a name you are happy to keep.

Clone it and add the report:

```bash
git clone git@github.com:your-username/your-project.git
cd your-project
mkdir -p docs/discovery
touch docs/discovery/discovery-report.md
```

You should end up with this structure:

```text
your-project/
├── README.md
└── docs/
    └── discovery/
        └── discovery-report.md
```

> **[NOTE: Why docs/discovery?]**
> No standard imposes this folder name. `docs/` is the usual home for a project's documentation, and discovery is the usual name for this phase of a project, so anyone joining your project knows what to expect. Other kinds of documents will sit next to it in `docs/` as the module goes on.

## Write the report

Write in English, and commit and push as you go. Copy this template:

```md
# Discovery report

## Problem statement

[One sentence.]

## Client interview summary

### [Theme]

**Need:** [What the client needs, in your words.]

> **Q ([who asked]):** "[The question.]"
>
> **A:** "[The client's answer, as close to their words as you can.]"

**My conclusion:** [What you conclude from this, if anything.]

### Open questions

- [What you still don't know, and any contradictions you noticed.]

## State of the art

| Solution | Maker | Licence | Pricing (date checked) | Capabilities | Sources |
|---|---|---|---|---|---|
|   |   |   |   |   |   |

[A few lines: what do you conclude from this table?]

## What is ray tracing?

[One paragraph, in your own words.]

**Sources:** [What you started from and the reference you would come back to, with links.]

## What is C++?

### Programming paradigms

[Your first understanding.]

### What to watch out for

[Your first understanding.]

### Shaping the domain model

[Your first understanding.]

**Sources:** [What you started from and the reference you would come back to, with links.]
```

### Problem statement

Write one sentence that says who has the problem, what the problem is and why it matters. Describe the problem, not how you plan to solve it. Your test: would the client agree with it, and would someone outside the project understand it?

If you are stuck, try this form: *[who] needs [what] because [why], but [obstacle]*. Here is an example from another domain:

> Hospital nurses need to see a patient's current prescriptions at the bedside because dosing errors are dangerous, but the records are only available on a shared computer at the nurses' station.

### Client interview summary

Summarise what you learned by theme, rather than in the order it was said. Every need must cite the question and answer that prove it. If you can't cite one, it is your own idea and not the client's: label it as your conclusion, or leave it out.

List what is still open too. A clear unanswered question is more useful than a guess.

### State of the art

Cover existing solutions, their pricing and their capabilities, using the same criteria for each. Include both commercial and open-source solutions.

Every price needs the date you checked it and a source. If a vendor does not publish its price, say so.

End with a few lines on what you conclude: what these solutions have in common, and where they fall short for this client.

### What is ray tracing?

One paragraph on what goes in, what comes out and what happens in between. This is a first understanding, and you will revise it as the module goes on. It must be your own, though: if you can't explain it without your notes, you aren't done yet.

End with your sources: the resource you started from and the reference you would come back to.

### What is C++?

This is also a first understanding, in your own words. Answer three questions:

- **Programming paradigms:** which paradigms does C++ support, and how does that compare with the languages you already know?
- **What to watch out for:** what does C++ leave up to you that those languages handle for you? What are the classic traps?
- **Shaping the domain model:** your domain model is how your code will represent the concepts of the client's domain. Given the paradigms you listed, how should C++ shape the way you build it?

End with your sources, as for ray tracing.

## Before you finish

- [ ]  The problem statement is one sentence.
- [ ]  Every need cites a question and an answer.
- [ ]  Every price has a date and a source.
- [ ]  The ray tracing and C++ sections are in your own words, and each lists its sources.
- [ ]  Everything is committed and pushed to GitHub.
- [ ]  Your work is [handed in](https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation): tagged `m0`, with your project shared and your details in the class sheet.

---

> **Section:** MILESTONE 0 | **Page 6/22:** Deliverable (Milestone m0) | **URL:** https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation

# Milestone m0

> **[TIP: TL;DR]**
> By **Monday 16 November at 23:00**, your report is tagged `m0` on GitHub, your project is shared with `glassworks`, and your details are in the class sheet.

## What you hand in

|  |  |
| --- | --- |
| **Due** | Monday 16 November at 23:00 |
| **Tag** | `m0` |
| **Evaluated** | `docs/discovery/discovery-report.md`, as it stands at the tag |

Anything you commit after the tag is not part of this deliverable, even if it is on your main branch.

## Before the deadline

1. **Fill in the [class sheet](https://docs.google.com/spreadsheets/d/1iy5ryZ4w0Hk_DC-taq4zpf2zPQrsz0NaER8peg6MzVA/edit?usp=sharing):** your name, your surname and the link to your project, such as `https://github.com/your-username/your-project`. Link to the project, not to your profile.
2. **Invite `glassworks` to your project.** In your repository's settings on GitHub, go to **Collaborators** and add `glassworks`. Without this, your project cannot be read and you will get 0.
3. **Check your report** against the [list at the end of the report page](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#before-you-finish).
4. **Commit, push and create the tag** with the commands below.

## Git tags: a reference

A tag is a name attached to one commit. Unlike a branch, it does not move when you add commits.

### Create a tag

Commit and push your work first, because a tag marks a commit that already exists.

```bash
git tag m0            # local: tag your current commit
git push origin m0    # remote: send the tag to GitHub
```

### Check a tag

```bash
git tag                       # local: list your tags
git ls-remote --tags origin   # remote: list the tags on GitHub
```

### Remove a tag

```bash
git tag -d m0                 # local: delete the tag
git push origin --delete m0   # remote: delete the tag on GitHub
```

### Move a tag

If you change your report after tagging it, the tag still points to the old commit. Before the deadline, you can remove the tag and create it again on your latest commit:

```bash
git tag -d m0
git push origin --delete m0
git tag m0
git push origin m0
```

## How you are evaluated

Your report is evaluated in two passes:

1. **Automated first pass.** A script reads the class sheet, gets your repository at the tag `m0` and checks that your report is there. It then uses Claude to evaluate your discovery report.
2. **Teacher's second pass.** The teacher validates the conclusions of the first pass.

Your guide is the [discovery report page](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report). If the script cannot find your project, the tag or the file, there is nothing to evaluate.

---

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

---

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

---

> **Section:** MILESTONE 1 | **Page 9/22:** Reference files | **URL:** https://learn.glassworks.tech/raytracer/project-setup/reference-files

# Reference files

> **[TIP: TL;DR]**
> This is a complete setup that works: the result of steps 2 to 6 of the [step by step](https://learn.glassworks.tech/raytracer/project-setup/step-by-step), from our own run. Use it to compare with your project, or to get unstuck. We built it and ran its tests in the dev container, on both ARM and x86-64.

Copying these files gets you a working project, but not an understanding of it. You still need to be able to explain every choice, and the ADRs have to give your own reasons.

To use them, create each file at the path in its title, from the root of your project. Then open the project in its dev container and run:

```bash
make run
make test
```

You should see:

```text
Hello, World!
```

```text
100% tests passed, 0 tests failed out of 2
```

## The dev container

Open the project in the container after adding these. See [step 2](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-2-send-your-first-request).

```dockerfile (.devcontainer/Dockerfile)
FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04

RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
    && apt-get install -y --no-install-recommends \
        cmake clang clangd clang-format gdb git \
    && rm -rf /var/lib/apt/lists/*
```

```json (.devcontainer/devcontainer.json)
{
  "name": "Raytracer (C++)",
  "build": { "dockerfile": "Dockerfile" },
  "postCreateCommand": "cmake --preset unix-debug",
  "customizations": {
    "vscode": {
      "extensions": [
        "ms-vscode.cmake-tools",
        "llvm-vs-code-extensions.vscode-clangd",
        "vadimcn.vscode-lldb"
      ],
      "settings": {
        "cmake.useCMakePresets": "always"
      }
    }
  }
}
```

## The build

```cmake (CMakeLists.txt)
cmake_minimum_required(VERSION 3.25)
project(raytracer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for clangd / IDE tooling

# Warnings: one place, applied to our own targets only.
add_library(raytracer_warnings INTERFACE)
if(MSVC)
  target_compile_options(raytracer_warnings INTERFACE /W4)
else()
  target_compile_options(raytracer_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

# All real code lives in a library so that tests and the app share it.
add_library(raytracer_core src/greeting.cpp)
target_include_directories(raytracer_core PUBLIC src)
target_link_libraries(raytracer_core PRIVATE raytracer_warnings)

add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_core raytracer_warnings)

# `run` target: builds the app if needed, then runs it (see the *-run build presets).
add_custom_target(run COMMAND raytracer DEPENDS raytracer USES_TERMINAL)

# Tests
option(RAYTRACER_BUILD_TESTS "Build the unit tests" ON)
if(RAYTRACER_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
```

```json (CMakePresets.json)
{
  "version": 6,
  "cmakeMinimumRequired": { "major": 3, "minor": 25, "patch": 0 },
  "configurePresets": [
    {
      "name": "base",
      "hidden": true,
      "binaryDir": "${sourceDir}/build/${presetName}"
    },
    {
      "name": "unix-debug",
      "displayName": "Linux/macOS Debug",
      "inherits": "base",
      "generator": "Unix Makefiles",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Debug" },
      "condition": { "type": "inList", "string": "${hostSystemName}", "list": ["Linux", "Darwin"] }
    },
    {
      "name": "unix-release",
      "displayName": "Linux/macOS Release",
      "inherits": "base",
      "generator": "Unix Makefiles",
      "cacheVariables": { "CMAKE_BUILD_TYPE": "Release" },
      "condition": { "type": "inList", "string": "${hostSystemName}", "list": ["Linux", "Darwin"] }
    },
    {
      "name": "windows",
      "displayName": "Windows (Visual Studio)",
      "inherits": "base",
      "generator": "Visual Studio 17 2022",
      "condition": { "type": "equals", "lhs": "${hostSystemName}", "rhs": "Windows" }
    }
  ],
  "buildPresets": [
    { "name": "unix-debug", "configurePreset": "unix-debug" },
    { "name": "unix-release", "configurePreset": "unix-release" },
    { "name": "windows-debug", "configurePreset": "windows", "configuration": "Debug" },
    { "name": "windows-release", "configurePreset": "windows", "configuration": "Release" },
    { "name": "unix-debug-run", "configurePreset": "unix-debug", "targets": ["run"] },
    { "name": "unix-debug-clean", "configurePreset": "unix-debug", "targets": ["clean"] },
    { "name": "windows-debug-run", "configurePreset": "windows", "configuration": "Debug", "targets": ["run"] },
    { "name": "windows-debug-clean", "configurePreset": "windows", "configuration": "Debug", "targets": ["clean"] }
  ],
  "testPresets": [
    { "name": "unix-debug", "configurePreset": "unix-debug", "output": { "outputOnFailure": true } },
    { "name": "unix-release", "configurePreset": "unix-release", "output": { "outputOnFailure": true } },
    { "name": "windows-debug", "configurePreset": "windows", "configuration": "Debug", "output": { "outputOnFailure": true } },
    { "name": "windows-release", "configurePreset": "windows", "configuration": "Release", "output": { "outputOnFailure": true } }
  ],
  "workflowPresets": [
    {
      "name": "unix-debug",
      "displayName": "Configure, build and test (Linux/macOS Debug)",
      "steps": [
        { "type": "configure", "name": "unix-debug" },
        { "type": "build", "name": "unix-debug" },
        { "type": "test", "name": "unix-debug" }
      ]
    },
    {
      "name": "windows-debug",
      "displayName": "Configure, build and test (Windows Debug)",
      "steps": [
        { "type": "configure", "name": "windows" },
        { "type": "build", "name": "windows-debug" },
        { "type": "test", "name": "windows-debug" }
      ]
    }
  ]
}
```

## The short commands

The commands must be indented with a tab, not spaces.

```makefile (Makefile)
# Shortcuts for Linux, macOS and the dev container. See docs/adr/0004.
# On Windows, use the presets directly (see README).
PRESET ?= unix-debug

.PHONY: build run test clean

build:
	cmake --preset $(PRESET)
	cmake --build --preset $(PRESET)

run: build
	./build/$(PRESET)/raytracer

test: build
	ctest --preset $(PRESET)

clean:
	rm -rf build/$(PRESET)
```

## The program

Almost all the code goes in a library, `raytracer_core`, and `main.cpp` stays tiny. The tests can then exercise the same code that the program runs.

```cpp (src/greeting.h)
#pragma once

#include <string>

// Returns a greeting for the given name, e.g. "Hello, World!".
std::string greeting(const std::string& name = "World");
```

```cpp (src/greeting.cpp)
#include "greeting.h"

std::string greeting(const std::string& name) {
    return "Hello, " + name + "!";
}
```

```cpp (src/main.cpp)
#include <iostream>

#include "greeting.h"

int main() {
    std::cout << greeting() << '\n';
    return 0;
}
```

## The tests

When you write a new test file, add it to the `add_executable` list.

```cmake (tests/CMakeLists.txt)
include(FetchContent)

# Catch2 is downloaded and built automatically on first configure.
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)

# Add new test files to this list as you write them.
add_executable(raytracer_tests
  test_greeting.cpp
)
target_link_libraries(raytracer_tests PRIVATE raytracer_core raytracer_warnings Catch2::Catch2WithMain)

# Registers each TEST_CASE with CTest individually.
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(raytracer_tests)
```

```cpp (tests/test_greeting.cpp)
#include <catch2/catch_test_macros.hpp>

#include "greeting.h"

TEST_CASE("greeting defaults to World", "[greeting]") {
    REQUIRE(greeting() == "Hello, World!");
}

TEST_CASE("greeting uses the given name", "[greeting]") {
    REQUIRE(greeting("Ray") == "Hello, Ray!");
}
```

## Other project files

```text (.gitignore)
build/
.cache/
compile_commands.json
.DS_Store
```

```yaml (.clang-format)
BasedOnStyle: LLVM
IndentWidth: 4
ColumnLimit: 100
```

## For AI assistants

We wrote this `AGENTS.md` before step 6, so it doesn't list the `make` commands. Yours should.

```markdown (AGENTS.md)
# AGENTS.md

## Commands

Run from the repository root.

```sh
cmake --preset unix-debug          # configure (first time only)
cmake --build --preset unix-debug  # build
./build/unix-debug/raytracer       # run
ctest --preset unix-debug          # test (build first: CTest does not compile)
```

On Windows:

```powershell
cmake --preset windows
cmake --build --preset windows-debug
.\build\windows\Debug\raytracer.exe
ctest --preset windows-debug
```

## Architecture decisions

Our architecture decisions are in `docs/adr/`. Read them before changing the build, the tools or the test setup.

- Never go against an accepted ADR. To change a decision, write a new ADR with status Proposed and ask me.
- Never set an ADR to Accepted.
```

```markdown (CLAUDE.md)
@AGENTS.md
```

## An example ADR

Here is one of ours, so you can see the expected length and tone. Yours should give your own reasons, so don't copy it.

```markdown (docs/adr/0003-catch2.md)
# 3. Use Catch2 for unit tests

## Context

The project is developed with test-driven development, so it needs a C++ unit testing framework. We want one whose tests are human readable.

We considered GoogleTest as the alternative.

## Decision

We will write unit tests with Catch2 v3, in `tests/`. CMake downloads Catch2 with `FetchContent` on the first configure, pinned to tag `v3.8.1`, and builds it automatically. The tests link `Catch2::Catch2WithMain`, so they do not need their own `main`.

## Status

Accepted

## Consequences

- Test names are plain sentences and assertions are ordinary C++ expressions, for example `TEST_CASE("greeting uses the given name", "[greeting]")` with `REQUIRE(greeting("Ray") == "Hello, Ray!")`.
- The first configure needs internet access to download Catch2 from GitHub. This also applies in the dev container, because Catch2 is not part of the image.
- Catch2 is built from source as part of the project, which adds to the first build.
- Upgrading Catch2 is a manual change to the pinned tag.
- Tests are written against Catch2's macros, so changing framework later means rewriting them.
```

## Windows without the container

We recommend the dev container on every system. If you work natively on Windows, you need Visual Studio 2022 with the "Desktop development with C++" workload, CMake 3.25 or newer and Git. `make` is not available by default, so use the presets from `CMakePresets.json`:

```powershell
cmake --workflow --preset windows-debug            # configure, build and test
cmake --build --preset windows-debug-run           # build, then run
cmake --build --preset windows-debug-clean         # clean
```

---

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

---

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

---

> **Section:** REFERENCE | **Page 12/22:** Design principles | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles

# Design principles

Principles don't tell you what to write. They give you questions to ask about code that works, so that it keeps working when it changes. You applied them in every tech lead's review, starting with the table of the Vector class.

## SOLID

Five principles of object-oriented design, gathered by Robert C. Martin. In the course, they didn't all apply at once. With one class, only S did: O, L, I and D are about how classes relate, and they arrived with the first interface, then the second shape.

**A principle that doesn't apply yet isn't failing.** Adding an interface just to tick a box would be.

### Single responsibility

A class has one reason to change.

- **In this course:** Image holds pixels and PngSaver writes PNG files. That's why `save` isn't a method of Image, although the client's words said "save yourself". Camera has two reasons to change, which the reviews parked until the loop changes.
- **In industry:** a React component that fetches its data, formats it and renders it has three reasons to change. Split it into a hook, a formatting function and a component that only displays. A back end makes the same split: a controller for HTTP, a service for the business rules and a repository for the database.

### Open/closed

Add behaviour by adding code, not by editing code that works.

- **In this course:** a new shape is a new class, and nothing else. A new image format is a new saver. The review asked which existing files a new shape would change, and m2 measured it for real: every m1 file you changed was a place where your design didn't hold.
- **In industry:** a checkout that supports Stripe, then PayPal. If PayPal is a new class behind a `PaymentProvider` interface, the checkout is open/closed. If it's `if (provider === 'paypal')` in ten places, it isn't. Plugin systems, such as VS Code's extensions or Express's middleware, are open/closed by design.

### Liskov substitution

Any implementation can stand in for another behind the same interface, with no surprises: each one keeps the same promise.

- **In this course:** every Shape returns a hit in front of the ray, with a normal of length 1. The promise is written above `hit`, and `nearestHit` only works because every shape keeps it. Before that, the review wrote down ImageSaver's promise, so that the author of a second saver would read it.
- **In industry:** a fake repository used in tests must behave like the real one, including when a record is missing. If it returns `null` where the real one throws, the tests pass and production fails. A class that implements an interface and throws "not implemented" breaks the principle too.

### Interface segregation

Don't force anyone to depend on what they don't use.

- **In this course:** ImageSaver has one method, `save`, and Shape has one, `hit`. "A sphere shouldn't have to implement what only meshes need."
- **In industry:** a React component that takes a whole `user` object when it only shows `user.name` depends on fields it never reads, and every test of it has to build a whole user. Pass the name. A mobile app's `AnalyticsService` with forty methods, of which each screen uses two, is the same smell: split it.

### Dependency inversion

High-level code depends on abstractions, not on details. The concrete choices are made in one place.

- **In this course:** `trace` and Camera know a Scene, and the Scene knows "a Shape". Only `main` names Sphere and Plane, as it's the only one to name PngSaver. CMake even keeps LodePNG `PRIVATE`, so that the build enforces it.
- **In industry:** dependency injection, in NestJS, Angular, Spring, or Hilt on Android. A service asks for an `EmailSender`, and the application's start-up decides whether it's a real email provider in production or a fake in the tests. See [composition root](https://learn.glassworks.tech/raytracer/engineering-glossary/design-patterns#composition-root).

## DRY

Don't repeat yourself: each piece of knowledge lives in one place. **DRY is about knowledge, not similar lines.**

- **In this course:** the tolerance and `requireVectorsEqual` in the review of Vector, then shared by every test. The layout of Image's pixels, in one `index`. And the other way round: `+` and `-` look alike and stay apart, and Colour isn't a Vector, because the same three numbers hold different knowledge. DRY applies to prompts too: the rules you repeated went into `AGENTS.md`.
- **In industry:** one validation schema shared by the front end and the back end, rather than the same rules written twice, and design tokens for a brand's colours. The trap is the other way: merging two functions that look alike but change for different reasons, such as the price in the basket and the price on the invoice, ties them together by accident.

## Clean Code

Code that someone else can read and change: names that say what they mean, in the client's words, small functions that do one thing, comments only for what the code can't say, no dead code, and tests that read like a specification. The name comes from Robert C. Martin's book.

- **In this course:** the five points, checked at every review: the number called `t`, as in the maths, comments that repeated the code, then the unused `greeting`, deleted because there's no dead code, and comments in the tests that would age.
- **In industry:** most code review comments. Linters and formatters, such as ESLint and Prettier, catch the mechanical part. Reviewers catch the rest: a function called `handleData`, a block of commented-out code that nobody dares delete.

## YAGNI

"You aren't gonna need it": nothing goes in until the code needs it. An abstraction is worth its cost when you can name its second implementation.

- **In this course:** "Nothing goes in until the code needs it": Ray got `at(t)` when a test needed a point on the ray. Vector has no interface, and ImageSaver has one, because a second format, EXR, has a name. Namespaces and an `include/` folder were left out, with when they'd be worth it.
- **In industry:** the plugin system built "in case" for a feature with one provider, or a dozen microservices for an app with fifty users. The usual advice in a review: build it when the second case arrives, and write down what would make it worth it.

## Acyclic dependencies

The arrows between modules go one way. With a loop, neither side can be built, tested or reused without the other. Another principle from Robert C. Martin.

- **In this course:** Colour got a folder of its own, so that `geometry/` and `render/` didn't point at each other. Image did the same, in `image/`, and `output/` points to it, never back.
- **In industry:** in a monorepo managed with Nx or Turborepo, packages can't depend on each other in a circle, and ESLint's `import/no-cycle` rule finds loops inside one app. A layered architecture follows the same rule: the interface calls the services, the services call the data layer, and never the other way.

---

> **Section:** REFERENCE | **Page 13/22:** Object-oriented design | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/object-oriented-design

# Object-oriented design

Object-oriented programming puts data together with the operations that belong to it. Design is deciding which objects there are, what each one knows, and who asks whom. In the course, those decisions came from the domain model, and the code followed it.

## From a domain model to classes

Each box of the domain model becomes a class. What it knows becomes its fields, and what you can ask it becomes its methods, but only once the code needs them.

- **In this course:** what each class holds, and does, to colour one pixel. Then the model changed with the code: "save yourself" became "a saver saves it".
- **In industry:** the diagram of a web app's data becomes its database tables, its API's types and its front end's models. When one changes, the others have to follow, so teams keep them close together.

## Encapsulation

An object hides how it does its job. Code outside can only use what it offers, so the inside can change without breaking anything.

- **In this course:** Image could store its pixels row by row or column by column, and no test would notice. When the sphere's colour moved into a material, nobody outside the sphere could tell.
- **In industry:** a REST API that hides its database, so that the back end can change its tables without breaking the mobile app. In JavaScript, a module that exports functions but not its state, and a class's `#private` fields.

## Immutability and value objects

An immutable object can't change once it's built, like a number: 5 + 2 gives 7, and 5 is still 5. An object defined only by its values, such as a vector or an amount of money, is called a value object.

- **In this course:** Vector, with private fields, no setters and `const` methods. You can share one without worrying about who might change it. `normalised()`, rather than `normalise()`, says that you get a new one.
- **In industry:** React's state. You never change it in place: `setItems([...items, newItem])` makes the page update, and `items.push(newItem)` doesn't. Dates and amounts of money are value objects in most well-designed code, such as Java's `LocalDate`. Kotlin's `val` and Swift's `let` make immutability the default.

## Composition over inheritance

Inheritance says that one class *is a* kind of another. Composition says that an object *has* another one, and hands it part of its job. "Favour object composition over class inheritance" is a rule from *Design Patterns*, 1994.

- **In this course:** a sphere has a material. With inheritance, every shape times every material would be a class of its own: shapes × materials. With composition, it's shapes + materials. A Ray, made of two Vectors, was composition from the start. Your ADR "a shape has a material" records the choice.
- **In industry:** React gave up class hierarchies for composition: a component takes others as `children` or props, and hooks share behaviour. Go has no inheritance at all. Game engines such as Unity build every object from components.

## Delegation

An object hands part of its job to an object it holds, rather than doing it itself.

- **In this course:** `trace` asks the shape where it was hit, and the material how the surface takes the light. It computes no light itself.
- **In industry:** iOS's delegates, such as a table view that asks its delegate what to do when a row is tapped. A back-end service that hands the database work to a repository.

## Interfaces

An interface is the shape that several classes share: the methods they all offer, without their code. Code that uses it needs "a saver", not which one. C++ has no `interface` keyword: an abstract class, with only pure virtual methods, does the job.

- **In this course:** ImageSaver, with PngSaver behind it. Then Shape, with Sphere and Plane. And a rule for when to add one: [when you can name the second implementation](https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles#yagni).
- **In industry:** TypeScript and Java interfaces, Swift protocols, Kotlin interfaces. `interface PaymentProvider { charge(amount: Money): Promise<Receipt> }` is ImageSaver with another job.

## Polymorphism

One call, and the object decides which code runs.

- **In this course:** `shape->hit(ray)` runs the sphere's maths or the plane's, decided while the program runs, through C++'s `virtual`. The code that draws the picture only knows "a shape".
- **In industry:** a notification feed with likes, comments and new followers. Each kind of item renders itself, and the list never asks which kind it holds. In SwiftUI or Flutter, every view answers the same question, "what do you look like?", in its own way.

## Contracts

The promise that every implementation of an interface keeps: what it returns, in which cases, and what it never does. Part of it is in the types. The rest goes in a comment, where the next implementer will read it.

- **In this course:** ImageSaver's promise, written in a comment because C++ can't say "throws" in the code. Then Shape's, which came with the interface: t > 0, and a normal of length 1. And `shade`, which needs unit vectors, and says so. See [Liskov substitution](https://learn.glassworks.tech/raytracer/engineering-glossary/design-principles#liskov-substitution).
- **In industry:** an OpenAPI specification is the contract between a back end and its clients. A function's documentation comment says when it throws, and what it returns for an empty list.

## Class or struct

A class protects a rule that ties its values together, such as a Vector that never changes. A struct holds values with no rule between them, in public fields. That's the C++ Core Guidelines' advice.

- **In this course:** Hit, a struct of four values: t, the point, the normal and the material.
- **In industry:** data transfer objects, the plain request and response types of an API, next to domain classes that protect a rule, such as an `EmailAddress` that can only be built from a valid address.

---

> **Section:** REFERENCE | **Page 14/22:** Design patterns | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/design-patterns

# Design patterns

A design pattern is a name for a solution to a problem that keeps coming back. Most of the names come from *Design Patterns*, 1994, by Erich Gamma, Richard Helm, Ralph Johnson and John Vlissides, known as the Gang of Four. The name matters as much as the solution: "put it behind an adapter" is a whole design in four words, for anyone who knows it. [Refactoring.guru](https://refactoring.guru/design-patterns) describes each one, with examples in several languages.

The coordinator and its workers are a pattern too, from distributed systems: see [Distributed systems](https://learn.glassworks.tech/raytracer/engineering-glossary/distributed-systems#coordinator-and-workers).

## Adapter

One class wraps a library. On the outside, it speaks your language. On the inside, it speaks the library's.

- **In this course:** PngSaver is the only class that calls LodePNG. Outside, it takes an Image and a path, and throws an exception when it fails. Inside, it turns colours from 0 to 1 into bytes, and LodePNG's error numbers into exceptions.
- **In industry:** wrapping a third-party SDK, for payments, analytics or maps, in a module of your own, so that the rest of the app speaks your types and changing vendor touches one file. Mobile teams do this with any SDK they don't trust to stay.

## Strategy

Interchangeable ways of doing one job, behind one interface. The code that uses them doesn't know which one it has.

- **In this course:** ImageSaver: PngSaver today, an EXR saver tomorrow, and nothing else changes.
- **In industry:** Passport.js, the Node.js authentication library, calls its login methods "strategies": Google, GitHub, a password, each one behind the same interface. A comparison function passed to `array.sort`, or a pricing rule chosen per customer, is the same pattern.

## Composite

A group of objects that is itself one of those objects, so that code can treat one and many the same way.

- **In this course:** a question in the shading session: could the Scene itself be a Shape? It answers the same question, "what does this ray hit first?". Then a real case: a model made of many triangles. Is it one shape, or many?
- **In industry:** the React component tree, and the DOM: a component made of components is still a component. A file system, where a folder holds files and folders. On iOS and Android, a view holds other views.

## Composition root

The one place where the concrete choices are made: which shapes, which saver, which library. Everything else depends on interfaces. The name comes from Mark Seemann's work on dependency injection.

- **In this course:** `main`. It's the only code that creates a PngSaver, and the only one that names Sphere and Plane: "`main` is where the concrete choices are made".
- **In industry:** the start-up module of a NestJS or Spring application, or the dependency injection modules of an Android app with Hilt: the one place that says "in production, payments go through this provider; in the tests, through a fake".

---

> **Section:** REFERENCE | **Page 15/22:** Lessons from C++ | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/lessons-from-cpp

# Lessons from C++

C++ makes you do by hand much of what other languages do for you. That's why it teaches: each idea below exists in the languages you'll use at work, where it's easier to miss.

## Interface and implementation

C++ splits a class into a header, which says what it can do, and a cpp file, which says how. Code that uses the class only needs the header.

- **In this course:** the header and the cpp file of Vector: "the header is the interface", and other code depends on that promise, not on the code behind it.
- **In industry:** TypeScript's `.d.ts` files describe a library without its code. A package's public API and its internals. A team that publishes its API's contract before it writes the back end, so that the front end can start.

## Compiler and linker

Building a program goes through stages, and each one complains about something else. The compiler asks "does this make sense?". The linker asks "where is the code?". A failing test says "the code runs, and the answer is wrong".

- **In this course:** three kinds of red, and the habit of predicting which one comes next. With the sun came the kind most failing tests are: the code is there, and the answer is wrong.
- **In industry:** every toolchain has stages. In a web project: TypeScript's type checker, then the bundler's "module not found", then the test runner. On Android, a Gradle build error is not a crash at run time. Reading which stage complains is half of debugging.

## References and const

`const Vector& other` is the caller's own object, not a copy, and read-only. A `const` method promises not to change its object, and the compiler holds you to it.

- **In this course:** the `&` and the two `const`s of `add`, and two kinds of `const`: one on the object, one on the variable.
- **In industry:** JavaScript always passes objects by reference, so a function can change yours behind your back. TypeScript's `Readonly<T>` and `readonly` arrays are a `const&` that only the type checker sees. Swift and Kotlin separate `let` and `val` from `var` for the same reason.

## Ownership

In C++, every object has an owner, which destroys it. A `std::unique_ptr` is the only owner of its object, and `std::move` hands it over.

- **In this course:** the Scene owns its shapes, and `add` moves each one into its list.
- **In industry:** a garbage collector frees memory, and nothing else. A React `useEffect` that subscribes to something must return a clean-up function, or the subscription leaks. A database connection must go back to its pool. Rust builds ownership into its type system. In Swift, two objects that hold each other are never freed, which is why delegates are `weak`.

## Optional values

A type that holds a value, or nothing, and makes you check which before you use it.

- **In this course:** `std::optional<Hit>`: a hit, or no hit. Why not a `bool`, or −1? A bool says nothing about where, and nothing forces the caller to check a −1.
- **In industry:** TypeScript's `Hit | undefined` with strict null checks, Kotlin's and Swift's `Hit?`, Rust's `Option`. The "nothing" is part of the type, so the compiler makes you handle it. It's the end of −1 and `null` meaning "not found".

## Comparing decimal numbers

A `double` is stored in binary, and 0.6 has no exact binary form. **Never compare doubles with `==`:** compare them within a tolerance.

- **In this course:** `normalised()`, and a surprise: 0.60000000000000009 isn't 0.59999999999999998. The code was right, and the comparison was wrong.
- **In industry:** in JavaScript, `0.1 + 0.2 === 0.3` is false. Test runners compare with a tolerance, such as Jest's `toBeCloseTo`. And money is never a float: payment APIs such as Stripe's count in cents, as whole numbers.

## Integer division

In C++, an int divided by an int is an int: `5 / 2` is 2.

- **In this course:** break it, twice: `width / 2` lost half a pixel, and only a test image of odd width caught it.
- **In industry:** Java, Kotlin, Swift, C# and SQL do the same. In PostgreSQL, `SELECT 5 / 2` gives 2. It bites in pagination: 41 items, 20 per page, make 3 pages, not 2.

## Operators, and least surprise

C++ lets a class decide what `+` means. Use an operator only when everyone already reads it the same way. Otherwise, use a name.

- **In this course:** `O + t * D`, written like the maths. But the dot product is a method, because `*` already means scale.
- **In industry:** Kotlin and Swift allow operators too, and their style guides give the same advice. The general rule, the principle of least astonishment, applies to any API: a function called `getUser` that also writes to the database surprises everyone.

## Implicit conversions

A conversion the compiler makes without being asked, which can let one kind of value pass for another.

- **In this course:** `explicit` stops a Colour from passing for a Material. And Colour and Vector are two classes, so the compiler stops anyone adding a colour to a position.
- **In industry:** JavaScript's `==` converts silently, so `'' == 0` is true, and linters ask for `===`. In TypeScript, "branded" types stop a `UserId` from being passed where an `OrderId` is expected, although both are strings.

---

> **Section:** REFERENCE | **Page 16/22:** Testing and refactoring | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring

# Testing and refactoring

A test is only worth what it can catch. Most of the course's testing habits answer one question: how do you know that a green test proves something?

## Test-driven development

Write a test that fails, then the least code that makes it pass, then clean up while the tests stay green: **Red, Green, Refactor.** It's Kent Beck's method. It needs to know what you want: when you don't, [run a spike](https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements#spike) first.

- **In this course:** the Vector class, test by test, and every class after it. With an AI doing the typing, the test first matters even more: it says what you want before the code exists.
- **In industry:** the same loop with Jest, Vitest, JUnit or XCTest. Teams that don't practise TDD all the time still fix bugs this way: first a test that reproduces the bug, red, then the fix, green.

## See it fail

A test you have never seen fail proves nothing. Make it fail first, and for the right reason: a wrong value, not missing code.

- **In this course:** fail for the right reason, with an `add` that returns (0, 0, 0) on purpose. After the spike, where the tests came after the code, each one was seen failing by breaking the code by hand.
- **In industry:** a test file that the runner never picks up because it's misnamed, an `it.only` left behind, an `async` test that never waits for its assertion. All green, all useless. Seeing red once is the cheapest protection there is.

## Expected values come from the specification

The expected value in a test comes from what the code should do, never from running the code. In the course, the specification was the maths, worked out by hand.

- **In this course:** "the expected values come from the maths, never from running the code". The rule went into `AGENTS.md`, so that an AI asks before it changes an expected value.
- **In industry:** snapshot tests accepted with `jest -u` without being read record today's bugs as tomorrow's expected output. The acceptance criteria in a ticket, written before the code, are a feature's maths.

## Break it on purpose

Change the code by hand, in a small way, and check that a test fails. If none does, the hole is in your tests. Done by a tool, it's called mutation testing.

- **In this course:** z replaced by 0, still green, because every z in the test was 0. Then a break at almost every step, and on the reference pages, a table of changes and the tests that catch them.
- **In industry:** Stryker for JavaScript and TypeScript, PIT for Java, and mutmut for Python do this automatically. They change your code in hundreds of small ways, and list every change that no test noticed.

## Choose test values that catch mistakes

Round, symmetric examples hide bugs. Choose values where a likely mistake would give a different answer.

- **In this course:** a z that isn't 0. Only the off-centre sphere caught the missing square on the radius. Odd image sizes caught `5 / 2`. And shapes in both orders caught a scene that kept the first hit instead of the nearest.
- **In industry:** boundary values. A pagination test with 0, 1, 20 and 21 items when a page holds 20. A date test across a change to summer time. A form tested with the name "Zoë O'Brien", rather than "Test".

## Characterisation tests

Tests that record what code does today, rather than what it should do. The name is Michael Feathers'. They pin down existing code before you change it, and its bugs with it.

- **In this course:** tests after the code, after the spike. Asked to "write tests for Sphere", an AI describes the code, including the sphere behind the eye. So the expected values still came from the maths.
- **In industry:** before refactoring an old endpoint, record what it returns today for a set of requests, then refactor until the recordings match. It's also called golden master or approval testing, and it's how many internship tasks in an old codebase start.

## Tests as a specification

A test's name and its numbers tell the next developer what the code must do. Test names are documentation, and they go stale like any other.

- **In this course:** test names that still said `add` were renamed, and the reviews kept the numbers written out in each test, because "numbers in plain sight read like a specification".
- **In industry:** `it('refuses an expired coupon')` tells the next developer a business rule. `it('works')` tells them nothing. Many teams review test names as carefully as the code.

## Test helpers

A function shared by the tests, so that knowledge such as "how to compare two vectors" lives in one place. A balance: DRY, against tests you can read at a glance.

- **In this course:** `requireVectorsEqual`, extracted in the review of Vector, then moved where every test could use it. The AI argued that clarity matters more than DRY in tests: a fair position, and the call was yours.
- **In industry:** custom matchers, such as a Jest `toEqualMoney`, and test data factories that build a valid user in one line, so that every test doesn't repeat a dozen fields.

## A test that compares the code with itself

If the expected value is computed by the code under test, the test can't fail. **A test that compares the code with itself proves nothing.**

- **In this course:** Colour's own test doesn't use `requireColoursEqual`. If the constructor mixed up r and g, both sides would be wrong the same way, and the test would pass.
- **In industry:** a test that mocks the very function it's testing, or that builds its expected value by calling the code it checks. Reviewers look for both.

## Every branch earns a test

Each side of every `if` needs a test that would fail without it. Code written without a failing test first is where untested branches hide.

- **In this course:** the branch of `Sphere::hit` for a ray that starts inside the sphere had no test, and every test passed without it. The fix added one, then deleted the branch by hand to watch it fail.
- **In industry:** coverage reports in CI, from tools such as Istanbul, behind Jest's `--coverage`. Branch coverage counts both sides of every `if`, which line coverage doesn't. It's a number to read, not a target: covered code can still be badly tested.

## Refactoring

Changing the structure of code without changing what it does. The tests stay green, and no expected value changes.

- **In this course:** `add` replaced by `+`, with no number in the tests changed. Then moving files into folders, which is a refactor too, and every review's fixes.
- **In industry:** your editor's rename and extract-function commands. Martin Fowler's book *Refactoring* lists them by name. Kent Beck's advice, "make the change easy, then make the easy change", is how a feature in an old codebase often starts: a pull request that refactors, then the one that adds the feature.

## Introduce Parameter Object

A refactoring from Fowler's catalogue: values that always travel together become one object.

- **In this course:** the sphere and the sun's direction became a Scene.
- **In industry:** `createUser(name, email, age, role, team)` becomes `createUser(newUser)`, with a `NewUser` type. React's props are parameter objects.

## Acceptance criteria and conformance tests

When a result is right, written down before anyone checks it: the criteria, and the test cases that prove an implementation meets them. A conformance suite is a set of such tests that every implementation must pass.

- **In this course:** in week 2, every result is compared with a reference image, with the criteria the class writes in part 07 of the RFC, and on evaluation day, the reference is the median of all the renders.
- **In industry:** visual regression testing compares screenshots of a web page with a reference, within a tolerance: Playwright's `toHaveScreenshot`, Percy, Chromatic. And web browsers stay compatible because they all run one shared conformance suite, the web-platform-tests, against the same specifications.

---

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

---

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

---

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

---

> **Section:** REFERENCE | **Page 20/22:** Open source and specifications | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications

# Open source and specifications

Open source is a way of working between people who may never meet: everything goes through the repository, in writing. In week 2, the class worked that way twice: each group on one project, and everyone on one RFC.

## Preparing a project for contributors

What an outside contributor needs to build the project, run the tests and submit a change: a licence, a contribution guide, a code of conduct, templates for issues and pull requests, and CI.

- **In this course:** [prepare for open source](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-7-prepare-for-open-source), with the AI listing what's missing first, and changing nothing until you agreed. Then [the real test](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-8-check-the-whole-setup): a classmate builds your project with only your README.
- **In industry:** the files GitHub lists in a repository's community profile. Many companies apply the same rules to internal projects, so that other teams can contribute, which they call inner source.

## Licences

A licence says what others may do with your code, and what they must do in return. Permissive licences, such as MIT or zlib, ask little. Copyleft licences, such as the GPL, ask that derived work be shared under the same terms.

- **In this course:** [the licence is your decision](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-7-prepare-for-open-source), thinking of the client and its partner studios. And every library's licence was a criterion of its comparison.
- **In industry:** every `npm install` brings licences with it. Companies check them, with dependency review tools, because some licences set conditions on any product that ships the code.

## Protected branches and pull requests

No one pushes to `main` directly. Every change is a pull request, reviewed by someone else before it's merged.

- **In this course:** in week 2, the owner of your group's project protects `main`, and the RFC merges a change only with approvals from two other groups. A pull request has one topic, with what it changes, why, and what else you considered.
- **In industry:** branch protection is the default in companies: no direct push, at least one approval, and CI green before the merge.

## Reviews

A review says what's wrong or missing, and why, or proposes something better. "LGTM" and "+1" add nothing.

- **In this course:** what counts for your mark: a review that finds a problem or proposes better, especially when the text changes because of it, and reviews of other groups' proposals, not only your own group's.
- **In industry:** a team's review culture shows in its comments. Good ones point at a line, ask a question, or propose a change. A quick approval of a large change is a rubber stamp, and everyone knows it.

## Issues

A question or an idea, written down where everyone can find it: the options you see, and what each one costs.

- **In this course:** step 1 of how the RFC decides, with a label for its part.
- **In industry:** bug reports, feature requests and tickets. An issue that lays out the options and their costs gets decided. "It doesn't work" waits.

## Maintainers and editors

The people who merge, and tag the versions. Their approval says that the process was followed, not that they agree.

- **In this course:** the RFC's editors, one per group.
- **In industry:** the maintainers of an open-source project, and code owners in a company: GitHub's `CODEOWNERS` file names who must approve a change to which files.

## Specifications and interoperability

A written agreement, precise enough that two teams who never talk can build parts that fit together.

- **In this course:** why an RFC: any group's worker has to work for any group's controller, and nobody has time to read everyone's code.
- **In industry:** a front-end team and a back-end team that agree on an API's contract first, in OpenAPI for example, can build at the same time and meet in the middle. Email works between every provider because they all follow the same RFCs.

## RFCs and design docs

A proposal, in writing, reviewed and decided before it's built. An ADR records one decision, in one project. An RFC holds many decisions, for many projects.

- **In this course:** from RFC 1, in 1969, to HTTP/3, then the class's own, in its repository, in eight parts.
- **In industry:** React's RFCs, JavaScript's proposals to TC39, Rust's RFCs and Python's PEPs, and design docs at Google and other companies. At an internship, a large change often starts with a short design doc that the team reviews.

## MUST, SHOULD and MAY

The words of [RFC 2119](https://www.rfc-editor.org/rfc/rfc2119), in capitals, that separate what a specification requires from what is merely a good idea.

- **In this course:** MUST, SHOULD and MAY in the RFC: not doing a MUST is a bug, and a MAY is your choice, which others must cope with.
- **In industry:** the specifications you'll read at work, such as HTTP, OAuth or JSON Web Tokens, are written this way. "The server MUST NOT send content in the response" to a HEAD request is a rule every web server follows.

## Rough consensus

Deciding without a vote: once every strong objection has been heard and answered, the group goes ahead. The IETF's motto is "rough consensus and running code", and it finds out with a hum.

- **In this course:** the meeting: two minutes for each side, then a hum, and the decision written in the issue at once.
- **In industry:** "disagree and commit", at Amazon and elsewhere: once the objections have been heard, the team commits to the decision, including those who preferred another.

## Versions, errata and freezes

A version number says what can change. After a release, only errata: fixes that don't make a working implementation wrong. A freeze stops changes altogether.

- **In this course:** the RFC's dates: a draft, version 1.0, then errata only, then final.
- **In industry:** semantic versioning, where a patch version fixes without breaking and a major version may break. A feature freeze before a release, and an API's `/v1/` that stays stable while `/v2/` is built.

## Credit for shared work

A commit records one author. A `Co-authored-by:` line at the end of its message gives credit to the others.

- **In this course:** pair work on the RFC counts for both of you only with that line.
- **In industry:** GitHub shows a co-authored commit on each co-author's profile, and pairs who program together use the line every day.

## Written, or it didn't happen

A contribution counts when it's in the repository. What was said aloud and never written down is lost.

- **In this course:** your RFC mark is only what you wrote in its repository, and what was decided at the meeting is written in the issue at once.
- **In industry:** decisions made in a meeting or in a chat are forgotten within weeks, so teams write them in the ticket, the pull request or an ADR. In open source, only what's in the repository exists.

---

> **Section:** REFERENCE | **Page 21/22:** Distributed systems | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/distributed-systems

# Distributed systems

A distributed system is one where the work runs on several machines, and any of them can fail without warning. In week 2, the class's laptops became a render farm. These entries name the ideas behind it. What each group does about them is for the class to decide, in the RFC.

## Coordinator and workers

One coordinator cuts a job into pieces, hands them out to workers, and puts the results together. Workers only know how to do one piece. It's also called controller and workers, or master and workers.

- **In this course:** a worker and a controller in your group's ray tracer, and the client's ten requirements. MapReduce, from Google, is the classic description.
- **In industry:** job queues in web back ends. The web server puts a job in a queue, such as "resize this photo" or "send this email", and workers take jobs from it: BullMQ for Node.js, Sidekiq for Ruby, Celery for Python. CI services work the same way, with runners that pick up jobs.

## Splitting the work

Cutting a job into pieces that need nothing from each other. The more independent the pieces, the better the work shares out.

- **In this course:** an image cut into tiles. Each pixel's colour depends only on the scene, so any worker can render any tile.
- **In industry:** a test suite split into shards that run in parallel, such as Playwright's `--shard=1/4`. A video platform that encodes each chunk of a video separately. A thumbnail job per image.

## Heartbeats and timeouts

A crash closes the connection, and the other side can hear it. A frozen machine or a cut network says nothing at all: **only a clock can tell silence from slowness.** So the side that waits needs a timeout, and often a regular "I'm alive" from the other side, called a heartbeat.

- **In this course:** what can go wrong, and the figure of a lost tile, with a worker that says it's alive twice, then goes quiet.
- **In industry:** WebSocket ping and pong frames, Kubernetes liveness probes and load balancers' health checks all ask "are you still there?" on a clock. A network call without a timeout, in a mobile app on a bad connection, can leave a spinner turning for minutes.

## Reassigning lost work

When a worker disappears, its work goes to another one. The job finishes, as long as one worker is left.

- **In this course:** the client's requirement: no tile is lost, and the work of a worker that disappears goes to another within 30 seconds.
- **In industry:** Amazon SQS hides a message while a worker processes it. If the worker doesn't confirm in time, the message becomes visible again, and another worker takes it: a lost tile, given to someone else.

## Late and duplicate results

A worker that was slow, not dead, can send its result after its work was given to someone else. The same result can then arrive twice. An operation that gives the same outcome however many times it's applied is called idempotent.

- **In this course:** the frozen worker that wakes up and sends its tile anyway. What the controller does with it is for the RFC.
- **In industry:** queues such as SQS deliver messages "at least once", and webhooks are sent again when they fail, so the same message can arrive twice. Payment APIs such as Stripe's accept an idempotency key, so that a request sent again doesn't charge the customer twice.

## Backup tasks

Near the end of a job, the last pieces of work are given to a second worker as well, and the first result wins. One slow machine then can't hold up everyone.

- **In this course:** section 3.6 of the MapReduce paper, and the RFC's example of a MAY: a controller MAY give the last tasks of a render to two workers.
- **In industry:** Hadoop and Spark call it speculative execution. Google's "hedged requests" send the same request to two servers, and keep the faster answer.

## The fallacies of distributed computing

Eight things everyone assumes, and the network doesn't promise: that it's reliable, that latency is zero, that bandwidth is infinite, that it's secure, that the topology doesn't change, that there's one administrator, that transport costs nothing, and that the network is the same everywhere.

- **In this course:** a reading for week 2, before your controller's laptop has to accept connections from the whole room.
- **In industry:** a mobile app in a train tunnel breaks most of them at once. Offline modes, retries and loading states are the answers, and every app needs them.

## Fault tolerance

A system that keeps working, perhaps more slowly, when some of its parts fail. You design for the failures you expect, and test that it survives them.

- **In this course:** evaluation day: each failure's work given to another worker within 30 seconds, the render carrying on, and a worker that comes back used again.
- **In industry:** retries with a growing delay between them, circuit breakers that stop calling a service that keeps failing, and a web app spread over several servers in several data centres, so that losing one isn't an outage.

## Chaos engineering

Breaking your own system on purpose, at planned times, to find out how it fails before it fails for real.

- **In this course:** your sealed sheet: some workers stop, freeze or lose their network during a render, and nobody knows whose.
- **In industry:** Netflix's Chaos Monkey switches off servers in production, on purpose, and cloud providers sell services that inject failures. Teams run "game days" to practise. For a mobile app, a network conditioner turns a good connection into a bad one, on purpose, to see what the app does.

## Results from machines you don't control

Work done elsewhere can come back wrong, through a bug or on purpose. So every result is checked before it's trusted.

- **In this course:** every result is checked against a reference, and on the day, the reference is the median of all the renders. BOINC, behind SETI@home, trusts volunteers' results in a similar way: by comparing several.
- **In industry:** never trust the client. A web back end checks every request, even from its own front end, because anyone can send anything.

## Interoperability

Parts built by different teams, which work together because they follow the same specification.

- **In this course:** any worker works for any controller, and part of your group's mark is how many controllers your workers could work for. See [specifications](https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications#specifications-and-interoperability).
- **In industry:** a web app, an iOS app and an Android app, built by three teams, talking to one API. Payment terminals that accept any bank's card.

## Seeing what's happening

During the run, who's connected and how far it's got. Afterwards, a record of what happened, precise enough to explain every failure.

- **In this course:** the client's requirements that the controller shows what's happening, and keeps a record: progress, a summary, a report, and every result as it was received, with who sent it.
- **In industry:** logs, metrics and traces, in tools such as Grafana, Datadog or Sentry, which is called observability. Dashboards for job queues, and audit logs that record who did what, for the day something goes wrong.

---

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
