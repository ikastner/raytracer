> **Section:** NEW | **Page 28/43:** Step by step | **URL:** https://learn.glassworks.tech/raytracer/the-pinhole-spike/step-by-step

# Step by step

> **TL;DR**
> Twenty steps take your project from the Vector class to one pixel, coloured by Camera, Ray, Sphere and Colour, with tests that you have seen fail. First a spike on a branch, with no tests, to find out whether the classes fit together. Then you stabilise it: folders, tests, a function for the colour decision, a review, and a merge. If your result goes wrong and you can't fix it, compare with the [reference files](/raytracer/the-pinhole-spike/reference-files).

An AI's answer changes from one run to the next, so your code will not match ours word for word. Its names and the number of tests may differ. What must match is **what `make run` prints, and the kind of result of `make test`** at each step: green, a failing test, or a link error.

## Before you start

You need:

- **[The Vector class](/raytracer/the-vector-class/step-by-step), finished.** `Vector` is in `src/math/`, `requireVectorsEqual` is still in `tests/math/test_vector.cpp`, and `AGENTS.md` has the "How we work" and "Source layout" sections. `make test` passes, and everything is committed.
- **Your AI assistant, in a new session.** We used Claude, with the Sonnet model at Medium effort. Keep the same session until the end, because the rules in the first prompt must carry through.
- **A terminal in the dev container**, for `make run` and `make test`. The AI runs on your machine and only edits files.
- **Pen and paper**, for the maths in Part 3.

Set your assistant to ask before each edit. Two steps also ask it to run `git mv` and `git rm`: read each command before you allow it.

At every step, the same six moves:

1. Send the prompt.
2. Read what changed.
3. Predict what `make run` or `make test` will say.
4. Run it.
5. Read the message.
6. If it's green, or prints the right colour, commit.

During the spike there are no new tests, so you predict what `make run` prints instead.

## Part 1: From the domain model to classes

### Step 1: What each class holds, and does

In the domain model, each box says what it knows and what you can ask it. Those become fields and functions. Before you read on, take your domain model and, for each box, write down what it holds and which functions we need to colour **one** pixel. Only one: not a whole image.

<details>
<summary>What the class arrived at</summary>

| Class | Holds | Functions | Today? |
| --- | --- | --- | --- |
| **Vector** | x, y, z | `+ − t·v dot length normalised` | Done |
| **Colour** | r, g, b, from 0 to 1 | `r() g() b()` | Yes |
| **Ray** | origin, direction: Vectors | `origin() direction()` | Yes |
| **Sphere** | centre, radius, colour | `isHitBy(ray)`, `colour()` | Yes |
| **Camera** | eye, screen centre: Vectors | `rayThroughCentre()` | Yes, one pixel |
| **Image** | width, height, one colour per pixel | set a pixel, save | Not yet |

- **The names come from the client's words.** "We ask the sphere whether the ray hits it" becomes `sphere.isHitBy(ray)`.
- The model asks a ray "where are you at t?". To colour one pixel, a yes or a no from the sphere is enough, so Ray doesn't need it yet. **Nothing goes in until the code needs it.**
- The same goes for "and at which t?" on Sphere. Note it down: with two spheres, we'll need the nearest one.
- The camera gives "the ray for this pixel". Today there's only one pixel, at the centre of the screen.

</details>

The domain model left [two questions open](/raytracer/understanding-the-domain/#from-the-explanation-to-a-domain-model) that we can't write code without.

**Is a colour a Vector?** It's three numbers too. We made it **a class of its own**:

- Colours get mixed, kept between 0 and 1, and turned into 0 to 255 for an image file. A direction needs none of that, and a colour has no use for `dot` or `normalised`.
- With two classes, the compiler stops anyone adding a colour to a position.
- The same three numbers, but different knowledge. **DRY is about knowledge, not similar lines.**

It's a decision, not a fact. Make your own, and write it down in step 20.

**Who colours the pixel?** For now, `main`: it's the simplest place. We'll see whether it stays there.

## Part 2: A spike

### Step 2: The rules, and a branch

Should you start as you did for Vector, with Sphere's first test? What does `isHitBy` take, and what does it return? Does the camera give a ray, or a direction? You would be guessing: this time, the shape of the classes is the thing we don't know. So we run a spike first. The [chapter's introduction](/raytracer/the-pinhole-spike/#not-sure-where-to-go-find-out-first) explains what that is.

Write down the question and a time limit:

> Do the classes of our domain model fit together, to give the colour of one pixel?
> 
> 
> Time limit: 45 minutes, from the first prompt of Part 4.

Two of the spike's rules break what `AGENTS.md` says: no tests yet, and the new files go straight into `src/` instead of their concept folders. We break them on purpose, and the first prompt says so. A rule broken by accident is a bug. A rule broken on purpose, for a limited time, is a decision.

Work on a branch, so that throwing the spike away takes one command:

```bash
git switch -c spike-pinhole
```

## Part 3: The scene and the maths

### Step 3: The scene

We work in 3D: **x to the right, y up, z forward**. The camera looks along z.

- **The eye is at (0, 0, −1).**
- **The screen is at z = 0, with one pixel at its centre, (0, 0, 0).**
- The ray goes [from the eye through the pixel](/raytracer/understanding-the-domain/#where-each-ray-comes-from): D=pixel−eye=(0,0,1)D = \text{pixel} - \text{eye} = (0, 0, 1)D=pixel−eye=(0,0,1).
- **A red sphere, with centre (0, 0, 9) and radius 5.**

What colour is the pixel? And if the sphere moves 3 to the right? 6 to the right? Answer before you look at the figure.

![Three panels, seen from above, with x to the right and z up the page. In each, the eye is at (0, 0, −1), the screen at z = 0 with one pixel at its centre, and the ray goes up the z axis. A sphere of radius 5 has its centre at z = 9. With the centre at (0, 0, 9), the ray enters the sphere at t = 5 and leaves at t = 15, and the pixel is red. With the centre at (3, 0, 9), the ray enters at t = 6 and leaves at t = 14, and a right-angled triangle with sides 3, 4 and 5 joins the centre, the axis and the hit. With the centre at (6, 0, 9), the sphere is 6 from the axis, more than its radius, so the ray misses and the pixel is black.](/raytracer/assets/images/01-the-spike-scene-fd906b260a392995dc21aaae46f2536b.svg)

*Seen from above. y comes out of the page.*

### Step 4: The sphere in 3D, with vectors

The client [worked out a sphere in 2D](/raytracer/understanding-the-domain/#a-ray-meets-a-sphere), with numbers. The code needs it for any ray and any sphere, so we use letters instead, and the same steps. OOO is the ray's origin, DDD its direction, CCC the sphere's centre and rrr its radius.

1. A point PPP is on the sphere when the length of P−CP - CP−C is rrr. The length is hiding in the dot product: (P−C)⋅(P−C)=r2(P - C) \cdot (P - C) = r^2(P−C)⋅(P−C)=r2.
2. A point on the ray is P=O+t⋅DP = O + t \cdot DP=O+t⋅D. Write L=O−CL = O - CL=O−C, so that P−C=L+t⋅DP - C = L + t \cdot DP−C=L+t⋅D.
3. So (L+t⋅D)⋅(L+t⋅D)=r2(L + t \cdot D) \cdot (L + t \cdot D) = r^2(L+t⋅D)⋅(L+t⋅D)=r2. Expand it like (a+b)2(a + b)^2(a+b)2:

(D⋅D) t2+2 (D⋅L) t+(L⋅L−r2)=0(D \cdot D)\,t^2 + 2\,(D \cdot L)\,t + (L \cdot L - r^2) = 0(D⋅D)t2+2(D⋅L)t+(L⋅L−r2)=0

1. That's a quadratic equation in ttt, with a=D⋅Da = D \cdot Da=D⋅D, b=2 D⋅Lb = 2\,D \cdot Lb=2D⋅L and c=L⋅L−r2c = L \cdot L - r^2c=L⋅L−r2.
2. The discriminant is Δ=b2−4ac\Delta = b^2 - 4acΔ=b2−4ac. If it's negative, there's no solution, and the ray misses. Otherwise, t=−b±Δ2at = \dfrac{-b \pm \sqrt{\Delta}}{2a}t=2a−b±Δ​​.
3. A hit only counts if t>0t > 0t>0: [behind the ray's origin](/raytracer/understanding-the-domain/#the-ray) isn't on the ray.

Now our three positions. Here D=(0,0,1)D = (0, 0, 1)D=(0,0,1), so a=1a = 1a=1 every time. Here is the first row:

| Centre | L = O − C | b | c | Δ | t | Pixel |
| --- | --- | --- | --- | --- | --- | --- |
| (0, 0, 9) | (0, 0, −10) | −20 | 100 − 25 = 75 | 400 − 300 = 100 | 5 or 15 | red |
| (3, 0, 9) |  |  |  |  |  |  |
| (6, 0, 9) |  |  |  |  |  |  |

Work out the other two on paper before you open the answer.

<details>
<summary>Check your table</summary>

| Centre | L = O − C | b | c | Δ | t | Pixel |
| --- | --- | --- | --- | --- | --- | --- |
| (0, 0, 9) | (0, 0, −10) | −20 | 100 − 25 = 75 | 400 − 300 = 100 | 5 or 15 | red |
| (3, 0, 9) | (−3, 0, −10) | −20 | 109 − 25 = 84 | 400 − 336 = 64 | 6 or 14 | red |
| (6, 0, 9) | (−6, 0, −10) | −20 | 136 − 25 = 111 | 400 − 444 = −44 | none | black |

Check them on the figure. With t=5t = 5t=5, the point is (0,0,−1)+5⋅(0,0,1)=(0,0,4)(0, 0, -1) + 5 \cdot (0, 0, 1) = (0, 0, 4)(0,0,−1)+5⋅(0,0,1)=(0,0,4), the front of the sphere. With the sphere moved 3 to the right, t=6t = 6t=6 gives (0,0,5)(0, 0, 5)(0,0,5), and the 3-4-5 triangle appears: 3 across, 4 along the axis, and the radius 5. Moved 6 to the right, the sphere is 6 away from the axis, and its radius is only 5: it can't reach the ray.

</details>

**These are your predictions.** Keep the table next to you: you'll check each row in step 9.

## Part 4: The spike

Start the clock: 45 minutes.

### Step 5: Colour and Ray

Two small classes that only hold values. The first lines of the prompt set the rules for the session, with the two exceptions.

```text
This session is a spike: we want to find out whether the classes of our domain model fit together, by computing the colour of a single pixel. We are on a branch, and for this session only, there are two exceptions to AGENTS.md:
- no tests until I ask for them
- new files go directly in src/, not in concept folders
We'll fix both before merging. The other rules still apply: only do what I ask in each message, don't build or run anything (I run "make run" myself, in the container), and keep the C++ simple, because I am new to the language.

First, two small classes, each with a header and a cpp file, added to CMakeLists.txt:
- Colour holds three private doubles _r, _g and _b, from 0 to 1, readable through r(), g() and b()
- Ray holds two private Vectors _origin and _direction, readable through origin() and direction()
Each has a constructor that takes these values. Ray uses our Vector, from src/math/vector.h.
```

**Check:** four new files, directly in `src/`, and two more paths in `CMakeLists.txt`. No tests, and no folders. Colour has the same shape as Vector. Ray should look like this:

```cpp
// src/ray.h
#include "math/vector.h"

class Ray {
  public:
    Ray(const Vector& origin, const Vector& direction);

    Vector origin() const;
    Vector direction() const;

  private:
    Vector _origin;
    Vector _direction;
};

// src/ray.cpp
Ray::Ray(const Vector& origin, const Vector& direction)
    : _origin(origin), _direction(direction) {}
```

- **A class made of other objects.** A Ray holds two Vectors. That's called **composition**, and most of our classes will be built this way.
- `const Vector&` again: the caller's own Vector, read-only, not a copy.
- With Vector, `: _x(x)` was a habit. Here it's required. A Vector has no constructor without values, so `_origin` must be built with its value before the body of the constructor runs. Write `_origin = origin;` in the body instead, and it doesn't compile:

```text
error: no matching function for call to 'Vector::Vector()'
```

Run `make run`. You should still see:

```text
Hello, World!
```

`main` hasn't changed. But the build compiled the two new files, so they are at least valid C++.

### Step 6: Sphere

The sphere does the maths. Names are our decision, so the prompt gives the ones from step 4.

```text
Next, Sphere, with a header and a cpp file, added to CMakeLists.txt. Its constructor takes a centre, a radius and a Colour, kept in private fields _centre, _radius and _colour, and colour() returns the colour.
Its method isHitBy takes a Ray and returns true if the ray hits the sphere. Use the formula and the names from the maths, where O and D are the ray's origin and direction, and C is the centre:
- L = O - C
- a = D·D, b = 2 D·L, c = L·L - radius²
- discriminant = b² - 4ac
```

**Check** the code against step 4, line by line:

```cpp
bool Sphere::isHitBy(const Ray& ray) const {
    Vector O = ray.origin();
    Vector D = ray.direction();
    Vector C = _centre;

    Vector L = O - C;
    double a = D.dot(D);
    double b = 2.0 * D.dot(L);
    double c = L.dot(L) - _radius * _radius;

    double discriminant = b * b - 4.0 * a * c;
    return discriminant >= 0.0;
}
```

Every line is a line of the maths, written with the operators of Vector. That's what Vector was for.

Which step of the maths is missing? Step 6: t>0t > 0t>0. The prompt stopped at the discriminant, and the AI did what it was asked. The gap is in the prompt.

Read the AI's answer too. It may point out the gap itself, and then decide that it doesn't matter yet. In our rehearsals, it did in some runs, saying for example that it was "probably fine for a one-pixel spike", and said nothing in others. Is it right? Think of a sphere behind the eye. **An AI's warning is a lead, not a verdict.**

`>= 0` makes another choice for you: a ray that only touches the sphere counts as a hit.

Don't fix anything: it's a spike. **Start your spike notes:** "behind the eye?" and "touching?".

Run `make run`. You should still see `Hello, World!`.

### Step 7: Camera

```text
Next, Camera, with a header and a cpp file, added to CMakeLists.txt. Its constructor takes two Vectors, kept in private fields: _eye, and _screenCentre, the centre of its screen.
Its method rayThroughCentre returns the Ray that starts at the eye and goes through the centre of the screen, so its direction is screen centre - eye.
```

**Check:**

```cpp
Ray Camera::rayThroughCentre() const {
    return Ray(_eye, _screenCentre - _eye);
}
```

That's D=pixel−eyeD = \text{pixel} - \text{eye}D=pixel−eye, in one line. The direction isn't normalised. Here its length is 1 anyway, and the formula works with any length, because a=D⋅Da = D \cdot Da=D⋅D takes care of it.

Run `make run`. You should still see `Hello, World!`.

### Step 8: Wire it up

Now the client's chain, in `main`:

```text
Now wire it all up in src/main.cpp, replacing the greeting. Keep it flat, in main, with no new functions:
- a camera with its eye at (0, 0, -1) and the centre of its screen at (0, 0, 0)
- a red sphere with centre (0, 0, 9) and radius 5
- ask the camera for its ray, and ask the sphere whether the ray hits it
- the pixel takes the sphere's colour if it does, and black if it doesn't
- print the pixel's colour as (r, g, b), for example (1, 0, 0)
```

**Check:** the scene and the question are always the same. The choice comes in one of two forms, and our rehearsals produced both:

```cpp
int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0));
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    Ray ray = camera.rayThroughCentre();

    // Either an if...
    Colour pixel(0, 0, 0);
    if (sphere.isHitBy(ray)) {
        pixel = sphere.colour();
    }

    // ...or the same choice on one line.
    Colour pixel = sphere.isHitBy(ray) ? sphere.colour() : Colour(0, 0, 0);

    std::cout << "(" << pixel.r() << ", " << pixel.g() << ", " << pixel.b() << ")\n";
    return 0;
}
```

- Read it next to the client's words: camera, ray, sphere, colour. The domain model, in a dozen lines.
- With the `if`, `pixel = sphere.colour()` doesn't change the black Colour: the variable gets a different Colour. It's [the catch from the Vector class](/raytracer/the-vector-class/step-by-step#why-private-immutability).
- With `? :`, read "condition ? if true : if false". It reads like the client's sentence: a hit gives the sphere's colour, otherwise black.
- Your AI may point out that `greeting` is no longer used. Leave it for now.

Run `make run`:

```text
(1, 0, 0)
```

Red, as in the maths. That's your first pixel.

### Step 9: Move the sphere, by hand

No prompt. In `src/main.cpp`, change only the sphere's centre, and run `make run` after each change. Predict each result from your table first.

| Centre | Your table says | `make run` prints |
| --- | --- | --- |
| (3, 0, 9) | red, Δ = 64 | `(1, 0, 0)` |
| (6, 0, 9) | black, Δ = −44 | `(0, 0, 0)` |

Both right. **The spike has answered its question: yes, the classes fit together.** This is how a spike is tested: by hand, against predictions. Every row you just checked is a test you'll write later.

Now attack it. Where would you put the sphere to catch a bug? Look at your spike notes.

Put it **behind the eye, at (0, 0, −11)**, as far behind as the first sphere was in front. Work it out on paper first: L, b, c, Δ, then t.

![Seen from above. The eye is at (0, 0, −1) and the ray goes up the z axis, through the screen. A sphere of radius 5 with centre (0, 0, −11) is behind the eye. Extended backwards, as a dashed line, the ray would cross the sphere at t = −5 and t = −15. The discriminant is 100, so the equation has two solutions, but both are negative: the sphere is behind the eye, and the ray misses it.](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI2MDAiIGhlaWdodD0iMzk4IiB2aWV3Qm94PSIwIDAgNjAwIDM5OCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IlNlZW4gZnJvbSBhYm92ZS4gVGhlIGV5ZSBpcyBhdCAoMCwgMCwg4oiSMSkgYW5kIHRoZSByYXkgZ29lcyB1cCB0aGUgeiBheGlzLCB0aHJvdWdoIHRoZSBzY3JlZW4uIEEgc3BoZXJlIG9mIHJhZGl1cyA1IHdpdGggY2VudHJlICgwLCAwLCDiiJIxMSkgaXMgYmVoaW5kIHRoZSBleWUuIEV4dGVuZGVkIGJhY2t3YXJkcywgYXMgYSBkYXNoZWQgbGluZSwgdGhlIHJheSB3b3VsZCBjcm9zcyB0aGUgc3BoZXJlIGF0IHQgPSDiiJI1IGFuZCB0ID0g4oiSMTUuIFRoZSBkaXNjcmltaW5hbnQgaXMgMTAwLCBzbyB0aGUgZXF1YXRpb24gaGFzIHR3byBzb2x1dGlvbnMsIGJ1dCBib3RoIGFyZSBuZWdhdGl2ZTogdGhlIHNwaGVyZSBpcyBiZWhpbmQgdGhlIGV5ZSwgYW5kIHRoZSByYXkgbWlzc2VzIGl0LiI+CjxyZWN0IHdpZHRoPSI2MDAiIGhlaWdodD0iMzk4IiByeD0iMTAiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iI0JCQkJCQiIgc3Ryb2tlLXdpZHRoPSIyIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMzY0LjAiIHgyPSI1Ni4wIiB5Mj0iMjQuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iNzMuMCIgeTE9IjM2NC4wIiB4Mj0iNzMuMCIgeTI9IjI0LjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjkwLjAiIHkxPSIzNjQuMCIgeDI9IjkwLjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxMDcuMCIgeTE9IjM2NC4wIiB4Mj0iMTA3LjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxMjQuMCIgeTE9IjM2NC4wIiB4Mj0iMTI0LjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxNDEuMCIgeTE9IjM2NC4wIiB4Mj0iMTQxLjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxNTguMCIgeTE9IjM2NC4wIiB4Mj0iMTU4LjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxNzUuMCIgeTE9IjM2NC4wIiB4Mj0iMTc1LjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxOTIuMCIgeTE9IjM2NC4wIiB4Mj0iMTkyLjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIyMDkuMCIgeTE9IjM2NC4wIiB4Mj0iMjA5LjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIyMjYuMCIgeTE9IjM2NC4wIiB4Mj0iMjI2LjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIyNDMuMCIgeTE9IjM2NC4wIiB4Mj0iMjQzLjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIyNjAuMCIgeTE9IjM2NC4wIiB4Mj0iMjYwLjAiIHkyPSIyNC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMzY0LjAiIHgyPSIyNjAuMCIgeTI9IjM2NC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMzQ3LjAiIHgyPSIyNjAuMCIgeTI9IjM0Ny4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMzMwLjAiIHgyPSIyNjAuMCIgeTI9IjMzMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMzEzLjAiIHgyPSIyNjAuMCIgeTI9IjMxMy4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMjk2LjAiIHgyPSIyNjAuMCIgeTI9IjI5Ni4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMjc5LjAiIHgyPSIyNjAuMCIgeTI9IjI3OS4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMjYyLjAiIHgyPSIyNjAuMCIgeTI9IjI2Mi4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMjQ1LjAiIHgyPSIyNjAuMCIgeTI9IjI0NS4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMjI4LjAiIHgyPSIyNjAuMCIgeTI9IjIyOC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMjExLjAiIHgyPSIyNjAuMCIgeTI9IjIxMS4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMTk0LjAiIHgyPSIyNjAuMCIgeTI9IjE5NC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMTc3LjAiIHgyPSIyNjAuMCIgeTI9IjE3Ny4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMTYwLjAiIHgyPSIyNjAuMCIgeTI9IjE2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMTQzLjAiIHgyPSIyNjAuMCIgeTI9IjE0My4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMTI2LjAiIHgyPSIyNjAuMCIgeTI9IjEyNi4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iMTA5LjAiIHgyPSIyNjAuMCIgeTI9IjEwOS4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iOTIuMCIgeDI9IjI2MC4wIiB5Mj0iOTIuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iNTYuMCIgeTE9Ijc1LjAiIHgyPSIyNjAuMCIgeTI9Ijc1LjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjU2LjAiIHkxPSI1OC4wIiB4Mj0iMjYwLjAiIHkyPSI1OC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSI1Ni4wIiB5MT0iNDEuMCIgeDI9IjI2MC4wIiB5Mj0iNDEuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iNTYuMCIgeTE9IjI0LjAiIHgyPSIyNjAuMCIgeTI9IjI0LjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjU2LjAiIHkxPSI3NS4wIiB4Mj0iMjYwLjAiIHkyPSI3NS4wIiBzdHJva2U9IiM2RjZGNkYiIHN0cm9rZS13aWR0aD0iMS41IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjE1OC4wIiB5MT0iMzY0LjAiIHgyPSIxNTguMCIgeTI9IjI0LjAiIHN0cm9rZT0iIzZGNkY2RiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8dGV4dCB4PSI1Ni4wIiB5PSIzODMuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjQwMCI+4oiSNjwvdGV4dD4KPHRleHQgeD0iMTA3LjAiIHk9IjM4My4wIiBmb250LXNpemU9IjE0IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj7iiJIzPC90ZXh0Pgo8dGV4dCB4PSIxNTguMCIgeT0iMzgzLjAiIGZvbnQtc2l6ZT0iMTQiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI0MDAiPjA8L3RleHQ+Cjx0ZXh0IHg9IjIwOS4wIiB5PSIzODMuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjQwMCI+MzwvdGV4dD4KPHRleHQgeD0iMjYwLjAiIHk9IjM4My4wIiBmb250LXNpemU9IjE0IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj42PC90ZXh0Pgo8dGV4dCB4PSI0OS4wIiB5PSIzMzUuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9ImVuZCIgZm9udC13ZWlnaHQ9IjQwMCI+4oiSMTU8L3RleHQ+Cjx0ZXh0IHg9IjQ5LjAiIHk9IjI4NC4wIiBmb250LXNpemU9IjE0IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNDAwIj7iiJIxMjwvdGV4dD4KPHRleHQgeD0iNDkuMCIgeT0iMjMzLjAiIGZvbnQtc2l6ZT0iMTQiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJlbmQiIGZvbnQtd2VpZ2h0PSI0MDAiPuKIkjk8L3RleHQ+Cjx0ZXh0IHg9IjQ5LjAiIHk9IjE4Mi4wIiBmb250LXNpemU9IjE0IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNDAwIj7iiJI2PC90ZXh0Pgo8dGV4dCB4PSI0OS4wIiB5PSIxMzEuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9ImVuZCIgZm9udC13ZWlnaHQ9IjQwMCI+4oiSMzwvdGV4dD4KPHRleHQgeD0iNDkuMCIgeT0iODAuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9ImVuZCIgZm9udC13ZWlnaHQ9IjQwMCI+MDwvdGV4dD4KPHRleHQgeD0iNDkuMCIgeT0iMjkuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9ImVuZCIgZm9udC13ZWlnaHQ9IjQwMCI+MzwvdGV4dD4KPGNpcmNsZSBjbGFzcz0icyIgY3g9IjE1OC4wIiBjeT0iMjYyLjAiIHI9Ijg1LjAiIGZpbGw9IiNGRjAwMDAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIzIiBmaWxsLW9wYWNpdHk9IjAuMjgiLz4KPGNpcmNsZSBjbGFzcz0icyIgY3g9IjE1OC4wIiBjeT0iMjYyLjAiIHI9IjQuNSIgZmlsbD0iIzIyMjIyMiIvPgo8bGluZSBjbGFzcz0icyIgeDE9IjE1OC4wIiB5MT0iMTAxLjAiIHgyPSIxNTguMCIgeTI9IjM2NC4wIiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMyIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtZGFzaGFycmF5PSI3IDYiLz4KPGxpbmUgY2xhc3M9InMiIHgxPSIxNTguMCIgeTE9IjgzLjAiIHgyPSIxNTguMCIgeTI9IjM2LjAiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIzIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gY2xhc3M9InMiIHBvaW50cz0iMTU4LjAsMjQuMCAxNTIuMiwzNy4wIDE2My44LDM3LjAiIGZpbGw9IiNDNjI4MjgiLz4KPGxpbmUgY2xhc3M9InMiIHgxPSIxMjQuMCIgeTE9Ijc1LjAiIHgyPSIxOTIuMCIgeTI9Ijc1LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIzLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cmVjdCBjbGFzcz0icyIgeD0iMTQ5LjkiIHk9IjY2LjkiIHdpZHRoPSIxNi4yIiBoZWlnaHQ9IjE2LjIiIGZpbGw9IiMyMjIyMjIiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIi8+CjxwYXRoIGQ9Ik0xNDcuNSA5Mi4wIFExNTguMCA4MC40IDE2OC41IDkyLjAgUTE1OC4wIDEwMy42IDE0Ny41IDkyLjBaIiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+CjxjaXJjbGUgY3g9IjE1OC4wIiBjeT0iODkuNCIgcj0iMy41IiBmaWxsPSIjMjIyMjIyIi8+CjxjaXJjbGUgY2xhc3M9InMiIGN4PSIxNTguMCIgY3k9IjE3Ny4wIiByPSI2IiBmaWxsPSIjQzYyODI4Ii8+CjxjaXJjbGUgY2xhc3M9InMiIGN4PSIxNTguMCIgY3k9IjM0Ny4wIiByPSI2IiBmaWxsPSIjQzYyODI4Ii8+Cjx0ZXh0IHg9IjE3MC4wIiB5PSIxNjkuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iI0M2MjgyOCIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+dCA9IOKIkjU8L3RleHQ+Cjx0ZXh0IHg9IjE3MC4wIiB5PSIzMzkuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iI0M2MjgyOCIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+dCA9IOKIkjE1PC90ZXh0Pgo8dGV4dCB4PSIxNTguMCIgeT0iMjg5LjIiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj5DID0gKDAsIDAsIOKIkjExKTwvdGV4dD4KPHRleHQgeD0iMTQzLjAiIHk9Ijk3LjAiIGZvbnQtc2l6ZT0iMTYiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJlbmQiIGZvbnQtd2VpZ2h0PSI0MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj5leWU8L3RleHQ+Cjx0ZXh0IHg9IjE5Ny4xIiB5PSI5My4wIiBmb250LXNpemU9IjE2IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI0MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj5zY3JlZW48L3RleHQ+Cjx0ZXh0IHg9IjI1Ny4wIiB5PSI2OS4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+eDwvdGV4dD4KPHRleHQgeD0iMTQ5LjAiIHk9IjM4LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJlbmQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj56PC90ZXh0Pgo8dGV4dCB4PSIzMDAuMCIgeT0iMTQzLjAiIGZvbnQtc2l6ZT0iMTgiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPk8gPSAoMCwgMCwg4oiSMSksIEQgPSAoMCwgMCwgMSk8L3RleHQ+Cjx0ZXh0IHg9IjMwMC4wIiB5PSIxNzAuMCIgZm9udC1zaXplPSIxOCIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+TCA9IE8g4oiSIEMgPSAoMCwgMCwgMTApPC90ZXh0Pgo8dGV4dCB4PSIzMDAuMCIgeT0iMTk3LjAiIGZvbnQtc2l6ZT0iMTgiIGZpbGw9IiMxNTY1QzAiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPmEgPSAxLCBiID0gMjAsIGMgPSA3NTwvdGV4dD4KPHRleHQgeD0iMzAwLjAiIHk9IjIyNC4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI0MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj7OlCA9IDQwMCDiiJIgMzAwID0gMTAwPC90ZXh0Pgo8dGV4dCB4PSIzMDAuMCIgeT0iMjUxLjAiIGZvbnQtc2l6ZT0iMTgiIGZpbGw9IiMxNTY1QzAiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPnQgPSAo4oiSMjAgwrEgMTApIC8gMjwvdGV4dD4KPHRleHQgeD0iMzAwLjAiIHk9IjI3OC4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj50ID0g4oiSNSBvciB0ID0g4oiSMTU8L3RleHQ+Cjx0ZXh0IHg9IjMwMC4wIiB5PSIzMzIuMCIgZm9udC1zaXplPSIxOCIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+zpQg4omlIDAsIGJ1dCBib3RoIHQgJmx0OyAwOjwvdGV4dD4KPHRleHQgeD0iMzAwLjAiIHk9IjM1OS4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj5iZWhpbmQgdGhlIGV5ZSwgbWlzczwvdGV4dD4KPC9zdmc+Cg==)

- L=(0,0,10)L = (0, 0, 10)L=(0,0,10), b=20b = 20b=20, c=75c = 75c=75, and **Δ = 100, the same as in front**. bbb changed sign, and b2b^2b2 can't see it.
- **t=−5t = -5t=−5 or t=−15t = -15t=−15: both behind the eye. The pixel should be black.**

Read `isHitBy` again, predict, then change the centre to (0, 0, −11) and run `make run`:

```text
(1, 0, 0)
```

**Red. A bug, found by a test chosen from the maths.** The code only asks whether the line through the ray meets the sphere, not whether the sphere is in front. The first version in *Ray Tracing in One Weekend* has the same flaw, and the book says so.

Don't fix it: it's a spike. Add it to your notes: "behind the eye: red, should be black".

If you get `(0, 0, 0)`, your AI already checked ttt. Good: note it as handled. You'll still see the test fail in step 16, by breaking the code by hand.

If you have time, try (5, 0, 9). As in your table, c=125−25=100c = 125 - 25 = 100c=125−25=100, so Δ=400−400=0\Delta = 400 - 400 = 0Δ=400−400=0: the ray only touches the sphere. With `>= 0`, it prints `(1, 0, 0)`. Hit or miss is a definition here, not a calculation, and it decides one pixel at the very edge. Leave it in your notes.

Put the centre back to (0, 0, 9), and run `make run`. You should see `(1, 0, 0)`.

### Step 10: Spike notes, and commit

What did the spike teach you? Finish your notes before you open ours.

<details>
<summary>Our spike notes</summary>

- **Yes: Camera, Ray, Sphere and Colour fit together**, and the domain model holds
- **Colour is a class of its own**
- **Bug: a sphere behind the eye is hit**
- Touching counts as a hit, by accident
- `isHitBy` answers yes or no. With two spheres, we'll need "at which t"
- The decision "the sphere's colour, or black" is in `main`, where no test can reach it
- No tests, and the files aren't in their folders

</details>

**This list is what the spike produced.** The code was the way to get it. Keep the list: the rest of this page works through it.

Run `make test`. It's green, with the same tests as before: the Vector and greeting tests, untouched. Commit, on the branch:

```bash
git add .
git commit -m "Spike: the colour of one pixel"
```

The time limit is over.

## Part 5: Keep it or throw it away?

### Step 11: Decide

Keep it, or throw it away? Decide, with a reason.

- **Throw it away** is Extreme Programming's default. Spike code is written fast, with shortcuts and without tests. Writing it again test-first costs little, now that you know what you want.
- **Keep it** is what we did. The code is small, each class is one we would have written anyway, and we've read every line.

Keeping it means **spike and stabilise**: undo the two exceptions, folders and tests, before merging. The risk is that tests written after the code tend to agree with the code. Part 6 deals with that.

If you throw yours away, `git switch main` and `git branch -D spike-pinhole` delete it, and you write the classes again test-first, as for Vector. The rest of this page assumes you kept it.

### Step 12: The folders first

Your folder ADR says one folder per concept. Ray and Sphere go in `geometry/`, and Camera in `render/`. **Where does Colour go?**

Draw the arrows between folders. Sphere is in `geometry/`, and holds a Colour. Camera is in `render/`, and makes Rays. If Colour went in `render/`, next to the Image to come, you'd get `geometry/` → `render/` → `geometry/`: **a loop**.

**The arrows between folders go one way.** With a loop, neither folder can be built, tested or reused without the other. Our ADR left "one library per folder" for later, and a loop would rule it out. Robert C. Martin calls this the **acyclic dependencies principle**. So Colour gets a folder of its own:

```text
render/ ──→ geometry/ ──→ math/
               │
               └────────→ colour/
```

Your safety net is thin: the compiler, the tests you already have, and `make run` printing `(1, 0, 0)`. That's enough, because moving files doesn't change what the code does.

Our folder ADR is number 0006. If yours has another number, change it in the prompt:

```text
The spike answered its question, so we keep it and stabilise it, starting with the second exception. Move the new files to concept folders, as ADR 0006 says:
- ray and sphere go to src/geometry/
- camera goes to src/render/
- colour goes to src/colour/
In every file, include our headers by their path from src/, for example #include "geometry/ray.h", and update CMakeLists.txt. You may use git mv for the moves, so the history follows the files. Don't change any code.
```

**Check:** the includes in every moved file and in `main.cpp`, and the new paths in `CMakeLists.txt`. Nothing else has changed. If an include is still written `#include "ray.h"`, it compiles, because the header sits next to the file, but it breaks your ADR. In one of our rehearsals, the AI missed one. Ask for it.

Run `make run`: `(1, 0, 0)`. Run `make test`: green, with the same tests as before. Commit:

```bash
git add .
git commit -m "Move the spike's classes to their folders"
```

## Part 6: Tests after the code

Normally, the test comes first. This time, the code exists, and your AI has read it. Ask it to "write tests for Sphere", and you'll get tests that describe the code, bug included: nothing in the code suggests a sphere behind the eye. Tests that record what the code does, rather than what it should do, are called **characterisation tests**, a name from Michael Feathers. They're useful to pin down old code before you change it. They pin down its bugs too.

Two rules, then:

- **The expected values come from the maths, not from the code.** Same rule as for Vector.
- **See each test fail.** A test you have never seen fail proves nothing. This time, you'll break the code by hand.

The checks you did by hand in step 9 become tests. That's what they were.

### Step 13: One helper for all the tests

The Ray and Camera tests will compare Vectors, and `requireVectorsEqual` is in `test_vector.cpp`, marked `static`: visible in that file only. The tech lead's review of Vector said that every Ray and Sphere test would need it. **Now they do.**

```text
Now the first exception: tests. Every new test will need to compare vectors, so first move requireVectorsEqual and tolerance out of tests/math/test_vector.cpp, into tests/test_helpers.h and tests/test_helpers.cpp, a header and a cpp file like our classes. test_vector.cpp keeps no copy of them, and includes test_helpers.h instead. Add the cpp file to tests/CMakeLists.txt, and make tests/ an include folder for the tests, so that any test file can write #include "test_helpers.h". Don't change any test case.
```

**Check:**

```cpp
// tests/test_helpers.h
#pragma once

#include "math/vector.h"

extern const double tolerance;

void requireVectorsEqual(const Vector& actual, const Vector& expected);
```

- A header and a cpp file, the same split as our classes. `static` is gone, because other files must see the function.
- `extern const double tolerance;` says "this constant exists, and its value is in a cpp file", like a function declaration in a header. Defining the constant directly in the header works too.
- `tests/CMakeLists.txt` lists `test_helpers.cpp`, and has a `target_include_directories` line, so that `#include "test_helpers.h"` works from any folder under `tests/`.
- **`test_vector.cpp` keeps no copy.** In our rehearsals, with an earlier wording of this prompt, the AI copied the helper and left the original in place, and everything stayed green. A duplicate doesn't break a build: only reading finds it.

Run `make test`. It's green, with the same tests as before.

### Step 14: Colour, Ray and Camera

Simple classes, simple tests. The numbers are ours: a 3-4-5 direction for the second camera, so that you'd recognise it.

```text
Now tests for Colour, Ray and Camera: one test file per class, in the folder under tests/ that matches its folder under src/, each added to tests/CMakeLists.txt. Use requireVectorsEqual for vectors.
- Colour(1, 0.5, 0) gives back r 1, g 0.5 and b 0
- Ray((1, 2, 3), (3, 4, 0)) gives back origin (1, 2, 3) and direction (3, 4, 0)
- a camera with eye (0, 0, -1) and screen centre (0, 0, 0) gives a ray from (0, 0, -1) with direction (0, 0, 1)
- a camera with eye (1, 2, -1) and screen centre (4, 6, -1) gives a ray from (1, 2, -1) with direction (3, 4, 0)
Don't change anything in src/.
```

**Check:** three files, `tests/colour/test_colour.cpp`, `tests/geometry/test_ray.cpp` and `tests/render/test_camera.cpp`, with our numbers. Colour may be compared with `==`: nothing is calculated, and 0.5 is exact in binary.

Run `make test`. It's green straight away. From here on, the number of tests depends on how your AI splits them.

Green straight away: what does that prove? Nothing yet, because you've never seen these tests fail. Break the camera by hand. In `src/render/camera.cpp`, swap the subtraction:

```cpp
return Ray(_eye, _eye - _screenCentre);
```

Run `make test`. Both camera tests should fail:

```text
tests/test_helpers.cpp:11: FAILED:
  REQUIRE_THAT( actual.x(), WithinAbs(expected.x(), tolerance) )
with expansion:
  -3.0 is within 0.000000001 of 3.0
```

Caught: −3 instead of 3. The failure points at `test_helpers.cpp`, inside the helper, not at your test. The name of the test case is in the header above the failure: **read the name to know which test failed.**

Undo the swap, run `make test` again, and commit:

```bash
git add .
git commit -m "Test Colour, Ray and Camera"
```

### Step 15: Sphere

The three rows of your table become three tests.

```text
Now tests for Sphere, in the matching folder, with the ray of our camera: origin (0, 0, -1) and direction (0, 0, 1). The sphere has radius 5:
- with centre (0, 0, 9), the ray hits it
- with centre (3, 0, 9), the ray hits it
- with centre (6, 0, 9), the ray misses it
Also check that colour() gives back the sphere's colour. Don't change anything in src/.
```

**Check:** `REQUIRE(sphere.isHitBy(ray))` for the two hits, `REQUIRE_FALSE(sphere.isHitBy(ray))` for the miss, and the centres from your table.

Run `make test`. It's green straight away again.

Break it with a mistake anyone could make: forget the square on the radius. In `src/geometry/sphere.cpp`:

```cpp
double c = L.dot(L) - _radius;
```

Before you run it: which of the three tests will fail? Work out c and Δ for each centre, with rrr instead of r2r^2r2.

<details>
<summary>Check your answer</summary>

| Centre | c, with r instead of r² | Δ | Result |
| --- | --- | --- | --- |
| (0, 0, 9) | 100 − 5 = 95 | 400 − 380 = 20 | still a hit: passes |
| (3, 0, 9) | 109 − 5 = 104 | 400 − 416 = −16 | a miss: **fails** |
| (6, 0, 9) | 136 − 5 = 131 | 400 − 524 = −124 | still a miss: passes |

</details>

Run `make test`. One test fails, the sphere at (3, 0, 9):

```text
  REQUIRE( sphere.isHitBy(ray) )
with expansion:
  false
```

**Only the off-centre test catches it.** With only the first and last positions, this bug would be green. A test is only as good as its numbers, as you saw when you [broke Vector on purpose](/raytracer/the-vector-class/step-by-step#step-5-break-it-on-purpose). That's why we moved the sphere by 3, and not only by 6.

Undo it, run `make test`, and commit:

```bash
git add .
git commit -m "Test Sphere"
```

### Step 16: Behind the eye

The bug from your spike notes. This test comes from the maths, not from the code, and you know it should fail.

```text
In the maths, a hit only counts if t > 0, in front of the ray's origin. Add a test: with centre (0, 0, -11), behind the camera, the ray misses the sphere. Only the test.
```

Run `make test`:

```text
  REQUIRE_FALSE( sphere.isHitBy(ray) )
with expansion:
  !true
```

**Red, for the right reason.** `!true`: the test expected "not hit", and the code says hit. This time the red came first, so from here on, you're doing test-driven development again.

Check any numbers in your AI's answer against the figure of step 9. In one rehearsal, it said that the ray meets the sphere at t = −6 and t = −16. Those are the z values. Here t=z+1t = z + 1t=z+1, so t = −5 and −15.

```text
The test is right: the sphere is behind the ray's origin. Make it pass: as in the maths, compute the two solutions t = (-b ± √discriminant) / 2a, and count a hit only if one of them is greater than 0. Don't change the tests.
```

**Check:**

```cpp
    double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0) {
        return false;
    }

    double root = std::sqrt(discriminant);
    double t1 = (-b - root) / (2.0 * a);
    double t2 = (-b + root) / (2.0 * a);

    return t1 > 0.0 || t2 > 0.0;
```

- Steps 5 and 6 of the maths. `std::sqrt` needs `#include <cmath>`. Your AI may write `std::sqrt(discriminant)` twice instead of naming it `root`.
- The brackets in `(2.0 * a)` matter. Without them, C++ divides by 2, then multiplies by a. With a = 1 in all our tests, no test would notice.
- `t1 > 0 || t2 > 0`: if the eye were inside the sphere, `t1` would be negative and `t2` positive, and that counts as a hit. It's what "one of them" in the prompt means. Another choice, for your notes.

Run `make test`. It's green. Tick the bug in your spike notes.

If the new test was green straight away, your AI already checked ttt in step 6. Replace the last line by hand with `return discriminant >= 0.0;`, watch the test fail, and undo it. Skip the second prompt.

Commit:

```bash
git add .
git commit -m "A sphere behind the eye is not hit"
```

## Part 7: Out of main

### Step 17: trace, test first

One note left that needs code: the decision "the sphere's colour, or black" is in `main`, and no test can reach `main`. Move it into a function.

Where? A method of Sphere? The background colour isn't the sphere's business. A method of Camera? It sends rays, and doesn't know what's in the scene. So, a free function in `render/`: **`trace(ray, sphere)`**. It follows a ray into the scene, and returns the colour it sees. It's the word in ray *tracing*.

That answers "who colours the pixel?", for now. And we're back to test-driven development: the declaration and the test first.

```text
The decision "the sphere's colour if the ray hits it, black if it doesn't" is still in main.cpp, where no test can reach it. We'll move it into a function, test first.
Declare a function trace, which takes a Ray and a Sphere and returns a Colour, in src/render/trace.h. Then test it in tests/render/test_trace.cpp, with our camera's ray and a red sphere of radius 5:
- with centre (0, 0, 9), it gives red, (1, 0, 0)
- with centre (6, 0, 9), it gives black, (0, 0, 0)
Only the declaration and the tests: no implementation yet.
```

Predict: the compiler, the linker or a test? Run `make test`:

```text
undefined reference to `trace(Ray const&, Sphere const&)'
collect2: error: ld returned 1 exit status
```

The linker: a promise with no code behind it.

```text
Now implement trace in src/render/trace.cpp, and add it to CMakeLists.txt. Then use it in main.cpp, which still prints the pixel's colour.
```

**Check:**

```cpp
Colour trace(const Ray& ray, const Sphere& sphere) {
    if (sphere.isHitBy(ray)) {
        return sphere.colour();
    }
    return Colour(0, 0, 0);
}
```

In `main.cpp`, the choice is gone: `Colour pixel = trace(ray, sphere);`.

Run `make test`: green. Run `make run`: `(1, 0, 0)`. Commit:

```bash
git add .
git commit -m "Move the colour decision into trace"
```

## Part 8: Review and merge

### Step 18: What did the spike leave behind?

We wrote this code fast, on purpose. Before it goes into `main`, a tech lead reads it.

**Review it yourself first.** Read the classes, `main.cpp` and the tests against [SOLID, DRY and Clean Code](/raytracer/the-vector-class/step-by-step#step-15-the-principles), and look for what a spike leaves behind. Write down what you would change. Then ask:

```text
Act as the tech lead of this project. Review what we wrote today: Colour, Ray, Sphere, Camera, trace, main.cpp and their tests, against SOLID, DRY and Clean Code. It started as a spike, so look for what a spike leaves behind. Point to the exact lines. Don't invent problems. Don't change any code.
```

Compare its answer with yours, and check its line numbers and its claims. In two of our rehearsals, the review said that `trace` calls `isHitBy` twice. It calls it once. **A review can be wrong too.**

For each finding, decide: **fix, park or reject**, and say why.

<details>
<summary>What the class decided</summary>

| Finding | Decision | Why |
| --- | --- | --- |
| Tests check r, g and b one by one | **Fix** | The same knowledge as `requireVectorsEqual`: how to compare two colours |
| `greeting` is no longer used by `main` | **Fix** | The project setup's example has done its job. **No dead code** |
| The same ray written out in every test | Reject, or fix | Numbers in plain sight read like a specification. Your call |
| Sphere holds a Colour: geometry depends on appearance | Park | The client said "a sphere has a colour". When materials arrive, the colour moves |
| `isHitBy` computes t, then only says yes or no | Park | The second sphere will need the nearest t. Change it when a test needs it |
| Touching, and the eye inside the sphere, aren't tested | Park | The code decides them today, and no test does. Decide them when they matter, test first, and write the choice down |
| `trace` takes one concrete Sphere | Park | **O and D of SOLID arrive with the second shape** |
| `main` prints by hand, untested | Park | The pixel will go to an image file instead |
| `Colour(0, 0, 0)` has no name, like black or background | Park | Fine while only one place uses it |
| Nothing checks that colours are between 0 and 1, or that the eye isn't the screen centre | Park | A rule to decide with the client, not a tidy-up |
| No test with a direction longer than 1 | Park | True, but today only the sign of t matters. It will matter once `isHitBy` returns t |

A spike's leftovers are mostly decisions that nobody took. Each park is a decision postponed, with a reason, not forgotten.

</details>

### Step 19: Apply the fixes

Before you fix the colour checks, one question. `requireColoursEqual(actual, expected)` will read r, g and b from both colours. Should Colour's own test use it too?

No. That test checks `r()`, `g()` and `b()` themselves. If the constructor mixed up r and g, `Colour(1, 0.5, 0)` would be wrong on both sides, in the same way, and the test would pass. **A test that compares the code with itself proves nothing.** In one of our rehearsals, the AI used the helper there too, and then all the tests stayed green with r and g swapped. So the prompt says so:

```text
We'll fix two things now, and park the rest:
- add requireColoursEqual to tests/test_helpers, next to requireVectorsEqual, and use it wherever a test checks r, g and b one by one, except in tests/colour/test_colour.cpp: that test checks r(), g() and b() themselves, so it keeps comparing them with plain numbers
- greeting has done its job: delete greeting.h, greeting.cpp and test_greeting.cpp, and remove them from both CMakeLists.txt files. You may use git rm.
Don't change any expected value.
```

**Check:** the expected colours haven't changed, `test_colour.cpp` still compares with numbers, and `greeting` is gone from both `CMakeLists.txt` files.

Your AI may point out that an ADR still uses `greeting` as an example. Leave it: an accepted ADR records what you decided at the time, and its example still reads fine.

Run `make test`: green, with fewer tests, because the greeting's are gone. Run `make run`: `(1, 0, 0)`.

Now check that Colour's test still catches a mistake. In `src/colour/colour.cpp`, swap two fields in the constructor: `_r(g), _g(r)`. Run `make test`. Exactly one test should fail: Colour's. The Sphere and trace tests pass, because they compare a Colour with a Colour. Undo it, and commit:

```bash
git add .
git commit -m "Tech lead review: compare colours in one place, remove greeting"
```

### Step 20: Merge, and write your decisions down

Both exceptions are fixed: the files are in their folders, and every class has its tests.

```bash
git switch main
git merge spike-pinhole
```

Run `make test`: green.

Go back to your spike notes. Tick what's done, and circle what's parked. Then bring your project's documents up to date:

- **Your domain model** gets a **Colour** box, held by Sphere and by Image. And an answer, for now, to "who colours the pixel?": `trace`.
- **An ADR for Colour.** Is a colour a Vector, or a class of its own? Write the context, your decision, its consequences, and the option you didn't take. The [example ADR](/raytracer/the-vector-class/reference-files#an-example-adr) shows the expected length and tone.

Commit and push:

```bash
git add .
git commit -m "Colour ADR and domain model"
git push
```

## What to remember

- **When you don't know what to build, run a spike:** one question, a time limit, on a branch. **Its notes are the result. The code is a by-product.**
- **Tests written after the code need numbers from the maths, and each one must be seen failing.**
- **Choose test values that catch mistakes.** Only the off-centre sphere caught the missing square.
- **A test chosen from the maths found the bug.** Nothing in the code suggested a sphere behind the eye.
- **The arrows between folders go one way.**
- **A test that compares the code with itself proves nothing.**
- **SOLID:** still one shape, so O, L, I and D still wait for the second one.

## Questions you may have

- **Why x right, y up and z forward?** It's a choice, and a single ray doesn't care. With y up and z going away from the eye, this is a left-handed system. *Ray Tracing in One Weekend* looks along −z instead, which is right-handed. It will matter once pixel columns and rows are turned into x and y. Decide, and write it down in an ADR.
- **Why isn't the direction normalised?** Nothing needs it yet. The formula works with any length, because a=D⋅Da = D \cdot Da=D⋅D. With a direction of length 1, t is the distance from the eye, which will help later, to find the nearest hit.
- **Why doesn't Ray have `at(t)`?** Nothing calls it yet. It comes with the first test that needs a point on the ray.
- **Why doesn't Colour check that r, g and b are between 0 and 1?** We haven't decided what should happen when they aren't: clamp them, or refuse them? Lights will add colours past 1.
- **Why a branch, when I work alone?** So that throwing the spike away is one command, `git branch -D spike-pinhole`, and `main` only ever holds code you've decided to keep.
- **Isn't `trace` too small to be a function?** Its size isn't the point. It holds a decision that `main` held, and now that decision has tests. It will grow: the nearest of several spheres, then the sky.

## If something goes wrong

### The AI writes tests during the spike

Reject them. The first prompt said "no tests until I ask for them".

### The AI puts the spike's files in concept folders anyway

It followed `AGENTS.md` instead of the exception. Keep them. In step 12, still decide where Colour goes and draw the arrows, then check the folders instead of moving them.

### The AI refuses to break `AGENTS.md` or your ADR

That's the rule working. Answer that it's a spike on a branch, and that you'll fix both before merging.

### `make run` prints `1.000000` or `1 0 0`

Any readable format will do.

### `make run` prints `(0, 0, 0)` in step 8

Read `isHitBy` against step 4: the sign of L, the 2 in b, the 4 in Δ. Then check the camera's subtraction.

### `fatal error: test_helpers.h: No such file or directory`

The tests folder isn't an include folder. Ask for the `target_include_directories` line in `tests/CMakeLists.txt`.

### A hand break stays green

Check that the file is saved, and that you changed the line the tests go through. If your Sphere tests build their ray directly, breaking Camera doesn't affect them.

### In step 17, there's no link error

Your AI wrote `trace` already. Reject the change, or run `git restore .`, and ask for the declaration only.

### A step goes wrong and you can't fix it

Go back to your last commit, and try the step again:

```bash
git restore .
git clean -fd src tests    # only if the step created a new file
```

If it goes wrong twice, take the code from the [reference files](/raytracer/the-pinhole-spike/reference-files) and move on.

### CMake says the cache is from a different directory

The AI built outside the container. See [the project setup](/raytracer/project-setup/step-by-step#cmake-says-the-cache-is-from-a-different-directory).
