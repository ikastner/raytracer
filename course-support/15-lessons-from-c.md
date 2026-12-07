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
