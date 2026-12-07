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
