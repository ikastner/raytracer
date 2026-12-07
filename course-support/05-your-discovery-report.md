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
