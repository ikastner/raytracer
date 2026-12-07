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
