> **Section:** NEW | **Page 40/43:** The RFC | **URL:** https://learn.glassworks.tech/raytracer/distributed-rendering/the-rfc

# The RFC

> **TL;DR**
> The whole class writes one specification, in the repository [glassworks/raytracer-rfc](https://github.com/glassworks/raytracer-rfc). Every change is a pull request, merged with the approval of editors from two other groups. Version 1.0 is due on **Thursday 10 December at 13:00**, and the text is final on **Friday 11 December at 18:00**. Your individual mark is what you contributed, in writing, in that repository.

## Why an RFC

Eight groups, eight ray tracers, one farm: group A's worker has to work for group B's controller, and nobody has time to read everyone's code. What you need is a written agreement, precise enough that two groups who never talk can build parts that fit together.

In 1969, the people building the ARPANET, the ancestor of the internet, started writing theirs as numbered memos called Requests for Comments. [RFC 1](https://www.rfc-editor.org/rfc/rfc1) is from April 1969. The internet still runs on them: HTTP/3 is RFC 9114, from 2022. The IETF, which publishes them, decides by "rough consensus and running code".

Today, open-source projects keep their proposals in a git repository and discuss them as pull requests: Rust's [RFCs](https://github.com/rust-lang/rfcs), Python's [PEPs](https://peps.python.org/pep-0001/), Kubernetes' [KEPs](https://github.com/kubernetes/enhancements). Companies write [design docs](https://www.industrialempathy.com/posts/design-docs-at-google/). Your ADRs are the small version: one decision, in one project. The RFC is the large one: many decisions, for many projects.

## The repository

[glassworks/raytracer-rfc](https://github.com/glassworks/raytracer-rfc). Its `README.md` and `CONTRIBUTING.md` are the rules: this page is the short version.

Its `client/` folder holds what the client sent: the partner's set, the picture of the test scene, and the client's [gateway](/raytracer/distributed-rendering/the-clients-farm#what-the-gateway-does).

The RFC has eight parts, one file each. Each working group writes one, and each part starts with the questions it must answer.

| Part | What it decides |
| --- | --- |
| 00 Overview | The client's requirements, the terms, a summary. Written by the editors |
| 01 Scene format | Exactly what every field of the partner's scene file means |
| 02 Rendering rules | Everything two workers need to produce the same pixel |
| 03 Connection | How a worker and a controller find each other and talk |
| 04 Tasks and results | What a piece of work is, and what comes back |
| 05 Failures | How a controller notices a lost worker, and what it does |
| 06 Run report | What the controller prints and saves. The client approves it |
| 07 Acceptance | When a result is right, and the test scenes that prove it. The client approves it |

## How we decide

1. **A question or an idea: an issue**, with the label of its part. Give the options you see, and what each one costs.
2. **A change: a pull request.** One topic, with what it changes, why, and what else you considered.
3. **Everyone reviews.** A review says what's wrong or missing and why, or proposes something better.
4. **An editor merges** when editors from two other groups have approved, every conversation is resolved, the pull request has been open for four hours of the working day, unless it writes down a decision of Thursday's meeting, and, for parts 06 and 07, the client has approved.
5. **What reviews can't settle goes to Thursday's meeting**, with the label `meeting`.

### MUST, SHOULD and MAY

A specification separates what is required from what is merely a good idea. [RFC 2119](https://www.rfc-editor.org/rfc/rfc2119) gives the words, in capitals:

| Sentence | For whoever implements it |
| --- | --- |
| The controller MUST give a lost task to another worker within 30 seconds. | Not doing it is a bug |
| A worker SHOULD reconnect when it loses its controller. | Do it, unless you have a good reason, and know what it costs |
| A controller MAY give the last tasks of a render to two workers. | Your choice. Others must cope either way |

Use the capitals only when you mean them.

### Editors

One per group, chosen on Monday. Editors merge, and tag the versions. They don't decide alone: their approval says the process was followed, not that they agree.

### The meeting

On Thursday 10 December at 9:00, in class. For each open question, each side makes its case in two minutes. Then the chair takes a hum: "hum if you prefer A; now B". A hum isn't a vote. The IETF uses it to find out whether a strong objection remains, and a hum is how it reaches rough consensus ([RFC 7282](https://www.rfc-editor.org/rfc/rfc7282)). What's decided is written in the issue at once, then in a pull request that morning.

## The dates

| When | What |
| --- | --- |
| Monday 7 December | Working groups and editors. The first issues |
| Tuesday 8 December, 18:00 | Every part has a draft, as a pull request |
| Thursday 10 December, 9:00 | The meeting |
| Thursday 10 December, 13:00 | **Version 1.0.** From then on, only errata: fixes and clarifications that don't make a working implementation wrong |
| Friday 11 December, 18:00 | **Final.** No more changes. Questions go in issues: the editors answer from the text, and where the text doesn't say, the client decides |

## What counts for your mark

Your individual mark is your contributions to the RFC repository, from Monday 7 December to Friday 11 December at 18:00.

| Counts | Doesn't count |
| --- | --- |
| A merged change that adds or changes a rule, with its reason | Volume: lines, or the number of comments |
| A review that finds a problem or proposes better, especially when the text changes because of it | "LGTM", "+1" |
| Reviews of other groups' proposals | Reviewing only your own group |
| An issue that sets out the options and leads to a decision | What was said aloud and never written down |
| Test scenes, expected images, a comparison tool | Anything after Friday 18:00 |

**Pair work:** add the other person to your commit message, or it only counts for you:

```text
Co-authored-by: Their Name <their-github-email>
```

**How it's measured:** a script collects your pull requests, reviews, comments and issues from GitHub. Claude reads them and proposes a mark, with quotes. The teacher checks every mark.

## Next

[The demo](/raytracer/distributed-rendering/the-demo): a toy farm, run together, with a worker on every laptop.
