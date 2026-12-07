> **Section:** NEW | **Page 25/43:** Step by step | **URL:** https://learn.glassworks.tech/raytracer/the-vector-class/step-by-step

# Step by step

> **TL;DR**
> Twenty steps take your project from Hello World to a tested, reviewed `Vector` class in its own folder. Each step is one small prompt: you read what changed, predict what `make test` will say, run it, and commit when it's green. If your result goes wrong and you can't fix it, compare with the [reference files](/raytracer/the-vector-class/reference-files).

An AI's answer changes from one run to the next, so your code will not match ours word for word. Its names and the number of tests may differ. What must match is **the kind of result at each step**: the step tells you whether to expect a compile error, a link error, a failing test or green.

## Before you start

You need:

- **The [project setup](/raytracer/project-setup/step-by-step), finished.** `make test` passes, and `AGENTS.md` lists the `make` commands.
- **Your AI assistant, in a new session.** We used Claude, with the Sonnet model at Medium effort. Keep the same session until the end, because the rules in the first prompt must carry through.
- **A terminal in the dev container**, for `make test`. The AI runs on your machine and only edits files. If it builds outside the container, it breaks the build in the container.

Set your assistant to ask before each edit. Read each change before you accept it: that's the whole point.

At every step, the same six moves:

1. Send the prompt.
2. Read what changed.
3. Predict what `make test` will say.
4. Run it.
5. Read the message.
6. If it's green, commit.

## Part 1: The first test

### Step 1: The header

The test will need to know that a Vector exists. In C++, a **header** says that. Its shape is a design decision, so it comes from you: the AI only types it. The first lines of this prompt set rules for the whole session.

```text
We are going to write the Vector class of our raytracer with TDD, one small step at a time. For the rest of this session:
- only do what I ask in each message, nothing more
- don't build or run anything: I run "make test" myself, in the container
- keep the C++ simple, because I am new to the language

First step: create src/vector.h with a class Vector. It holds three private doubles _x, _y and _z, readable through x(), y() and z(). It has a constructor taking the three values, and a method add that takes another Vector and returns a new Vector.
Only the declarations: no implementation and no tests yet.
```

We work in 3D, so a Vector has three numbers. The client's talk used 2D numbers, which become 3D with `z = 0`.

**Check:** `src/vector.h` exists, with declarations only and no code. There is no `vector.cpp` and no test yet. Did the AI do more than you asked?

### Step 2: The test that fails

```text
Write the first test, in tests/test_vector.cpp: (3, 4, 0) added to (4, -3, 0) gives (7, 1, 0).
Check each of x, y and z with ==. Add the file to tests/CMakeLists.txt.
Don't implement anything: this test must fail.
```

**Check:** the numbers are those of the sum (3,4)+(4,−3)=(7,1)(3, 4) + (4, -3) = (7, 1)(3,4)+(4,−3)=(7,1), and `tests/CMakeLists.txt` lists the new file. CMake only builds what it's told to build.

Run `make test`. You should see:

```text
undefined reference to `Vector::Vector(double, double, double)'
undefined reference to `Vector::add(Vector const&) const'
collect2: error: ld returned 1 exit status
```

Your test file did compile: the **compiler** read the header and believed its promises. `ld` is the **linker**. Its job is to find the code behind each promise, and there isn't any yet. Remember the difference:

- **Compiler:** does this make sense?
- **Linker:** where is the code?

### Step 3: Fail for the right reason

That red says the code is missing. It doesn't show that the test notices a wrong answer, and a test you have never seen fail proves nothing. So write a wrong answer, on purpose:

```text
The linker can't find the code. Create src/vector.cpp with just enough to link: the constructor and x(), y(), z() for real, but add returns Vector(0, 0, 0) for now. Add the file to CMakeLists.txt.
The test must still fail, this time because the values are wrong.
```

Your first cpp file should look like this:

```cpp
#include "vector.h"

Vector::Vector(double x, double y, double z) : _x(x), _y(y), _z(z) {}

double Vector::x() const { return _x; }
double Vector::y() const { return _y; }
double Vector::z() const { return _z; }

Vector Vector::add(const Vector& other) const {
    return Vector(0, 0, 0);
}
```

Before you run it, open `vector.h` and `vector.cpp` side by side.

#### The header and the cpp file

- **`vector.h` says what a Vector can do. `vector.cpp` says how.**
- The cpp file includes the header, then writes the code for each promise. `Vector::` says which class each function belongs to.
- The test includes only the header. To call `add`, it needs to know that `add` exists, not how it works.

There are three good reasons to keep the code in the cpp file, and only the promises in the header:

- **Every file that includes a header gets its own copy of it.** Soon that will be the tests, Ray, Sphere and Camera. Code in the header would be compiled again in each of them.
- **Change a cpp file, and one file recompiles. Change a header, and everything that includes it recompiles.** It makes no difference today. It will once the project is big.
- **The header is the interface:** a short page that says what Vector offers. Other code depends on that promise, not on the code, so you can change how a Vector works without touching the code that uses it.

#### The `&` and the two `const`s

Look at `Vector add(const Vector& other) const`:

- **`&`: you get the caller's own Vector, not a copy.** TypeScript always passes objects this way. C++ copies everything unless you ask otherwise.
- **`const` before `Vector&`: and you promise not to change it.** The compiler holds you to that.
- So `const Vector&` reads as "the original, read-only". For three doubles, a copy would be cheap. The habit pays off for big objects, like an image.
- **`const` at the end: this method doesn't change the object it's called on.** `a.add(b)` changes neither `a` nor `b`. The getters are `const` too.

That last `const` is more than a comment. On a `const Vector&`, C++ only lets you call `const` methods. Remove the `const` after `x()`, and `other.x()` no longer compiles:

```text
passing 'const Vector' as 'this' argument discards qualifiers
```

Private fields, no setters and only `const` methods: once a Vector is built, nothing can change it. That's called **immutability**, and the compiler checks it for you. There's [more on it below](#why-private-immutability).

Now run `make test`. You should see:

```text
warning: unused parameter 'other' [-Wunused-parameter]

tests/test_vector.cpp:11: FAILED:
  REQUIRE( sum.x() == 7 )
with expansion:
  0.0 == 7
```

This is the red you wanted: the test caught a wrong value. Catch2 prints the check, then the actual values: you got 0 and wanted 7. `REQUIRE` stops at the first failure, so y and z weren't checked. The warning is expected, because `add` ignores `other` for now. It disappears at the next step.

### Step 4: Green

```text
Now implement add for real.
```

**Check:** `add` builds a new Vector from the sums, such as `Vector(_x + other._x, _y + other._y, _z + other._z)`, and changes neither of the two it was given. Reading `other._x` compiles even though it's private, because private means "this class", not "this object".

Run `make test`. It should end with `100% tests passed, 0 tests failed out of 3`. Commit:

```bash
git add .
git commit -m "Add Vector with add"
```

Commit only on green. Your last commit is then always a safe place to come back to.

### Step 5: Break it on purpose

Green. Does that mean it's right? Attack it. By hand, in `src/vector.cpp`, replace the z part of `add` with 0:

```cpp
return Vector(_x + other._x, _y + other._y, 0);
```

Predict, then run `make test`. It's **still green**. Both z values in the test are 0, so 0 is the right answer. The AI did what you asked: the hole is in your test.

> **GREEN ONLY PROVES WHAT THE TEST CHECKS**
> From now on, every operation gets a test where z isn't 0.

Leave the bug in place and write the test that catches it:

```text
I replaced the z part of add with 0 and the test still passes, so z isn't really tested. Add a test: (3, 4, 1) added to (4, -3, 2) gives (7, 1, 3). Don't touch vector.cpp.
```

Run `make test`. It fails with `0.0 == 3`. Now undo the bug by hand, run it again, and see `100% tests passed, 0 tests failed out of 4`. Commit:

```bash
git add .
git commit -m "Test the z part of add"
```

## Part 2: Writing a + b

### Step 6: The test first

The maths says O+t⋅DO + t \cdot DO+t⋅D. With methods, that becomes `O.add(D.scale(t))`, and the client couldn't read that. C++ lets a class decide what `+` means. This is called **operator overloading**, and TypeScript can't do it.

```text
In the maths we write a + b, not a.add(b). Add a test that writes it that way, with the numbers of the first test: (3, 4, 0) + (4, -3, 0) gives (7, 1, 0). Only the test: it must not compile yet.
```

Run `make test`:

```text
error: no match for 'operator+' (operand types are 'Vector' and 'Vector')
```

This is a third kind of red, from the compiler, and nothing runs at all. Read the message: the compiler is looking for something called `operator+` that takes two Vectors. It's telling you what to write.

### Step 7: Green

```text
Add operator+ to the class to make it compile and pass.
```

`a + b` means `a.operator+(b)`: an ordinary method with an unusual name. Run `make test`: `100% tests passed, 0 tests failed out of 5`.

### Step 8: Refactor

There are now two ways to do the same thing. Keep the one that looks like the maths:

```text
add and operator+ now do the same thing. Remove add, and change the tests to use +. Remove any test that became an exact duplicate. Nothing else changes.
```

**Check:** `add` is gone from both files, the tests use `+`, and **no number in the tests has changed**. This is the Refactor in Red, Green, Refactor: the structure changed and the behaviour didn't.

Run `make test`: `100% tests passed, 0 tests failed out of 4`. Commit:

```bash
git add .
git commit -m "Replace add with operator+"
```

## Part 3: Understand what you built

You can't keep what you can't explain.

### Step 9: Ask, then check

If you know another language better than TypeScript, name that one instead:

```text
I am new to C++ and I come from TypeScript. Without changing any code, explain src/vector.h and src/vector.cpp:
- why there are two files, and what #pragma once does
- public and private
- the const after a method name, and the parameter const Vector& other
- the : _x(x) syntax in the constructor, and the Vector:: prefix
- how a + b ends up calling our code
One or two sentences each.
```

Check the answer against this table:

| Code | What it means |
| --- | --- |
| `class Vector { ... };` | Data and the operations that belong with it. Note the `;` at the end |
| `public:` / `private:` | Anyone can use it / only this class's own code can |
| `_x` | Our naming convention for private fields: a field and a method can't both be called `x` |
| `double x() const` | Returns a double, and promises not to change the object |
| `const Vector& other` | The caller's own object, not a copy, and read-only |
| `Vector::` | In the cpp file: this function belongs to the class |
| `: _x(x), _y(y), _z(z)` | Sets the fields as the object is created, before the body runs |
| `operator+` | The method that `a + b` calls |

Look for mistakes. In our rehearsals, the AI twice said that `private` is "like TypeScript's, except that the compiler enforces it". TypeScript's compiler enforces it too. The difference is that TypeScript's `private` is gone at run time, and `as any` gets around it. Comparisons with a language you know are leads, not facts.

`Vector` is our class. `std::vector`, which you'll meet later, is a resizable array and has nothing to do with maths.

### Compiler and linker

![How the test program is built. The header vector.h is included by both vector.cpp and test_vector.cpp. Each cpp file is compiled on its own, into vector.o and test_vector.o. The linker joins the two into the program raytracer_tests.](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI4MDAiIGhlaWdodD0iNTIwIiB2aWV3Qm94PSIwIDAgODAwIDUyMCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IkhvdyB0aGUgdGVzdCBwcm9ncmFtIGlzIGJ1aWx0LiBUaGUgaGVhZGVyIHZlY3Rvci5oIGlzIGluY2x1ZGVkIGJ5IGJvdGggdmVjdG9yLmNwcCBhbmQgdGVzdF92ZWN0b3IuY3BwLiBFYWNoIGNwcCBmaWxlIGlzIGNvbXBpbGVkIG9uIGl0cyBvd24sIGludG8gdmVjdG9yLm8gYW5kIHRlc3RfdmVjdG9yLm8uIFRoZSBsaW5rZXIgam9pbnMgdGhlIHR3byBpbnRvIHRoZSBwcm9ncmFtIHJheXRyYWNlcl90ZXN0cy4iPgo8cmVjdCB3aWR0aD0iODAwIiBoZWlnaHQ9IjUyMCIgcng9IjEwIiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiNCQkJCQkIiIHN0cm9rZS13aWR0aD0iMiIvPgo8cmVjdCB4PSIyOTAiIHk9IjMwIiB3aWR0aD0iMjIwIiBoZWlnaHQ9IjU2IiByeD0iOCIgZmlsbD0iI0ZGRjJBOCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSI0MDAiIHk9IjY1IiBmb250LXNpemU9IjIwIiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LWZhbWlseT0iTWVubG8sIENvbnNvbGFzLCBtb25vc3BhY2UiPnZlY3Rvci5oPC90ZXh0Pgo8cmVjdCB4PSI3MCIgeT0iMTcwIiB3aWR0aD0iMjIwIiBoZWlnaHQ9IjU2IiByeD0iOCIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSIxODAiIHk9IjIwNSIgZm9udC1zaXplPSIyMCIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC1mYW1pbHk9Ik1lbmxvLCBDb25zb2xhcywgbW9ub3NwYWNlIj52ZWN0b3IuY3BwPC90ZXh0Pgo8cmVjdCB4PSI1MTAiIHk9IjE3MCIgd2lkdGg9IjIyMCIgaGVpZ2h0PSI1NiIgcng9IjgiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iNjIwIiB5PSIyMDUiIGZvbnQtc2l6ZT0iMjAiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtZmFtaWx5PSJNZW5sbywgQ29uc29sYXMsIG1vbm9zcGFjZSI+dGVzdF92ZWN0b3IuY3BwPC90ZXh0Pgo8cmVjdCB4PSI3MCIgeT0iMzEwIiB3aWR0aD0iMjIwIiBoZWlnaHQ9IjU2IiByeD0iOCIgZmlsbD0iI0JCREVGQiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSIxODAiIHk9IjM0NSIgZm9udC1zaXplPSIyMCIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC1mYW1pbHk9Ik1lbmxvLCBDb25zb2xhcywgbW9ub3NwYWNlIj52ZWN0b3IubzwvdGV4dD4KPHJlY3QgeD0iNTEwIiB5PSIzMTAiIHdpZHRoPSIyMjAiIGhlaWdodD0iNTYiIHJ4PSI4IiBmaWxsPSIjQkJERUZCIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjYyMCIgeT0iMzQ1IiBmb250LXNpemU9IjIwIiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LWZhbWlseT0iTWVubG8sIENvbnNvbGFzLCBtb25vc3BhY2UiPnRlc3RfdmVjdG9yLm88L3RleHQ+CjxyZWN0IHg9IjI5MCIgeT0iNDQwIiB3aWR0aD0iMjIwIiBoZWlnaHQ9IjU2IiByeD0iOCIgZmlsbD0iI0M4RTZDOSIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSI0MDAiIHk9IjQ3NSIgZm9udC1zaXplPSIyMCIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC1mYW1pbHk9Ik1lbmxvLCBDb25zb2xhcywgbW9ub3NwYWNlIj5yYXl0cmFjZXJfdGVzdHM8L3RleHQ+CjxsaW5lIHgxPSIzNDAiIHkxPSI4NiIgeDI9IjIxMiIgeTI9IjE2Mi44IiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41IiBzdHJva2UtbGluZWNhcD0icm91bmQiIHN0cm9rZS1kYXNoYXJyYXk9IjggNiIvPgo8cG9seWdvbiBwb2ludHM9IjIwMCwxNzAgMjE1LjAzLDE2Ny44NiAyMDguOTcsMTU3Ljc0IiBmaWxsPSIjMjIyMjIyIi8+CjxsaW5lIHgxPSI0NjAiIHkxPSI4NiIgeDI9IjU4OCIgeTI9IjE2Mi44IiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41IiBzdHJva2UtbGluZWNhcD0icm91bmQiIHN0cm9rZS1kYXNoYXJyYXk9IjggNiIvPgo8cG9seWdvbiBwb2ludHM9IjYwMCwxNzAgNTkxLjAzLDE1Ny43NCA1ODQuOTcsMTY3Ljg2IiBmaWxsPSIjMjIyMjIyIi8+Cjx0ZXh0IHg9IjI3MiIgeT0iMTE4IiBmb250LXNpemU9IjE3IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LWZhbWlseT0iTWVubG8sIENvbnNvbGFzLCBtb25vc3BhY2UiPiNpbmNsdWRlPC90ZXh0Pgo8dGV4dCB4PSI1MjgiIHk9IjExOCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LWZhbWlseT0iTWVubG8sIENvbnNvbGFzLCBtb25vc3BhY2UiPiNpbmNsdWRlPC90ZXh0Pgo8bGluZSB4MT0iMTgwIiB5MT0iMjI2IiB4Mj0iMTgwIiB5Mj0iMjk0IiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSIxODAsMzA4IDE3NC4xLDI5NCAxODUuOSwyOTQiIGZpbGw9IiMyMjIyMjIiLz4KPGxpbmUgeDE9IjYyMCIgeTE9IjIyNiIgeDI9IjYyMCIgeTI9IjI5NCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iNjIwLDMwOCA2MTQuMSwyOTQgNjI1LjksMjk0IiBmaWxsPSIjMjIyMjIyIi8+Cjx0ZXh0IHg9IjE5NSIgeT0iMjczIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiPmNvbXBpbGU8L3RleHQ+Cjx0ZXh0IHg9IjYzNSIgeT0iMjczIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiPmNvbXBpbGU8L3RleHQ+CjxsaW5lIHgxPSIyMDAiIHkxPSIzNjYiIHgyPSIzMzcuNDUiIHkyPSI0MzMuODEiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjM1MCw0NDAgMzQwLjA2LDQyOC41MiAzMzQuODQsNDM5LjEwIiBmaWxsPSIjMjIyMjIyIi8+CjxsaW5lIHgxPSI2MDAiIHkxPSIzNjYiIHgyPSI0NjIuNTUiIHkyPSI0MzMuODEiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjQ1MCw0NDAgNDU5Ljk0LDQyOC41MiA0NjUuMTYsNDM5LjEwIiBmaWxsPSIjMjIyMjIyIi8+Cjx0ZXh0IHg9IjQwMCIgeT0iNDEyIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5saW5rPC90ZXh0Pgo8L3N2Zz4K)

- **The compiler works on one cpp file at a time.** It knows only what that file tells it.
- To check `a + b`, it needs to know what exists. That's the header's job. It doesn't need the code behind it.
- **`#include` is a copy and paste**, done before compiling. It isn't an `import`.
- **`#pragma once`** pastes a header only once per cpp file. Without it, the class would be defined twice.
- **The linker** joins the compiled pieces, and connects each promise to its code.

Try each failure yourself, and undo the change after each one:

| Remove this | Who complains | Message |
| --- | --- | --- |
| `#include "vector.h"` in the test | Compiler | `error: 'Vector' was not declared in this scope` |
| `src/vector.cpp` in `CMakeLists.txt` | Linker | `undefined reference to 'Vector::x() const'` |
| The z part of `operator+` | The test | `0.0 == 3` |

All three count as red in TDD, and each message tells you who to go and see.

### Why private: immutability

A Vector can't change once it's built. It's **immutable**, like a number: 5 + 2 gives 7, and 5 is still 5. So you can share a Vector without worrying about who might change it, and every Ray and Sphere will hold some.

In TypeScript, immutability takes effort, and it has gaps. `readonly` disappears once compiled, and `as any` gets around it. `Object.freeze` holds at run time, but only one level deep. In C++, it comes from the design, and the compiler enforces it: private fields, no setters, `const` methods and `const Vector&`. C++ has escape hatches too, like `const_cast`, but they are deliberate, and they stand out in a review.

Try it. Add this at the end of `tests/test_vector.cpp`, run `make test`, then remove it:

```cpp
TEST_CASE("demo", "[demo]") { Vector v(1, 2, 3); v._x = 5; }
```

```text
error: 'double Vector::_x' is private within this context
```

> **ONE CATCH**
> This compiles:
> 
> 
> ```cpp
> Vector a(1, 2, 3);
> a = Vector(4, 5, 6);
> ```
> 
> The Vector (1, 2, 3) didn't change: the variable `a` now holds a different one, like `let` in JavaScript. To prevent that too, write `const Vector a(1, 2, 3);`, like `const` in JavaScript. There are two kinds of `const`: one on the object, and one on the variable.

## Part 4: The other operations

The rest of the operations from the client's talk, each with a test first.

### Step 10: Subtract

```text
Next, subtraction. Add a test: (4, 5, 0) - (1, 1, 0) gives (3, 4, 0), and (4, 5, 6) - (1, 1, 2) gives (3, 4, 4). Only the test.
```

`make test` fails to compile with `no match for 'operator-'`. Then:

```text
Make it pass.
```

`make test` is green. From here on, the number of tests depends on how your AI splits them. Commit.

### Step 11: Scale, with the number on the left

The maths writes 2⋅D2 \cdot D2⋅D, with the number first. Keep it that way:

```text
Next, scale. In the maths we write 2·D, with the number on the left. Add a test: 2.0 * (3, -4, 1) gives (6, -8, 2). Only the test.
```

`make test` says:

```text
error: no match for 'operator*' (operand types are 'double' and 'Vector')
```

This time, the left side is a `double`. If `a + b` means `a.operator+(b)`, then `2.0 * d` would mean `2.0.operator*(d)`, and a double has no methods. So this operator can't be a method. It has to be a **free function**, outside the class.

```text
Make it pass, with only what this test needs.
```

**Check:**

- The new function is declared after the closing `};` of the class, and has no `Vector::` in the cpp file.
- It reads the vector through `x()`, `y()` and `z()`, because it isn't part of the class. That's what the getters are for.
- It takes `const Vector&`, like the other operators. If yours takes `Vector v`, it works, but it makes a copy.
- Note what the AI called the number. Ours never chose `t`, the word from the maths. Keep that for the review.
- `d * 2.0` doesn't compile. You don't need it until a test does.

`make test` is green. Commit.

### Step 12: The ray equation

```text
Add a test for the ray equation from the client's talk, O + t * D, written just like that: with O = (0, 8, 0), D = (3, -4, 0) and t = 2, it gives (6, 0, 0). Only the test.
```

Read the line `O + t * D` in the test. It's the formula from the client's talk, in code. C++ does `*` before `+`, as in maths.

It's green straight away, because you wrote no new code. It drove nothing, but it records the most important formula of the domain. You've never seen it fail, though. Break `operator*` by hand, watch the test go red, then undo the change. Commit.

### Step 13: Dot and length are methods

Should the dot product be `a * b`? No. `*` already means scale, and the same symbol would sometimes give a vector and sometimes a number. And C++ won't let you redefine `.`. **Use an operator only when everyone already reads it the same way.** Otherwise, use a name.

The new numbers for z come from the next whole-number triangle after 3-4-5: 32+42+122=169=13\sqrt{3^2 + 4^2 + 12^2} = \sqrt{169} = 1332+42+122​=169​=13.

```text
Next, dot and length, as methods. Add these tests:
- (3, 4, 0).dot((4, 3, 0)) is 24
- (3, 4, 0).dot((4, -3, 0)) is 0
- (3, 4, 12).dot((4, 3, 1)) is 36
- (3, -4, 0).length() is 5
- (3, 4, 12).length() is 13
Only the tests.
```

The compile errors are long, because they pass through Catch2's macros. Scroll up to the first `error:`. It says `'class Vector' has no member named 'dot'`. Then:

```text
Make them pass.
```

**Check `length()`.** The client said that the length is hiding in the dot product: (3,4)⋅(3,4)=25=52(3, 4) \cdot (3, 4) = 25 = 5^2(3,4)⋅(3,4)=25=52. Your AI may have written `std::sqrt(dot(*this))`, which uses `dot`. Or it may have written the formula again. If it's the formula again, leave it for now: **green first, clean afterwards**. `*this` means "this object". Pointers come later.

`make test` is green. Commit.

### Step 14: Normalise, and a surprise

`normalised()`, not `normalise()`: the name says that you get a new Vector, and that this one doesn't change.

```text
Last one: normalised() returns a new Vector of length 1, in the same direction. Add a test: (3, -4, 0).normalised() gives (0.6, -0.8, 0). Check each of x, y and z with ==, like the other tests. Only the test.
```

After the compile error, reuse what the class has. Scaling by 1/length1 / \text{length}1/length is the same as dividing by the length:

```text
Make it pass. Use what the class already has: scale by 1 / length.
```

Your AI may warn you that the test will fail. Don't take its word for it, either way: run it.

```text
  REQUIRE( unit.x() == 0.6 )
with expansion:
  0.60000000000000009 == 0.59999999999999998
```

Who's wrong, the code or the test? By hand, 3/5=0.63 / 5 = 0.63/5=0.6. But neither number is 0.6. A double is stored in binary, and 0.6 has no exact binary form. You've seen this in JavaScript: `0.1 + 0.2` gives `0.30000000000000004`. It's the same kind of number.

> **NEVER COMPARE DOUBLES WITH ==**
> Compare them within a tolerance.

Dividing instead would pass this test, because `3.0 / 5.0` happens to land on the double closest to 0.6. Don't. The code is right, and bending it to satisfy a bad check only moves the problem to the next calculation. Changing a test to make it pass is normally a red flag. Here you can say exactly why the test is wrong, and the expected values don't change, only the way you compare them:

```text
The code is right and the test is wrong: doubles aren't exact, so == is the wrong comparison here. Change this test to use Catch2's WithinAbs with a tolerance of 1e-9. Also add a test that (3, 4, 12).normalised().length() is 1, with the same tolerance. Don't change vector.cpp.
```

**Check:** the values 0.6 and −0.8 haven't changed, and neither has `vector.cpp`. `make test` is green. Commit.

## Part 5: The tech lead's review

The tests are green, so the code works. That doesn't mean someone can maintain it for years, and that's what the client is paying for. A tech lead reads code they didn't write, and decides what goes in.

### Step 15: The principles

| Principle | In one sentence | In a ray tracer |
| --- | --- | --- |
| **S**ingle responsibility | One reason to change | Holding pixels and writing a file format are two reasons |
| **O**pen/closed | Add behaviour by adding code, not by editing code that works | A new shape shouldn't mean editing the render loop |
| **L**iskov substitution | A subclass can replace its parent, with no surprises | Every shape answers "first hit in front of the ray", the same way |
| **I**nterface segregation | Don't force anyone to depend on what they don't use | A sphere shouldn't have to implement what only meshes need |
| **D**ependency inversion | High-level code depends on abstractions, not details | The renderer knows "a shape", not "a sphere" |
| **DRY** | Each piece of knowledge lives in one place | The formula for a length, or the tolerance for comparing doubles |

**Clean Code**, in five points:

- Names that say what they mean, in the client's words
- Small functions that do one thing
- Comments only for what the code can't say
- No dead code
- Tests that read like a specification

### Step 16: Review it yourself, then ask

**Review first, on your own.** Read `src/vector.h`, `src/vector.cpp` and `tests/test_vector.cpp`. For each line of the table, ask whether it applies to this code today, and if so, whether it's respected. Write down what you would change. If you read the AI's review first, all you'll do is check it.

Then ask:

```text
Act as the tech lead of this project. Review src/vector.h, src/vector.cpp and tests/test_vector.cpp against SOLID, DRY and Clean Code.
For each of S, O, L, I, D, DRY and Clean Code: does it apply to this code today? If it does, is it respected, pointing to the exact lines? If it doesn't, say so, and say when it will start to matter in a raytracer.
Don't invent problems. Don't change any code.
```

Compare its answer with yours, and check its line numbers: a review can be wrong too. For each finding, decide: **fix, park or reject**, and say why. The decision is yours, not the AI's.

<details>
<summary>What the class decided</summary>

**SOLID.** Only S really applies today, and it's respected: `Vector` only does vector maths. O, L, I and D are about how classes relate to each other, and there is only one class. They will matter with the second shape: adding a Plane without editing the render loop, every shape keeping the same promise, and the renderer depending on "a shape" rather than on Sphere. Not applying isn't failing. Adding an interface just to tick a box would be.

| Finding | Decision | Why |
| --- | --- | --- |
| The number in `operator*` isn't called `t` | Fix | Use the client's word. The AI chose the name and never questioned it |
| Comments that repeat the code | Fix | A reviewer doesn't catch its own habits. Ours never flagged its own comments |
| The x, y and z checks repeated in every test, and the tolerance written several times | Fix | How to compare two vectors is knowledge, and every Ray and Sphere test will need it. The AI suggested leaving it, because in tests clarity matters more than DRY. That's a fair position, and the call is yours |
| `length()` repeats the formula of `dot()`, if yours does | Fix | The same knowledge, written twice |
| A test name still mentions `add` | Fix | Test names are documentation, and they go stale too |
| `+` and `-` look alike | Keep | They are different operations that happen to look alike. **DRY is about knowledge, not similar lines** |
| `normalised()` of (0, 0, 0) divides by zero and silently returns NaN | Park | No right answer yet: return zero, fail loudly, or forbid it? When it matters, write the test first, and record your decision in an ADR |

</details>

### Step 17: Apply the fixes

Send one prompt per fix, and run `make test` after each one. Changing working code without worrying is what the tests are for.

```text
In tests/test_vector.cpp, the same three checks of x, y and z are repeated in every test. Extract a small static function requireVectorsEqual at the top of the file that compares two vectors with WithinAbs, put the tolerance in a const double named tolerance, and use the function everywhere. Don't change any number in the tests.
```

Here, `static` means "visible in this file only".

Send this one only if `length()` repeats the formula:

```text
length() repeats the formula of dot: a vector dotted with itself is its length squared. Rewrite length() using dot. Don't change the tests.
```

Remove any line of this one that doesn't apply to your code:

```text
Three small clean-ups, nothing else:
- in src/vector.h, remove the comments that only repeat what the name already says
- in operator*, call the number t, as in our formula
- rename any test whose name no longer describes what it checks
Don't change any number in the tests.
```

**Check:** `make test` is green, and no number in the tests has changed. Commit:

```bash
git add .
git commit -m "Tech lead review: remove duplication and noise"
```

## Part 6: Project structure

### Step 18: Decide where things live

`src/` holds `greeting`, `main` and `vector`, side by side. Ray, Sphere, Camera and Image are coming. Twenty files in one folder won't do. Moving one file today takes a minute, and moving twenty later is a refactor across the whole project.

We chose **one folder per concept**, named after the domain:

```text
src/
  main.cpp
  greeting.h, greeting.cpp
  math/
    vector.h, vector.cpp
tests/
  test_greeting.cpp
  math/
    test_vector.cpp
```

- **The tests mirror `src/`**, so whoever opens `src/math/vector.h` knows where its tests are.
- **Includes say where a file lives**, always from `src/`: `#include "math/vector.h"`.
- A folder appears with its first class, not before. Ray will probably bring a `geometry/` folder, but that's for later.

The folder names are your decision. Choose them before you prompt.

### Step 19: Move, and stay green

```text
Our files are all in one folder. We want one folder per concept, starting now while there is only one class:
- move src/vector.h and src/vector.cpp to src/math/, and tests/test_vector.cpp to tests/math/
- in every file, include our headers by their path from src/, for example #include "math/vector.h"
- update CMakeLists.txt and tests/CMakeLists.txt
Leave greeting and main.cpp where they are. You may use git mv for the moves, so the history follows the files. Don't change any code or test.
```

Moving files means running commands, `mkdir` and `git mv`, so your assistant asks before each one. The prompt allows it, as an exception to the rule against running anything. Read each command before you accept it.

**Check:** the includes in all three files start from `src/`, both `CMakeLists.txt` files have the new paths, and nothing else has changed. `make test` is green, with the same number of tests as before. This is a refactor too.

### Step 20: Write your decisions down

A new structure is an architecture decision, so it gets an ADR. `AGENTS.md` also needs to know about it, so that the next session puts Ray in the right place. And every prompt today has repeated the same rules, so they belong in `AGENTS.md` too. DRY applies to prompts as well.

```text
Write an architecture decision record in docs/adr/ for this structure, with the next free number and status Proposed:
- context: one flat src/ folder won't scale, and we want to find a class, and its tests, from its concept
- decision: one folder per concept under src/, tests mirror it, includes start from src/
- consequences, including the downsides
- what we deliberately left out for now, and when each would become worth it: namespaces, one library per folder, a separate include/ folder
Then add one line to AGENTS.md: new classes go in the folder of their concept, and their tests in the matching folder under tests/.
```

```text
Add a short "How we work" section to AGENTS.md, so that we stop repeating ourselves in every session:
- TDD: a failing test first, then only enough code to make it pass
- expected values come from the maths, not from running the code; if a test fails, ask me before changing what it expects
- one small step at a time, only what I ask for
- keep the C++ simple: no advanced features unless I ask
- don't build or run anything on the host: the commands run in the dev container
```

Read the ADR, correct what you can't defend, and set it to `Accepted` by hand. Here is what we left out, and when it would become worth it:

| Left out | Worth it when |
| --- | --- |
| Namespaces, like `raytracer::Vector` | Two things want the same name, or partner studios use our code inside theirs |
| One library per folder | We want the build to stop `math/` from depending on `render/`, or build times grow |
| A separate `include/` folder | We ship the ray tracer as a library, and must separate public headers from private ones |

Each one solves a problem we don't have yet. Writing down when we'd need it is the tech lead's job.

**Check:**

- `docs/adr/` has a new ADR, which you've read and accepted.
- `AGENTS.md` has the structure rule and a "How we work" section.
- `make test` is green.

```bash
git add .
git commit -m "One folder per concept, and how we work"
git push
```

## What to remember

- **Red, Green, Refactor.** Write the test first, with values from the maths.
- **Three kinds of red: compiler, linker, test.** Read the message to know which one it is.
- **Green only proves what the test checks.** Break your code on purpose to find out what it checks.
- **Never compare doubles with `==`.**
- **The header says what, the cpp file says how.**
- **SOLID:** S applies today, and O, L, I and D come with the second shape.
- **AI types, you decide.** You must be able to explain every line.

## If something goes wrong

### The AI does more than the step asks

For example, it writes `vector.cpp` in step 2. Reject the change, or run `git restore .`, and ask again with "Only the test, as I asked". This is why you read every change before accepting it.

### The AI changes an expected value

Reject it. The numbers come from the maths, not from the code.

### A step goes wrong and you can't fix it

Go back to your last commit, and try the step again:

```bash
git restore .
git clean -fd src tests    # only if the step created a new file
```

If it goes wrong twice, take the code from the [reference files](/raytracer/the-vector-class/reference-files) and move on.

### In step 14, the test passes with ==

Your AI divided instead of scaling by `1 / length`. Write `return (1.0 / length()) * (*this);` by hand, and you'll see the failure.

### CMake says the cache is from a different directory

The AI built outside the container. See [the project setup](/raytracer/project-setup/step-by-step#cmake-says-the-cache-is-from-a-different-directory).
