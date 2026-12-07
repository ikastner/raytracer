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
