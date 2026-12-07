> **Section:** NEW | **Page 38/43:** Distributed rendering | **URL:** https://learn.glassworks.tech/raytracer/distributed-rendering/

# Distributed rendering

> **TL;DR**
> This week, you work in groups, without live coding. On Monday, the client asks for mirrors, shadows, models made of triangles and scene files, and one image now takes far too long to render. So the class turns its laptops into a render farm. Each group builds a **worker** and a **controller** into one ray tracer, and the whole class writes **one RFC**, so that any group's workers can work for any group's controller. On **Monday 4 January**, the client runs each group's controller in turn, on its own farm, with a worker on every laptop in the room, while some of them fail on purpose.

## Where we are

At [m2](/raytracer/milestone-m2/), your ray tracer rendered a triangle and saved a JPEG. The client said its partner studios would send real models. They have.

## The week

| Day | Where | What |
| --- | --- | --- |
| Monday 7 December | In class | The client's request. Groups form. A demo farm, with a worker on every laptop. The RFC begins |
| Tuesday 8 December | Remote | Groups build the new features. Every part of the RFC has a first draft, as a pull request, by 18:00 |
| Thursday 10 December | In class | Morning: the RFC meeting, then **v1.0 at 13:00**. Afternoon: building, and a first test together on the client's farm at 16:30 |
| Friday 11 December | Remote | Building. Fixes to the RFC until **18:00, when it becomes final** |
| Monday 4 January | In class | Morning: preparation and a rehearsal on the client's farm. Afternoon: **the evaluation** |

## Two teams

You belong to two teams this week:

- **Your group**, of 3 to 5 students, of your choice. Together, you choose one ray tracer among yours, and build a worker and a controller into it. Your group is marked together. Signing it up on the [group sign-up sheet](https://docs.google.com/spreadsheets/d/1_xG0yOyNxqTuY_jnsOqoBJ5qmbE0dHiV2Nja48kulQs/edit?usp=sharing) is obligatory: see [First, your group](/raytracer/distributed-rendering/the-request#first-your-group).
- **A working group of the RFC**, with students from other groups. It writes one part of the RFC. You can contribute to any part, and your RFC mark is your own.

## What you'll learn

- How a controller shares out work among workers, and why a ray tracer's work shares out so well
- What goes wrong when the work runs on machines you don't control, and how real systems notice and recover
- How strangers agree on a protocol: RFCs, then and now
- How to write a specification that two teams can implement without talking to each other
- How to review a proposal, and argue for or against it in writing

## How you are evaluated

| Mark | What |
| --- | --- |
| Group | **Your controller**, during your own render: does it finish, does it survive the failures, how fast is it. **Your worker**, in every render: are its results right. If your group's workers can't connect, your group gets 0 for the worker |
| Individual | **Your contributions to the RFC**, written in its repository, until Friday 11 December at 18:00 |

The details are on [Evaluation day](/raytracer/distributed-rendering/evaluation-day#how-you-are-evaluated).

## Next

- [The request](/raytracer/distributed-rendering/the-request): what the client wants, on Monday morning and on Monday afternoon.
- [The RFC](/raytracer/distributed-rendering/the-rfc): where it is, how the class decides, and what counts for your mark.
- [The demo](/raytracer/distributed-rendering/the-demo): a toy farm, run together, with a worker on every laptop.
- [The client's farm](/raytracer/distributed-rendering/the-clients-farm): how the client runs your controller and your workers, and what your project must do.
- [Evaluation day](/raytracer/distributed-rendering/evaluation-day): how 4 January runs, and how you're marked.
