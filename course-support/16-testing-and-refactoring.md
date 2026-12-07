> **Section:** REFERENCE | **Page 16/22:** Testing and refactoring | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/testing-and-refactoring

# Testing and refactoring

A test is only worth what it can catch. Most of the course's testing habits answer one question: how do you know that a green test proves something?

## Test-driven development

Write a test that fails, then the least code that makes it pass, then clean up while the tests stay green: **Red, Green, Refactor.** It's Kent Beck's method. It needs to know what you want: when you don't, [run a spike](https://learn.glassworks.tech/raytracer/engineering-glossary/discovery-and-requirements#spike) first.

- **In this course:** the Vector class, test by test, and every class after it. With an AI doing the typing, the test first matters even more: it says what you want before the code exists.
- **In industry:** the same loop with Jest, Vitest, JUnit or XCTest. Teams that don't practise TDD all the time still fix bugs this way: first a test that reproduces the bug, red, then the fix, green.

## See it fail

A test you have never seen fail proves nothing. Make it fail first, and for the right reason: a wrong value, not missing code.

- **In this course:** fail for the right reason, with an `add` that returns (0, 0, 0) on purpose. After the spike, where the tests came after the code, each one was seen failing by breaking the code by hand.
- **In industry:** a test file that the runner never picks up because it's misnamed, an `it.only` left behind, an `async` test that never waits for its assertion. All green, all useless. Seeing red once is the cheapest protection there is.

## Expected values come from the specification

The expected value in a test comes from what the code should do, never from running the code. In the course, the specification was the maths, worked out by hand.

- **In this course:** "the expected values come from the maths, never from running the code". The rule went into `AGENTS.md`, so that an AI asks before it changes an expected value.
- **In industry:** snapshot tests accepted with `jest -u` without being read record today's bugs as tomorrow's expected output. The acceptance criteria in a ticket, written before the code, are a feature's maths.

## Break it on purpose

Change the code by hand, in a small way, and check that a test fails. If none does, the hole is in your tests. Done by a tool, it's called mutation testing.

- **In this course:** z replaced by 0, still green, because every z in the test was 0. Then a break at almost every step, and on the reference pages, a table of changes and the tests that catch them.
- **In industry:** Stryker for JavaScript and TypeScript, PIT for Java, and mutmut for Python do this automatically. They change your code in hundreds of small ways, and list every change that no test noticed.

## Choose test values that catch mistakes

Round, symmetric examples hide bugs. Choose values where a likely mistake would give a different answer.

- **In this course:** a z that isn't 0. Only the off-centre sphere caught the missing square on the radius. Odd image sizes caught `5 / 2`. And shapes in both orders caught a scene that kept the first hit instead of the nearest.
- **In industry:** boundary values. A pagination test with 0, 1, 20 and 21 items when a page holds 20. A date test across a change to summer time. A form tested with the name "Zoë O'Brien", rather than "Test".

## Characterisation tests

Tests that record what code does today, rather than what it should do. The name is Michael Feathers'. They pin down existing code before you change it, and its bugs with it.

- **In this course:** tests after the code, after the spike. Asked to "write tests for Sphere", an AI describes the code, including the sphere behind the eye. So the expected values still came from the maths.
- **In industry:** before refactoring an old endpoint, record what it returns today for a set of requests, then refactor until the recordings match. It's also called golden master or approval testing, and it's how many internship tasks in an old codebase start.

## Tests as a specification

A test's name and its numbers tell the next developer what the code must do. Test names are documentation, and they go stale like any other.

- **In this course:** test names that still said `add` were renamed, and the reviews kept the numbers written out in each test, because "numbers in plain sight read like a specification".
- **In industry:** `it('refuses an expired coupon')` tells the next developer a business rule. `it('works')` tells them nothing. Many teams review test names as carefully as the code.

## Test helpers

A function shared by the tests, so that knowledge such as "how to compare two vectors" lives in one place. A balance: DRY, against tests you can read at a glance.

- **In this course:** `requireVectorsEqual`, extracted in the review of Vector, then moved where every test could use it. The AI argued that clarity matters more than DRY in tests: a fair position, and the call was yours.
- **In industry:** custom matchers, such as a Jest `toEqualMoney`, and test data factories that build a valid user in one line, so that every test doesn't repeat a dozen fields.

## A test that compares the code with itself

If the expected value is computed by the code under test, the test can't fail. **A test that compares the code with itself proves nothing.**

- **In this course:** Colour's own test doesn't use `requireColoursEqual`. If the constructor mixed up r and g, both sides would be wrong the same way, and the test would pass.
- **In industry:** a test that mocks the very function it's testing, or that builds its expected value by calling the code it checks. Reviewers look for both.

## Every branch earns a test

Each side of every `if` needs a test that would fail without it. Code written without a failing test first is where untested branches hide.

- **In this course:** the branch of `Sphere::hit` for a ray that starts inside the sphere had no test, and every test passed without it. The fix added one, then deleted the branch by hand to watch it fail.
- **In industry:** coverage reports in CI, from tools such as Istanbul, behind Jest's `--coverage`. Branch coverage counts both sides of every `if`, which line coverage doesn't. It's a number to read, not a target: covered code can still be badly tested.

## Refactoring

Changing the structure of code without changing what it does. The tests stay green, and no expected value changes.

- **In this course:** `add` replaced by `+`, with no number in the tests changed. Then moving files into folders, which is a refactor too, and every review's fixes.
- **In industry:** your editor's rename and extract-function commands. Martin Fowler's book *Refactoring* lists them by name. Kent Beck's advice, "make the change easy, then make the easy change", is how a feature in an old codebase often starts: a pull request that refactors, then the one that adds the feature.

## Introduce Parameter Object

A refactoring from Fowler's catalogue: values that always travel together become one object.

- **In this course:** the sphere and the sun's direction became a Scene.
- **In industry:** `createUser(name, email, age, role, team)` becomes `createUser(newUser)`, with a `NewUser` type. React's props are parameter objects.

## Acceptance criteria and conformance tests

When a result is right, written down before anyone checks it: the criteria, and the test cases that prove an implementation meets them. A conformance suite is a set of such tests that every implementation must pass.

- **In this course:** in week 2, every result is compared with a reference image, with the criteria the class writes in part 07 of the RFC, and on evaluation day, the reference is the median of all the renders.
- **In industry:** visual regression testing compares screenshots of a web page with a reference, within a tolerance: Playwright's `toHaveScreenshot`, Percy, Chromatic. And web browsers stay compatible because they all run one shared conformance suite, the web-platform-tests, against the same specifications.
