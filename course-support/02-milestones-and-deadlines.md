> **Section:** Introduction | **Page 2 (Updated):** Milestones and deadlines | **URL:** https://learn.glassworks.tech/raytracer/milestones

# Milestones and deadlines

> **TL;DR**
> The course has five deliverables. m0, m1 and m2 are yours alone, m3 is your group's, and your contribution to the RFC is yours again. This page lists them all, with when each one starts and when it's due. Each deliverable has its own page with the details.

## At a glance

| Milestone | Deliverable | Who | Starts | Due |
| --- | --- | --- | --- | --- |
| `m0` | [Discovery report](/raytracer/veille-perspective/livrable-et-evaluation) | You | Monday 16 November | Monday 16 November at 23:00 |
| `m1` | [Base project](/raytracer/shading-and-shapes/milestone-m1) | You | Monday 16 November | Sunday 22 November at 23:59 |
| `m2` | [Extending the base project](/raytracer/milestone-m2/) | You | Monday 23 November | Sunday 6 December at 23:59 |
| `m3` | [Distributed rendering](/raytracer/distributed-rendering/evaluation-day) | Your group | Monday 7 December | Monday 4 January at 12:30 |
| `m3-contribution` | [Contribution to the RFC](/raytracer/distributed-rendering/the-rfc#what-counts-for-your-mark) | You | Monday 7 December | Friday 11 December at 18:00 |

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

Week 2, in groups. Your group builds distributed rendering into one of its ray tracers, so that every laptop in the room can help with a render. The evaluation is a live event, in class: the client runs each group's controller in turn, in front of everyone, with a worker on everyone's laptop.

- **Hand in:** the tag `m3` on your group's project, by Monday 4 January at 12:30. The evaluation follows that afternoon. The client runs your controller from the tag, and keeps the image and the report it saves: there's nothing else to hand in.
- **Evaluated:** on site, by what happens during the renders, and from your controller's report.

## m3-contribution: contribution to the RFC

Also week 2, on your own. The whole class writes one specification, the RFC, so that the groups' ray tracers can work together. Your mark is what you wrote in its repository.

- **Hand in:** there is nothing to tag. Your pull requests, reviews, comments and issues in the RFC's repository count until Friday 11 December at 18:00.
- **Evaluated:** from the repository's contribution log. A script collects what you wrote, Claude proposes a mark with quotes, and the teacher checks every mark.
