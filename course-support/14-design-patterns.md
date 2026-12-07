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
