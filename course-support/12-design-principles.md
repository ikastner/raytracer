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
