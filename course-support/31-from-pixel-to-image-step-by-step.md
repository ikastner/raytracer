> **Section:** NEW | **Page 31/43:** Step by step | **URL:** https://learn.glassworks.tech/raytracer/from-pixel-to-image/step-by-step

# Step by step

> **TL;DR**
> Twenty steps take your project from one pixel to a PNG file of a red sphere. First the maths of the pixel grid, on paper. Then, test first: an `Image`, a ray for every pixel, and a loop inside a loop. After that, you choose a library to save PNG files, record the choice in an ADR, and hide the library behind an interface of your own. A tech lead's review closes the session. If your result goes wrong and you can't fix it, compare with the [reference files](/raytracer/from-pixel-to-image/reference-files).

An AI's answer changes from one run to the next, so your code will not match ours word for word. Its names and the number of tests may differ. What must match is **the kind of result of `make test`** at each step (green, a failing test, or a link error), **what `make run` prints**, and **the picture**.

## Before you start

You need:

- **[The pinhole spike](/raytracer/the-pinhole-spike/step-by-step), finished and merged into `main`.** Camera has `rayThroughCentre()`, `trace` is in `src/render/`, `greeting` is gone, and `make run` prints `(1, 0, 0)`. `make test` passes, and everything is committed.
- **Your AI assistant, in a new session.** We used Claude, with the Sonnet model at Medium effort. Keep the same session until the end.
- **A terminal in the dev container**, for `make run` and `make test`. The AI runs on your machine and only edits files.
- **Internet access in the container.** Step 14 downloads a library from GitHub, as the project setup did for Catch2.
- **Pen and paper**, for the maths in Part 1.

Set your assistant to ask before each edit.

At every step, the same six moves:

1. Send the prompt.
2. Read what changed.
3. Predict what `make test` or `make run` will say.
4. Run it.
5. Read the message.
6. If it's green, commit.

## Part 1: The grid

### Step 1: Two ways to count

The client said: divide the screen into squares, and [look through the centre of each one](/raytracer/understanding-the-domain/#the-image). Our first screen has **5 columns and 3 rows**. It isn't square on purpose: a square grid hides any mix-up between width and height.

![The screen seen from the front: a grid 5 pixels wide and 3 high. Columns are numbered 0 to 4 from the left and rows 0 to 2 from the top. The x axis goes right and the y axis up, through the centre of the screen, so the pixel centres are at x = −2 to 2 and y = 1 to −1. Pixel (4, 0), top right, has its centre at (2, 1). Pixel (2, 1), in the middle, is at (0, 0). Pixel (0, 2), bottom left, is at (−2, −1).](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI2MjAiIGhlaWdodD0iMzgwIiB2aWV3Qm94PSIwIDAgNjIwIDM4MCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IlRoZSBzY3JlZW4gc2VlbiBmcm9tIHRoZSBmcm9udDogYSBncmlkIDUgcGl4ZWxzIHdpZGUgYW5kIDMgaGlnaC4gQ29sdW1ucyBhcmUgbnVtYmVyZWQgMCB0byA0IGZyb20gdGhlIGxlZnQgYW5kIHJvd3MgMCB0byAyIGZyb20gdGhlIHRvcC4gVGhlIHggYXhpcyBnb2VzIHJpZ2h0IGFuZCB0aGUgeSBheGlzIHVwLCB0aHJvdWdoIHRoZSBjZW50cmUgb2YgdGhlIHNjcmVlbiwgc28gdGhlIHBpeGVsIGNlbnRyZXMgYXJlIGF0IHggPSDiiJIyIHRvIDIgYW5kIHkgPSAxIHRvIOKIkjEuIFBpeGVsICg0LCAwKSwgdG9wIHJpZ2h0LCBoYXMgaXRzIGNlbnRyZSBhdCAoMiwgMSkuIFBpeGVsICgyLCAxKSwgaW4gdGhlIG1pZGRsZSwgaXMgYXQgKDAsIDApLiBQaXhlbCAoMCwgMiksIGJvdHRvbSBsZWZ0LCBpcyBhdCAo4oiSMiwg4oiSMSkuIj4KPHJlY3Qgd2lkdGg9IjYyMCIgaGVpZ2h0PSIzODAiIHJ4PSIxMCIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjQkJCQkJCIiBzdHJva2Utd2lkdGg9IjIiLz4KPGxpbmUgeDE9IjEyMC4wIiB5MT0iOTYuMCIgeDI9IjEyMC4wIiB5Mj0iMzQ4LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjIwNC4wIiB5MT0iOTYuMCIgeDI9IjIwNC4wIiB5Mj0iMzQ4LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjI4OC4wIiB5MT0iOTYuMCIgeDI9IjI4OC4wIiB5Mj0iMzQ4LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjM3Mi4wIiB5MT0iOTYuMCIgeDI9IjM3Mi4wIiB5Mj0iMzQ4LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjQ1Ni4wIiB5MT0iOTYuMCIgeDI9IjQ1Ni4wIiB5Mj0iMzQ4LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjU0MC4wIiB5MT0iOTYuMCIgeDI9IjU0MC4wIiB5Mj0iMzQ4LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjEyMC4wIiB5MT0iOTYuMCIgeDI9IjU0MC4wIiB5Mj0iOTYuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iMTIwLjAiIHkxPSIxODAuMCIgeDI9IjU0MC4wIiB5Mj0iMTgwLjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjEyMC4wIiB5MT0iMjY0LjAiIHgyPSI1NDAuMCIgeTI9IjI2NC4wIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxMjAuMCIgeTE9IjM0OC4wIiB4Mj0iNTQwLjAiIHkyPSIzNDguMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iMTIwLjAiIHkxPSIyMjIuMCIgeDI9IjU1OC4wIiB5Mj0iMjIyLjAiIHN0cm9rZT0iIzZGNkY2RiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjU2NC4wLDIyMi4wIDU1My4wLDIyNi45IDU1My4wLDIxNy4xIiBmaWxsPSIjNkY2RjZGIiBzdHJva2U9IiM2RjZGNkYiIHN0cm9rZS13aWR0aD0iMCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8dGV4dCB4PSI1NjQuMCIgeT0iMjQ0LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj54PC90ZXh0Pgo8bGluZSB4MT0iMzMwLjAiIHkxPSIzNDguMCIgeDI9IjMzMC4wIiB5Mj0iODIuMCIgc3Ryb2tlPSIjNkY2RjZGIiBzdHJva2Utd2lkdGg9IjEuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iMzMwLjAsNzYuMCAzMzQuOSw4Ny4wIDMyNS4xLDg3LjAiIGZpbGw9IiM2RjZGNkYiIHN0cm9rZT0iIzZGNkY2RiIgc3Ryb2tlLXdpZHRoPSIwIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+Cjx0ZXh0IHg9IjM0Mi4wIiB5PSI4NC4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj55PC90ZXh0Pgo8dGV4dCB4PSIxNjIuMCIgeT0iNTYuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjQwMCI+MDwvdGV4dD4KPHRleHQgeD0iMjQ2LjAiIHk9IjU2LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI0MDAiPjE8L3RleHQ+Cjx0ZXh0IHg9IjMzMC4wIiB5PSI1Ni4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj4yPC90ZXh0Pgo8dGV4dCB4PSI0MTQuMCIgeT0iNTYuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjQwMCI+MzwvdGV4dD4KPHRleHQgeD0iNDk4LjAiIHk9IjU2LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI0MDAiPjQ8L3RleHQ+Cjx0ZXh0IHg9IjEwNi4wIiB5PSIxNDMuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzZGNkY2RiIgdGV4dC1hbmNob3I9ImVuZCIgZm9udC13ZWlnaHQ9IjQwMCI+MDwvdGV4dD4KPHRleHQgeD0iMTA2LjAiIHk9IjIyNy4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNDAwIj4xPC90ZXh0Pgo8dGV4dCB4PSIxMDYuMCIgeT0iMzExLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiM2RjZGNkYiIHRleHQtYW5jaG9yPSJlbmQiIGZvbnQtd2VpZ2h0PSI0MDAiPjI8L3RleHQ+Cjx0ZXh0IHg9IjEwNi4wIiB5PSI1Ni4wIiBmb250LXNpemU9IjEzIiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNDAwIj5yb3cgXCBjb2x1bW48L3RleHQ+Cjx0ZXh0IHg9IjE2Mi4wIiB5PSIzNzAuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjQwMCI+4oiSMjwvdGV4dD4KPHRleHQgeD0iMjQ2LjAiIHk9IjM3MC4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj7iiJIxPC90ZXh0Pgo8dGV4dCB4PSIzMzAuMCIgeT0iMzcwLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMxNTY1QzAiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI0MDAiPjA8L3RleHQ+Cjx0ZXh0IHg9IjQxNC4wIiB5PSIzNzAuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjQwMCI+MTwvdGV4dD4KPHRleHQgeD0iNDk4LjAiIHk9IjM3MC4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj4yPC90ZXh0Pgo8dGV4dCB4PSI1ODQuMCIgeT0iMTQzLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMxNTY1QzAiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+MTwvdGV4dD4KPHRleHQgeD0iNTg0LjAiIHk9IjIyNy4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI0MDAiPjA8L3RleHQ+Cjx0ZXh0IHg9IjU4NC4wIiB5PSIzMTEuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIj7iiJIxPC90ZXh0Pgo8dGV4dCB4PSI1ODQuMCIgeT0iMzcwLjAiIGZvbnQtc2l6ZT0iMTMiIGZpbGw9IiMxNTY1QzAiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+eCwgeTwvdGV4dD4KPGNpcmNsZSBjeD0iMTYyLjAiIGN5PSIxMzguMCIgcj0iNCIgZmlsbD0iIzIyMjIyMiIvPgo8Y2lyY2xlIGN4PSIyNDYuMCIgY3k9IjEzOC4wIiByPSI0IiBmaWxsPSIjMjIyMjIyIi8+CjxjaXJjbGUgY3g9IjMzMC4wIiBjeT0iMTM4LjAiIHI9IjQiIGZpbGw9IiMyMjIyMjIiLz4KPGNpcmNsZSBjeD0iNDE0LjAiIGN5PSIxMzguMCIgcj0iNCIgZmlsbD0iIzIyMjIyMiIvPgo8Y2lyY2xlIGN4PSI0OTguMCIgY3k9IjEzOC4wIiByPSI0IiBmaWxsPSIjMjIyMjIyIi8+CjxjaXJjbGUgY3g9IjE2Mi4wIiBjeT0iMjIyLjAiIHI9IjQiIGZpbGw9IiMyMjIyMjIiLz4KPGNpcmNsZSBjeD0iMjQ2LjAiIGN5PSIyMjIuMCIgcj0iNCIgZmlsbD0iIzIyMjIyMiIvPgo8Y2lyY2xlIGN4PSIzMzAuMCIgY3k9IjIyMi4wIiByPSI0IiBmaWxsPSIjMjIyMjIyIi8+CjxjaXJjbGUgY3g9IjQxNC4wIiBjeT0iMjIyLjAiIHI9IjQiIGZpbGw9IiMyMjIyMjIiLz4KPGNpcmNsZSBjeD0iNDk4LjAiIGN5PSIyMjIuMCIgcj0iNCIgZmlsbD0iIzIyMjIyMiIvPgo8Y2lyY2xlIGN4PSIxNjIuMCIgY3k9IjMwNi4wIiByPSI0IiBmaWxsPSIjMjIyMjIyIi8+CjxjaXJjbGUgY3g9IjI0Ni4wIiBjeT0iMzA2LjAiIHI9IjQiIGZpbGw9IiMyMjIyMjIiLz4KPGNpcmNsZSBjeD0iMzMwLjAiIGN5PSIzMDYuMCIgcj0iNCIgZmlsbD0iIzIyMjIyMiIvPgo8Y2lyY2xlIGN4PSI0MTQuMCIgY3k9IjMwNi4wIiByPSI0IiBmaWxsPSIjMjIyMjIyIi8+CjxjaXJjbGUgY3g9IjQ5OC4wIiBjeT0iMzA2LjAiIHI9IjQiIGZpbGw9IiMyMjIyMjIiLz4KPGNpcmNsZSBjeD0iNDk4LjAiIGN5PSIxMzguMCIgcj0iNyIgZmlsbD0iI0M2MjgyOCIvPgo8dGV4dCB4PSI0OTguMCIgeT0iMTI0LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj4oNCwgMCk8L3RleHQ+Cjx0ZXh0IHg9IjQ5OC4wIiB5PSIxNjUuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPigyLCAxKTwvdGV4dD4KPGNpcmNsZSBjeD0iMzMwLjAiIGN5PSIyMjIuMCIgcj0iNyIgZmlsbD0iI0M2MjgyOCIvPgo8dGV4dCB4PSIzMzAuMCIgeT0iMjA4LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj4oMiwgMSk8L3RleHQ+Cjx0ZXh0IHg9IjMzMC4wIiB5PSIyNDkuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPigwLCAwKTwvdGV4dD4KPGNpcmNsZSBjeD0iMTYyLjAiIGN5PSIzMDYuMCIgcj0iNyIgZmlsbD0iI0M2MjgyOCIvPgo8dGV4dCB4PSIxNjIuMCIgeT0iMjkyLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj4oMCwgMik8L3RleHQ+Cjx0ZXh0IHg9IjE2Mi4wIiB5PSIzMzMuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPijiiJIyLCDiiJIxKTwvdGV4dD4KPC9zdmc+Cg==)

*The screen seen from the front. In black, how the image counts. In blue, where each centre is in the world.*

There are two ways to count here:

- **The image counts from the top left.** Columns go to the right and rows go down, like text on a page, and like every image file.
- **The world counts from the centre of the screen.** x goes to the right, and **y goes up**.

Rows go down and y goes up: one of the two has to be turned round.

This is where the coordinate system from [the spike](/raytracer/the-pinhole-spike/step-by-step#questions-you-may-have) starts to matter. We use **x to the right, y up, z forward, and pixels counted from the top left**.

### Step 2: The formula

Work it out on paper, one question at a time, and check each answer on the figure.

1. Counted in pixels from the top left, where is the centre of pixel (column, row)? Half a pixel in: (column+0.5, row+0.5)(\text{column} + 0.5,\ \text{row} + 0.5)(column+0.5, row+0.5).
2. Counted from the centre of the screen? Take off half the image: column+0.5−width2\text{column} + 0.5 - \dfrac{\text{width}}{2}column+0.5−2width​. For column 4: 4.5−2.5=24.5 - 2.5 = 24.5−2.5=2.
3. And y? Rows go down and y goes up, so turn it round: height2−row−0.5\dfrac{\text{height}}{2} - \text{row} - 0.52height​−row−0.5. For row 0: 1.5−0.5=11.5 - 0.5 = 11.5−0.5=1.
4. How big is a pixel, in the world? On our screen, 1. In general, the screen's width shared between the pixels: s=screen widthwidths = \dfrac{\text{screen width}}{\text{width}}s=widthscreen width​.

Put together:

x=(column+0.5−width2)×sy=(height2−row−0.5)×sx = \left(\text{column} + 0.5 - \frac{\text{width}}{2}\right) \times s
\qquad
y = \left(\frac{\text{height}}{2} - \text{row} - 0.5\right) \times sx=(column+0.5−2width​)×sy=(2height​−row−0.5)×s
The pixel's centre is at screen centre+(x,y,0)\text{screen centre} + (x, y, 0)screen centre+(x,y,0), and the ray goes [from the eye through it](/raytracer/understanding-the-domain/#where-each-ray-comes-from): D=point−eyeD = \text{point} - \text{eye}D=point−eye.

Take the camera from the spike, with its eye at (0, 0, −1) and its screen centre at (0, 0, 0), and give its screen a width of 5, so that a pixel is 1 across. Fill in the table for the three red dots of the figure:

| Pixel | x | y | Point on the screen | D = point − eye |
| --- | --- | --- | --- | --- |
| (2, 1), centre |  |  |  |  |
| (4, 0), top right |  |  |  |  |
| (0, 2), bottom left |  |  |  |  |

<details>
<summary>Check your table</summary>

| Pixel | x | y | Point on the screen | D = point − eye |
| --- | --- | --- | --- | --- |
| (2, 1), centre | 0 | 0 | (0, 0, 0) | (0, 0, 1): the spike's ray |
| (4, 0), top right | 2 | 1 | (2, 1, 0) | (2, 1, 1) |
| (0, 2), bottom left | −2 | −1 | (−2, −1, 0) | (−2, −1, 1) |

</details>

**These are your first tests.** Keep the table next to you.

A screen 5 wide, 1 away from the eye, is a very wide lens. It gives whole numbers for the tests. The real picture, in step 17, uses a screen 2 wide.

The screen stays parallel to x and y, so this camera can only look along z. Turning it takes more vector maths, for later.

### Step 3: A loop inside a loop

One ray per pixel. How do you visit every square of the grid, in the order you'd read them?

```text
for each row, from the top
    for each column, from the left
        ray = the ray through (column, row)
        pixel (column, row) = trace(ray, sphere)
```

That's **a loop inside a loop**. The inner loop runs all the way through for every turn of the outer one: 3 rows of 5 columns make 15 rays. Rows outside and columns inside give the same order as text, and as a PNG file, which stores the image row by row from the top.

How many rays for an image of 400 × 300? For a 4K frame, 3840 × 2160? For a film of 130,000 frames?

<details>
<summary>Check your answers</summary>

120,000. Over 8 million. About a million million, before any reflection.

</details>

Now, which pixels will be red? Move the spike's sphere closer, so that it covers more than one pixel: **centre (0, 0, 6), radius 5**. Use [the six steps of the spike](/raytracer/the-pinhole-spike/step-by-step#step-4-the-sphere-in-3d-with-vectors), with O=(0,0,−1)O = (0, 0, -1)O=(0,0,−1).

Here L=O−C=(0,0,−7)L = O - C = (0, 0, -7)L=O−C=(0,0,−7). Every direction ends with a z of 1, so b=2 D⋅L=−14b = 2\,D \cdot L = -14b=2D⋅L=−14 for every pixel, and c=L⋅L−r2=49−25=24c = L \cdot L - r^2 = 49 - 25 = 24c=L⋅L−r2=49−25=24. Only a=D⋅Da = D \cdot Da=D⋅D changes, and Δ=196−96a\Delta = 196 - 96aΔ=196−96a. Here is the first row:

| Pixel | D | a | Δ | t | Colour |
| --- | --- | --- | --- | --- | --- |
| (2, 1) | (0, 0, 1) | 1 | 100 | 2 or 12 | red |
| (3, 1) |  |  |  |  |  |
| (3, 0) |  |  |  |  |  |
| (4, 1) |  |  |  |  |  |

Fill in the other three before you look at the figure.

![Left: seen from above, x across and z up the page. The eye is at (0, 0, −1) and the screen at z = 0. A sphere of radius 5 has its centre C at (0, 0, 6). The ray through the centre pixel goes straight up and enters the sphere at t = 2. The ray through x = 1 has direction (1, 0, 1): it enters at t = 3, at (3, 0, 2), and leaves at t = 4, at (4, 0, 3). A right-angled triangle with sides 3, 4 and 5 joins C to the first hit. The ray through x = 2 misses. On the screen, the middle row is black, red, red, red, black. Right: the whole 5 by 3 image from the front. The red pixels make a plus: the middle column and the middle row. The ten other pixels are black.](/raytracer/assets/images/02-the-plus-6d1dce55fe1a27a1ae1a15c53fd7d176.svg)

*Left: seen from above, y comes out of the page. Right: the image, from the front.*

<details>
<summary>Check your table</summary>

| Pixel | D | a | Δ | t | Colour |
| --- | --- | --- | --- | --- | --- |
| (2, 1) | (0, 0, 1) | 1 | 100 | 2 or 12 | red |
| (3, 1) | (1, 0, 1) | 2 | 4 | 3 or 4 | red |
| (3, 0) | (1, 1, 1) | 3 | −92 | none | black |
| (4, 1) | (2, 0, 1) | 5 | −284 | none | black |

With t=3t = 3t=3, the point is (0,0,−1)+3⋅(1,0,1)=(3,0,2)(0, 0, -1) + 3 \cdot (1, 0, 1) = (3, 0, 2)(0,0,−1)+3⋅(1,0,1)=(3,0,2), and (3,0,2)−C=(3,0,−4)(3, 0, 2) - C = (3, 0, -4)(3,0,2)−C=(3,0,−4): the 3-4-5 triangle again. With t=4t = 4t=4, it's (4,0,3)(4, 0, 3)(4,0,3): 4, 3 and 5.

Δ≥0\Delta \ge 0Δ≥0 only when a≤2a \le 2a≤2: the centre and its four neighbours. **A plus.**

</details>

**That's the test for the loop.** Keep it next to you too.

## Part 2: An image

### Step 4: Where it lives, and its tests

Where does `Image` go? The domain model put it next to the camera, in `render/`. But think about who will use it: the camera fills it, and whatever saves the file reads it. A file saver has no use for a camera. So, as Colour in the spike, Image gets a folder of its own: **`image/`**.

```text
render/ ──→ image/ ──→ colour/
output/ ──→ image/
```

`output/` comes in Part 6. Nothing points back.

```text
In this session, we go from one pixel to a whole image. AGENTS.md still applies: tests first, one small step at a time, simple C++, and you don't build or run anything.
First, Image: a width, a height and one Colour per pixel. Pixels are counted from the top left: column 0 is on the left, and row 0 is at the top. Every pixel starts black.
Declare the class Image in src/image/image.h. Its constructor takes the width and the height, and it has width(), height(), pixel(column, row), which returns that pixel's Colour, and setPixel(column, row, colour). Then test it in tests/image/test_image.cpp, added to tests/CMakeLists.txt, with an image 5 wide and 3 high:
- its width is 5 and its height is 3
- every pixel is black
- after setting pixel (4, 0) to red, that pixel is red and every other pixel is still black
Compare colours with requireColoursEqual. Only the header and the tests: no implementation yet.
```

**Check:** the header uses `int` for the sizes, and has three private fields: `_width`, `_height` and a `std::vector<Colour>`. The tests look like this:

```cpp
TEST_CASE("setting a pixel changes only that pixel", "[image]") {
    Image image(5, 3);

    image.setPixel(4, 0, Colour(1, 0, 0));

    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {
            if (column == 4 && row == 0) {
                requireColoursEqual(image.pixel(column, row), Colour(1, 0, 0));
            } else {
                requireColoursEqual(image.pixel(column, row), Colour(0, 0, 0));
            }
        }
    }
}
```

- **The first loop inside a loop is in a test.** Read it as in step 3: every row, and in each row, every column.
- A `std::vector<Colour>` is a list that knows its own size, like an array in TypeScript.
- "Every other pixel is still black" checks that `setPixel` doesn't spill onto a neighbour.

Predict: the compiler, the linker or a test? Run `make test`:

```text
undefined reference to `Image::Image(int, int)'
undefined reference to `Image::width() const'
undefined reference to `Image::setPixel(int, int, Colour const&)'
collect2: error: ld returned 1 exit status
```

The linker: promises, with no code behind them yet.

### Step 5: The pixels in a row

```text
Now implement Image in src/image/image.cpp, and add it to CMakeLists.txt. Keep the pixels in one std::vector<Colour>, row after row from the top, in a private field _pixels, next to _width and _height.
```

**Check:**

```cpp
Image::Image(int width, int height)
    : _width(width), _height(height), _pixels(width * height, Colour(0, 0, 0)) {}

Colour Image::pixel(int column, int row) const {
    return _pixels[row * _width + column];
}
```

- `_pixels(width * height, Colour(0, 0, 0))` makes 15 copies of black. It has to be in the list before the body, because Colour has no constructor without values: [the same reason as Ray's fields](/raytracer/the-pinhole-spike/step-by-step#step-5-colour-and-ray).
- **`row * _width + column`.** Draw the 15 squares in one line: row 0 is squares 0 to 4, and row 1 is squares 5 to 9. Pixel (4, 0) is square 4, and pixel (2, 1) is square 1×5+2=71 \times 5 + 2 = 71×5+2=7.
- Could Image keep its pixels column by column instead? Yes, and no test would notice. Nobody outside Image can tell how it stores them. **That's encapsulation**: the order is Image's business.
- Nothing checks that a column and row are inside the image. Your AI may say so. Leave it for the review.

Run `make test`. It's green. Commit:

```bash
git add .
git commit -m "Image: one colour per pixel"
```

## Part 3: A ray for every pixel

### Step 6: The screen gets a width

The formula needs one number the camera doesn't have yet: the width of its screen.

```text
To give a ray for every pixel, the camera needs the size of its screen. Add a third parameter to Camera's constructor, screenWidth, the width of the screen in the same units as the eye and the screen centre, kept in a private field _screenWidth. Update every place that builds a Camera, in main.cpp and in the tests, with a screen width of 2. Change nothing else.
```

**Check:** a third field, and `, 2)` added in `main.cpp` and in the two camera tests from the spike.

Your editor may underline `_screenWidth` as unused. That's clangd, which warns about unused private fields. The compiler in the container doesn't, and the next step uses it.

Run `make test`: green, with the same tests. Run `make run`: `(1, 0, 0)`. Commit.

### Step 7: The grid, as tests

The numbers are the ones from your table in step 2.

```text
Declare a method rayThroughPixel(column, row, width, height) in Camera: the ray from the eye through the centre of pixel (column, row), in an image width pixels wide and height pixels high that covers the whole screen. Then test it in tests/render/test_camera.cpp, with the grid from the maths: eye (0, 0, -1), screen centre (0, 0, 0), screen width 5, and an image 5 wide and 3 high. Every ray starts at the eye, and:
- pixel (2, 1), in the centre, has direction (0, 0, 1)
- pixel (4, 0), top right, has direction (2, 1, 1)
- pixel (0, 2), bottom left, has direction (-2, -1, 1)
Only the declaration and the tests: no implementation yet.
```

**Check:** `Ray rayThroughPixel(int column, int row, int width, int height) const;` in `camera.h`, and three or four tests with your table's numbers.

The camera knows the eye and the window. **How many pixels the picture has is the caller's choice**: 5 × 3 in a test, 400 × 300 in `main`. Four `int`s in a row are easy to swap, though. Note it for the review.

Run `make test`:

```text
undefined reference to `Camera::rayThroughPixel(int, int, int, int) const'
collect2: error: ld returned 1 exit status
```

### Step 8: The formula, in code

```text
Now implement rayThroughPixel, with the formula from the maths:
- pixel size = screen width / width
- x = (column + 0.5 - width / 2) × pixel size
- y = (height / 2 - row - 0.5) × pixel size
- the pixel's centre is screen centre + (x, y, 0), and the direction is that point - eye
```

**Check** it against step 2:

```cpp
Ray Camera::rayThroughPixel(int column, int row, int width, int height) const {
    double pixelSize = _screenWidth / width;
    double x = (column + 0.5 - width / 2.0) * pixelSize;
    double y = (height / 2.0 - row - 0.5) * pixelSize;
    Vector pixelCentre = _screenCentre + Vector(x, y, 0);
    return Ray(_eye, pixelCentre - _eye);
}
```

Every line is a line of the maths. The prompt said `width / 2`, and the code says `width / 2.0`. Why? Step 9 answers it.

Run `make test`. It's green. From here on, the number of tests depends on how your AI splits them.

### Step 9: Break it, twice

Green straight away: what can these tests catch? Find out by breaking the code by hand, one change at a time.

**Forget to turn y round.** In `src/render/camera.cpp`, write the y line like this:

```cpp
double y = (row + 0.5 - height / 2.0) * pixelSize;
```

Which tests will fail? Use your table. Then run `make test`. Two fail, the top right and the bottom left:

```text
tests/test_helpers.cpp:12: FAILED:
  REQUIRE_THAT( actual.y(), WithinAbs(expected.y(), tolerance) )
with expansion:
  -1.0 is within 0.000000001 of 1.0
```

The centre passes, because its y is 0 either way. **Only an off-centre pixel catches it**, as only the off-centre sphere caught the missing square in the spike. Undo it.

**Divide by 2, not 2.0.** Change the x line only:

```cpp
double x = (column + 0.5 - width / 2) * pixelSize;
```

In TypeScript, 5 / 2 is 2.5. Does anything change here? Run `make test`. The three direction tests fail. The centre's says:

```text
with expansion:
  0.5 is within 0.000000001 of 0.0
```

**In C++, an int divided by an int is an int: 5 / 2 is 2.** The 0.5 is lost. Writing `2.0` makes it a division of doubles.

And with an image 4 wide? 4 / 2 is exactly 2, so nothing would fail. **That's why our test image has odd sizes.**

Undo it, run `make test`, and commit:

```bash
git add .
git commit -m "A ray through every pixel"
```

## Part 4: The loop

### Step 10: The plus, as a test

The plus from step 3 becomes the test.

```text
Next, the loop. Declare a method render(sphere, width, height) in Camera. It returns an Image of that size, where each pixel has the colour that trace gives for the ray through it. Then test it with the grid from the maths and a red sphere with centre (0, 0, 6) and radius 5:
- the image is 5 wide and 3 high
- the red pixels make a plus: (2, 0), (1, 1), (2, 1), (3, 1) and (2, 2)
- the other ten pixels are black
Only the declaration and the tests: no implementation yet.
```

**Check:** `Image render(const Sphere& sphere, int width, int height) const;`, with `camera.h` now including `geometry/sphere.h` and `image/image.h`. The plus test loops over the 15 pixels, like Image's.

Your AI may check the plus with the maths, as ours did: "it hits the sphere when x² + y² ≤ 1.04". It's the same as a≤2a \le 2a≤2 in your table.

In the spike, `trace` stayed out of Camera because the camera doesn't know the scene. Is `render` different? It doesn't keep the sphere: it's given one, renders it, and forgets it. Note it for the review.

Run `make test`:

```text
undefined reference to `Camera::render(Sphere const&, int, int) const'
collect2: error: ld returned 1 exit status
```

### Step 11: The loop

```text
Now implement render: a loop over the rows, from the top, and inside it a loop over the columns, from the left.
```

**Check** it against step 3:

```cpp
Image Camera::render(const Sphere& sphere, int width, int height) const {
    Image image(width, height);

    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            Ray ray = rayThroughPixel(column, row, width, height);
            image.setPixel(column, row, trace(ray, sphere));
        }
    }

    return image;
}
```

- The pseudo-code from step 3, line for line. `camera.cpp` now includes `render/trace.h`.
- `++row` or `row++`: the same here.
- The image starts black, and `trace` gives black for a miss. So does the test prove that `render` sets the ten black pixels? No. That's fine while the background is black. Once there's a sky, it won't be.

Run `make test`: green. Run `make run`: still `(1, 0, 0)`, because `main` hasn't changed. Commit:

```bash
git add .
git commit -m "render: a loop inside a loop"
```

You have an image, in memory. Now, a file you can open.

## Part 5: Which library?

### Step 12: Why not write it ourselves?

The simplest image format there is, **PPM**, is a short header followed by the numbers. *Ray Tracing in One Weekend* uses it. Here is the plus:

```text
P3
5 3
255
0 0 0   0 0 0   255 0 0   0 0 0   0 0 0
0 0 0   255 0 0   255 0 0   255 0 0   0 0 0
0 0 0   0 0 0   255 0 0   0 0 0   0 0 0
```

Ten lines of C++ would write it. But your editor's image viewer, browsers and Windows don't open it, and it's big. The picture of step 17 takes 804 KB as a text PPM, or 360 KB as a binary one. **As a PNG, it's 735 bytes.**

**PNG** is what the client opens. It's **lossless**, unlike JPEG: every pixel stays exactly as we computed it, so our tests can check them. It's compressed with the same algorithm as zip, with a checksum on every block. Writing that ourselves would take days, and bugs. **Use a library.**

What do you want from one? Write your criteria down before you read ours.

<details>
<summary>Our criteria</summary>

- **A licence that fits an open-source project.**
- **Nothing to install**: the dev container stays as it is.
- **It fits our build**: CMake can download it, as it does Catch2.
- **A C++ interface we can read**: `std::vector`, not raw pointers.
- **Alive**: updated recently, and used widely.
- Fast? It will matter for a film, but not at 400 × 300.

</details>

### Step 13: Compare, decide, and write it down

Look up four candidates, as you learned to [research a topic](/raytracer/veille-perspective/how-to-research): who wrote the page you found, and when? For each one, note its licence, what it needs installed, what its interface looks like, and its speed.

- **libpng**
- **stb_image_write**
- **LodePNG**
- **PPM, written by hand**

<details>
<summary>What we found</summary>

|  | libpng | stb_image_write | LodePNG | PPM by hand |
| --- | --- | --- | --- | --- |
| What | The reference library, since 1995 | One header, from the stb collection | One `.cpp` and one `.h`, since 2005 | No library |
| Licence | libpng licence, permissive | Public domain or MIT | zlib, permissive | Ours |
| To install | Not in our container: a Dockerfile change, plus zlib | Nothing | Nothing | Nothing |
| Interface | C, many calls to save one image | C, `void*` pointers, and a `#define` in exactly one file | C++: `lodepng::encode(path, bytes, width, height)` |  |
| Speed and size | Fast | Fast, larger files | Slowest to save, smallest files | Huge files |

You may also have found **OpenCV** or **ImageMagick**, whole toolkits for one function, or **fpng** and **libspng**, newer and faster. And **OpenEXR**, what film studios use: EXR keeps colours above 1, which lights will need. Our client is a film studio, so keep EXR in mind.

**We chose LodePNG**: nothing to install, a C++ interface, a licence that fits, and two files. Its weakness is speed, which we can't measure yet. stb_image_write would also be a fair choice. Choosing between two good options is still a decision, so we record it.

</details>

`AGENTS.md` says that a new tool needs an ADR, with status Proposed. The prompt below carries our comparison, so that the AI doesn't invent facts. **If your comparison or your choice differs, change the prompt to match.**

```text
We'll save the image as a PNG file. Write an architecture decision record for this in docs/adr/, with the next free number and status Proposed, in the same format as the others.
- Context: the client opens our images in ordinary viewers, so we save PNG. PNG is compressed and has checksums, so we use a library rather than write it ourselves.
- The options we compared:
  - libpng: the reference library, but a C API that takes many calls to save one image, and it isn't in our dev container
  - stb_image_write: a single header, public domain, but a C API with raw pointers, and larger PNG files
  - LodePNG: one .cpp and one .h, zlib licence, no dependencies, a C++ API with std::vector, but slower than the others at saving
  - writing PPM ourselves: no library, but most viewers can't open it, and the files are far bigger
- Decision: LodePNG, from https://github.com/lvandeve/lodepng, downloaded by CMake with FetchContent like Catch2, and pinned to commit 7b2893e35891c0c85bee5595caafaf3c2044b409 because it has no releases. Only src/output/ uses it, behind our own interface ImageSaver, so that changing library or format means writing one new class.
- Consequences, including the downsides.
Use only what is in this message and in this repository. If something is missing, ask me instead of inventing it.
```

**Check every sentence** against your comparison, then set the status to `Accepted` by hand.

- A good ADR names the interface itself as a cost: one more layer, with a single implementation for now. Keep that thought for the review.
- In one of our rehearsals, the AI added that the zlib licence "requires attribution in documentation but not in source". It's the other way round: an acknowledgement in the documentation is appreciated but not required, and the notice must stay in the source. It wasn't in the prompt, so it was invented. Strike anything like that.
- "Pinned to a commit": LodePNG has no releases, only a date in its header, so we name the exact code we tested. Upgrading means changing that line, on purpose.

Run `make test`: nothing has changed. Commit:

```bash
git add .
git commit -m "ADR: save PNG files with LodePNG"
```

## Part 6: Behind an interface of ours

### Step 14: LodePNG in the build

```text
The ADR is accepted. Add LodePNG to the build as it says, in CMakeLists.txt, with FetchContent_Declare and FetchContent_MakeAvailable, as for Catch2 in tests/CMakeLists.txt. LodePNG has no CMake project of its own, so build its lodepng.cpp as a static library named lodepng, without our warnings. Link it to raytracer_core as PRIVATE, so that it doesn't spread to the code that uses raytracer_core. Don't use it in our code yet.
```

**Check:**

```cmake
FetchContent_Declare(
  lodepng
  GIT_REPOSITORY https://github.com/lvandeve/lodepng.git
  GIT_TAG        7b2893e35891c0c85bee5595caafaf3c2044b409
)
FetchContent_MakeAvailable(lodepng)

add_library(lodepng STATIC ${lodepng_SOURCE_DIR}/lodepng.cpp)
target_include_directories(lodepng PUBLIC ${lodepng_SOURCE_DIR})
```

and `lodepng` added to `raytracer_core`'s `target_link_libraries`, next to `raytracer_warnings`.

- No `GIT_SHALLOW`, unlike Catch2: a shallow download needs a tag, and we have a commit.
- Our warnings apply to our own code only. LodePNG isn't ours to fix.
- **`PRIVATE`: `raytracer_core` uses LodePNG, and doesn't pass it on.** `main.cpp` can't even include `lodepng.h`. The build enforces the ADR.

Run `make test`. The first configure downloads LodePNG, so it takes longer. It's green, with the same tests, and among the build lines you'll see something like:

```text
Building CXX object CMakeFiles/lodepng.dir/_deps/lodepng-src/lodepng.cpp.o
Built target lodepng
```

Commit.

### Step 15: The interface, test first

![A class diagram. ImageSaver is an interface with one method, save(image, path), and it uses Image. PngSaver implements ImageSaver, and uses LodePNG&#39;s lodepng::encode. A second implementation, ExrSaver, is drawn dashed with a question mark: a format that could come later, added without changing the others.](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI2MjAiIGhlaWdodD0iNDQwIiB2aWV3Qm94PSIwIDAgNjIwIDQ0MCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IkEgY2xhc3MgZGlhZ3JhbS4gSW1hZ2VTYXZlciBpcyBhbiBpbnRlcmZhY2Ugd2l0aCBvbmUgbWV0aG9kLCBzYXZlKGltYWdlLCBwYXRoKSwgYW5kIGl0IHVzZXMgSW1hZ2UuIFBuZ1NhdmVyIGltcGxlbWVudHMgSW1hZ2VTYXZlciwgYW5kIHVzZXMgTG9kZVBORydzIGxvZGVwbmc6OmVuY29kZS4gQSBzZWNvbmQgaW1wbGVtZW50YXRpb24sIEV4clNhdmVyLCBpcyBkcmF3biBkYXNoZWQgd2l0aCBhIHF1ZXN0aW9uIG1hcms6IGEgZm9ybWF0IHRoYXQgY291bGQgY29tZSBsYXRlciwgYWRkZWQgd2l0aG91dCBjaGFuZ2luZyB0aGUgb3RoZXJzLiI+CjxyZWN0IHdpZHRoPSI2MjAiIGhlaWdodD0iNDQwIiByeD0iMTAiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iI0JCQkJCQiIgc3Ryb2tlLXdpZHRoPSIyIi8+CjxyZWN0IHg9IjIzMC4wIiB5PSIzMC4wIiB3aWR0aD0iMjQwLjAiIGhlaWdodD0iOTAuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iMzUwLjAiIHk9IjUyLjAiIGZvbnQtc2l6ZT0iMTMiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI0MDAiPsKraW50ZXJmYWNlwrs8L3RleHQ+Cjx0ZXh0IHg9IjM1MC4wIiB5PSI3NC4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIiBmb250LXN0eWxlPSJpdGFsaWMiPkltYWdlU2F2ZXI8L3RleHQ+CjxsaW5lIHgxPSIyMzAuMCIgeTE9Ijg0LjAiIHgyPSI0NzAuMCIgeTI9Ijg0LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8dGV4dCB4PSIyNDQuMCIgeT0iMTA4LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCIgZm9udC1zdHlsZT0iaXRhbGljIj5zYXZlKGltYWdlLCBwYXRoKTwvdGV4dD4KPHJlY3QgeD0iMjYuMCIgeT0iNDguMCIgd2lkdGg9IjE1MC4wIiBoZWlnaHQ9Ijk2LjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjEwMS4wIiB5PSI3NC4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5JbWFnZTwvdGV4dD4KPGxpbmUgeDE9IjI2LjAiIHkxPSI4NC4wIiB4Mj0iMTc2LjAiIHkyPSI4NC4wIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMS41IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHRleHQgeD0iNDAuMCIgeT0iMTA4LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+d2lkdGgsIGhlaWdodDwvdGV4dD4KPHRleHQgeD0iNDAuMCIgeT0iMTMyLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+cGl4ZWwoY29sdW1uLCByb3cpPC90ZXh0Pgo8cmVjdCB4PSIxMTAuMCIgeT0iMjEwLjAiIHdpZHRoPSIyMjAuMCIgaGVpZ2h0PSI3Mi4wIiByeD0iNiIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSIyMjAuMCIgeT0iMjM2LjAiIGZvbnQtc2l6ZT0iMTgiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiPlBuZ1NhdmVyPC90ZXh0Pgo8bGluZSB4MT0iMTEwLjAiIHkxPSIyNDYuMCIgeDI9IjMzMC4wIiB5Mj0iMjQ2LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8dGV4dCB4PSIxMjQuMCIgeT0iMjcwLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+c2F2ZShpbWFnZSwgcGF0aCk8L3RleHQ+CjxyZWN0IHg9IjM3MC4wIiB5PSIyMTAuMCIgd2lkdGg9IjIyMC4wIiBoZWlnaHQ9IjcyLjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiM5RTlFOUUiIHN0cm9rZS13aWR0aD0iMi41IiBzdHJva2UtZGFzaGFycmF5PSI4IDYiLz4KPHRleHQgeD0iNDgwLjAiIHk9IjIzNi4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjOUU5RTlFIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5FeHJTYXZlciA/PC90ZXh0Pgo8bGluZSB4MT0iMzcwLjAiIHkxPSIyNDYuMCIgeDI9IjU5MC4wIiB5Mj0iMjQ2LjAiIHN0cm9rZT0iIzlFOUU5RSIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iOCA2Ii8+Cjx0ZXh0IHg9IjM4NC4wIiB5PSIyNzAuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzlFOUU5RSIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIj5zYXZlKGltYWdlLCBwYXRoKTwvdGV4dD4KPHJlY3QgeD0iMTEwLjAiIHk9IjM0NS4wIiB3aWR0aD0iMjIwLjAiIGhlaWdodD0iNzIuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzlFOUU5RSIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iMjIwLjAiIHk9IjM3MS4wIiBmb250LXNpemU9IjE4IiBmaWxsPSIjOUU5RTlFIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5Mb2RlUE5HPC90ZXh0Pgo8bGluZSB4MT0iMTEwLjAiIHkxPSIzODEuMCIgeDI9IjMzMC4wIiB5Mj0iMzgxLjAiIHN0cm9rZT0iIzlFOUU5RSIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8dGV4dCB4PSIxMjQuMCIgeT0iNDA1LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiM5RTlFOUUiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+bG9kZXBuZzo6ZW5jb2RlPC90ZXh0Pgo8bGluZSB4MT0iMjIwLjAiIHkxPSIyMTAuMCIgeDI9IjMyMC4wIiB5Mj0iMTM1LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiIHN0cm9rZS1kYXNoYXJyYXk9IjggNiIvPgo8cG9seWdvbiBwb2ludHM9IjMyMC4wLDEyMS4wIDMxMi45LDEzNy4xIDMwMy4zLDEyNi40IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8bGluZSB4MT0iNDgwLjAiIHkxPSIyMTAuMCIgeDI9IjM4MC4wIiB5Mj0iMTM1LjAiIHN0cm9rZT0iIzlFOUU5RSIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiIHN0cm9rZS1kYXNoYXJyYXk9IjggNiIvPgo8cG9seWdvbiBwb2ludHM9IjM4MC4wLDEyMS4wIDM5Ni43LDEyNi40IDM4Ny4xLDEzNy4xIiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiM5RTlFOUUiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8bGluZSB4MT0iMjMwLjAiIHkxPSI4NC4wIiB4Mj0iMTc4LjAiIHkyPSI5Ni4wIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtZGFzaGFycmF5PSI4IDYiLz4KPHBvbHlsaW5lIHBvaW50cz0iMTkwLjEsODYuMCAxNzguMCw5Ni4wIDE5My4yLDk5LjciIGZpbGw9Im5vbmUiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSIyMjAuMCIgeTE9IjI4Mi4wIiB4Mj0iMjIwLjAiIHkyPSIzNDUuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iOCA2Ii8+Cjxwb2x5bGluZSBwb2ludHM9IjIxMy4wLDMzMS4wIDIyMC4wLDM0NS4wIDIyNy4wLDMzMS4wIiBmaWxsPSJub25lIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8L3N2Zz4K)

*A hollow triangle means "implements". A dashed arrow means "uses".*

- **`PngSaver`** is the only class that calls LodePNG. Outside, it speaks our language: an Image, a path, an exception when it fails. Inside, it speaks LodePNG's: bytes, `unsigned` numbers, error codes. That's the **Adapter** pattern.
- **`ImageSaver`** is the shape every saver shares: one method, `save(image, path)`. An ExrSaver would be a new class, and nothing else would change. That's the **Strategy** pattern.
- In TypeScript, you'd write `interface ImageSaver { save(image: Image, path: string): void }` and `class PngSaver implements ImageSaver`. C++ has no `interface` keyword. **An abstract class**, with only pure virtual methods, does the job.
- "Save" is the client's word: "we save it to a file". The domain model even said "Image: save yourself". So why isn't `save` a method of Image? Because Image would then know about PNG, and have [two reasons to change](/raytracer/the-vector-class/step-by-step#step-15-the-principles): holding pixels, and writing a file format.
- The savers go in **`output/`**, which points to `image/`. Only `main` will use `output/`.

```text
Now the interface, test first. In src/output/:
- image_saver.h: an abstract class ImageSaver, with a virtual destructor and one pure virtual method, void save(const Image& image, const std::string& path) const
- png_saver.h: a class PngSaver that implements ImageSaver
Then test PngSaver in tests/output/test_png_saver.cpp. Save a 2 by 2 image, black except pixel (1, 0), which is (1, 0.5, 0). Read the file back with lodepng::decode, as RGB: decoding must succeed, the image must be 2 by 2, and its 12 bytes, row by row from the top, must be 0 0 0, 255 128 0, 0 0 0 and 0 0 0. Compare the bytes as ints, so that a failure prints numbers. The test needs lodepng.h, so link lodepng to the test target too.
Only the headers and the test: no implementation yet.
```

**Check:**

```cpp
class ImageSaver {
  public:
    virtual ~ImageSaver() = default;

    virtual void save(const Image& image, const std::string& path) const = 0;
};

class PngSaver : public ImageSaver {
  public:
    void save(const Image& image, const std::string& path) const override;
};
```

- **`virtual`**: which `save` runs is decided while the program runs, by the object's real class.
- **`= 0`**: there's no code here, and every subclass must provide it. You can't create an ImageSaver, only a PngSaver.
- **`: public ImageSaver`**: a PngSaver is an ImageSaver. It's TypeScript's `implements`.
- **`override`**: the compiler checks that this really replaces a method of the parent. Misspell `save`, and it won't compile.
- **`virtual ~ImageSaver() = default;`**: a C++ rule. A class meant to be used through its parent gets a virtual destructor, so that nothing is left behind when an object is deleted through the parent.
- 0.5 × 255 = 127.5. Is that 127 or 128? It's a decision: **round to the nearest**, 128. The test records it.
- "Compare the bytes as ints": Catch2 prints a byte as a character, so a failure would show symbols instead of numbers.
- The test reads the file back with LodePNG: the only place outside `output/` that includes it. That's why the test target links it.

Predict, then run `make test`:

```text
undefined reference to `vtable for PngSaver'
undefined reference to `PngSaver::save(Image const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&) const'
collect2: error: ld returned 1 exit status
```

The linker again, with a new word. **The vtable** is the table of a class's virtual methods, which the program uses to find the right `save` while it runs. C++ builds it along with the code of the class's first virtual method, and there's none yet. And `std::__cxx11::basic_string<…>` is simply `std::string`'s full name.

### Step 16: PngSaver, and break it

```text
Now implement PngSaver in src/output/png_saver.cpp, and add it to CMakeLists.txt. A small function toByte turns a value from 0 to 1 into a byte from 0 to 255, rounded to the nearest. Put the three bytes of each pixel one after the other, row by row from the top, and save them with lodepng::encode, as RGB. If LodePNG returns an error, throw a std::runtime_error with lodepng_error_text. Only this file and the test may include lodepng.h.
```

**Check:**

```cpp
static unsigned char toByte(double value) {
    return static_cast<unsigned char>(std::lround(value * 255));
}

void PngSaver::save(const Image& image, const std::string& path) const {
    std::vector<unsigned char> bytes;
    for (int row = 0; row < image.height(); ++row) {
        for (int column = 0; column < image.width(); ++column) {
            Colour colour = image.pixel(column, row);
            bytes.push_back(toByte(colour.r()));
            bytes.push_back(toByte(colour.g()));
            bytes.push_back(toByte(colour.b()));
        }
    }

    unsigned error = lodepng::encode(path, bytes, image.width(), image.height(), LCT_RGB);
    if (error != 0) {
        throw std::runtime_error(lodepng_error_text(error));
    }
}
```

- The same loop inside a loop, in the file's order.
- **The adapter at work**: colours from 0 to 1 become bytes from 0 to 255, and LodePNG's error number becomes an exception with a message.
- `static` before `toByte` means "visible in this file only", like the vector helper before it moved.
- `unsigned char` is a byte, from 0 to 255. What happens with a colour of 1.5? 382 doesn't fit in a byte. Nothing makes such a colour yet. Note it for the review.

Run `make test`. It's green.

Now break it. In `src/output/png_saver.cpp`, swap the two `for` lines, so that the columns are on the outside. Predict, then run `make test`. The PNG test fails on byte 3, where the orange pixel should start. Depending on how your AI wrote the test, you'll see:

```text
with expansion:
  0 == 255
```

or both lists at once:

```text
with expansion:
  { 0, 0, 0, 0, 0, 0, 255, 128, 0, 0, 0, 0 }
  ==
  { 0, 0, 0, 255, 128, 0, 0, 0, 0, 0, 0, 0 }
```

Column by column, the orange pixel comes third instead of second. A file has one order, and the test pins it down.

Undo it, run `make test`, and commit:

```bash
git add .
git commit -m "PngSaver: save an image with LodePNG"
```

### Step 17: The first image

```text
Now main.cpp. Render the spike's sphere, red, with centre (0, 0, 9) and radius 5, with a camera whose eye is at (0, 0, -1), screen centre at (0, 0, 0) and screen width 2, in an image 400 wide and 300 high. Keep the file name, image.png, in one variable, path: save the image there with PngSaver, then print path. Add image.png to .gitignore.
```

**Check:**

```cpp
int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Sphere sphere(Vector(0, 0, 9), 5, Colour(1, 0, 0));

    Image image = camera.render(sphere, 400, 300);

    std::string path = "image.png";
    PngSaver saver;
    saver.save(image, path);

    std::cout << path << "\n";
    return 0;
}
```

- The client's words, in eight lines: a camera, a sphere, an image, a file.
- `image.png` goes in `.gitignore`: it's an output, not source code, and `git add .` would commit it.

Before you run it, work out how big the red disc will be. For this sphere, as in the spike, b=−20b = -20b=−20 and c=75c = 75c=75, so Δ=400−300a\Delta = 400 - 300aΔ=400−300a.

<details>
<summary>Check your answer</summary>

A ray hits when a=x2+y2+1≤43a = x^2 + y^2 + 1 \le \frac{4}{3}a=x2+y2+1≤34​, so when x2+y2≤13x^2 + y^2 \le \frac{1}{3}x2+y2≤31​: a disc of radius about 0.58, on a screen 2 wide and 1.5 high. A pixel is 2/400=0.0052 / 400 = 0.0052/400=0.005 across, so the disc has **a radius of about 115 pixels**, in the middle of the picture.

In one of our rehearsals, the AI guessed that the disc would be cut off at the top and bottom, then corrected itself in its next answer. **Predict, then look.**

</details>

Run `make run`. It prints `image.png`. Open `image.png` in your editor: **a red disc on black, 400 × 300.** Your first image.

Now move the sphere, by hand, to (0, 3, 9). Where will the disc go? Run `make run`, and open the image again. The disc is higher, and cut off by the top edge:

- **Up, as y says.** If y weren't turned round, it would have gone down.
- **Cut off**, because the screen is a window, and part of the sphere is outside it.

Put the centre back to (0, 0, 9), run `make run`, and commit:

```bash
git add .
git commit -m "Render the sphere to image.png"
```

## Part 7: The tech lead's review

### Step 18: SOLID, now that there's an interface

At the end of the Vector class, [the table of principles](/raytracer/the-vector-class/step-by-step#step-15-the-principles) said that O, L, I and D would come with the second shape. After the spike, there was still one shape.

**Review it yourself first.** Go through the table, line by line, for this session's code: Image, Camera, ImageSaver, PngSaver, `main.cpp`, the tests, and the LodePNG build. Does each principle apply now? Is it respected? Write down what you would change. Then ask:

```text
Act as the tech lead of this project. Review what we wrote in this session: Image, Camera, ImageSaver, PngSaver, main.cpp, their tests, and how LodePNG is built, against SOLID, DRY and Clean Code. When we reviewed Vector, O, L, I and D didn't apply yet: say which of them apply now, and whether they are respected. Point to the exact lines. Don't invent problems. Don't change any code.
```

Your AI may ask to run a command that prints the files with their line numbers. It only reads, so you can allow it, or refuse: the review comes either way.

Compare its answer with yours, and check its line numbers and its claims. In our rehearsals, one review said "no dead code" when there was some, and another said that "everything else that could take a saver takes the interface", when nothing does. **A review can be wrong.**

<details>
<summary>Where SOLID stands</summary>

| Principle | Today | In our code |
| --- | --- | --- |
| S | **Applies, mostly respected** | Image holds pixels and PngSaver writes PNG, kept apart. **Camera has two reasons to change**: how rays leave the eye, and how the picture is made |
| O | **Applies, for savers** | A new format is a new class, and nothing else changes. Not for shapes: `render` takes a Sphere |
| L | **Applies, for the first time** | PngSaver can stand in for ImageSaver. But the promise every saver must keep is written nowhere |
| I | **Applies, respected** | One method |
| D | **Applies, respected for LodePNG** | Only `png_saver.cpp` and its test include it, and CMake keeps it `PRIVATE`. `main` creates a PngSaver, which is right: `main` is where the concrete choices are made |

**The second thing didn't have to be a shape.** O, L, I and D arrived with the first interface.

</details>

For each finding, decide: **fix, park or reject**, and say why.

<details>
<summary>What the class decided</summary>

| Finding | Decision | Why |
| --- | --- | --- |
| `rayThroughCentre` is only used by its tests | **Fix** | It's the one pixel of a 1 × 1 image, so its tests keep their numbers through `rayThroughPixel`. **No dead code** |
| `row * _width + column` written twice | **Fix** | How the pixels are laid out is one piece of knowledge, and getting and setting must agree. **DRY is about knowledge** |
| ImageSaver's promise isn't written anywhere | **Fix** | L: a second saver must keep the same promise, so write it where its author will read it. C++ can't say "throws" in the code, so a comment can |
| Camera has two reasons to change | Park | Split it when the loop changes: with several shapes, or when the work is spread over many machines |
| `render` takes one Sphere | Park | **O and D for shapes, with the second shape** |
| ImageSaver has one implementation, and nothing uses it as an ImageSaver yet | **Keep, and say why** | An `IVector` would have been a failure. Here we can name the second implementation, and the ADR says so. If it never comes, delete the interface |
| A colour outside 0 to 1 doesn't fit in a byte | Park | Nothing makes one yet. Lights will. Decide then, test first |
| No check that a pixel is inside the image | Park | A rule to decide, not a tidy-up |
| Width and height always travel together, and `rayThroughPixel` takes four ints | Park | Easy to swap two of them, and the tests would catch it. Worth a small type when it causes a bug |
| `main` doesn't catch the saver's exception | Park | The program stops with the message, which is enough for us. Worth a clean error when someone else runs it |
| The same camera written out in every test | Reject | Numbers in plain sight read like a specification. Your call |

</details>

### Step 19: Apply the fixes

```text
We'll fix three things now, and park the rest:
- rayThroughCentre is only used by its two tests. Remove it, and rewrite those tests with rayThroughPixel, as the one pixel of an image 1 wide and 1 high, keeping their numbers
- in Image, row * _width + column is written twice: put it in one private method, index(column, row)
- in image_saver.h, say in one comment what every saver promises: save writes the whole image to path, or throws a std::runtime_error
Don't change any expected value.
```

**Check:**

- The two camera tests from the spike now call `rayThroughPixel(0, 0, 1, 1)`, with their numbers unchanged. **The spike's single pixel was a 1 × 1 image all along.**
- `index` is under `private:` in `image.h`, and both `pixel` and `setPixel` call it.
- The comment above `save`, in `image_saver.h`.

Run `make test`: green, with the same number of tests. Run `make run`, and open the image: the same disc. Commit:

```bash
git add .
git commit -m "Tech lead review: one pixel layout, the saver's promise, no rayThroughCentre"
```

### Step 20: Write your decisions down

Bring your project's documents up to date:

- **Your domain model.** Image now has `pixel(column, row)`, and next to it come **ImageSaver** and **PngSaver**. "Save yourself" became "a saver saves it".
- **An ADR for your coordinates**, if you haven't written one yet: x to the right, y up, z forward, and pixels counted from the top left. Give the reason, and the option you didn't take. *Ray Tracing in One Weekend* looks along −z, for example. The [example ADR](/raytracer/the-vector-class/reference-files#an-example-adr) shows the expected length and tone.

Commit and push:

```bash
git add .
git commit -m "Coordinates ADR and domain model"
git push
```

## What to remember

- **The grid:** 0.5 to reach the centre of a pixel, y turned round, and pixel size = screen width / width.
- **Choose test values that catch mistakes.** Odd sizes caught `5 / 2`, and an off-centre pixel caught the missing turn of y. A symmetric picture hides both.
- **A new tool gets an ADR before it gets code.**
- **A library goes behind an interface of ours**: an Adapter, then a Strategy.
- **An interface is worth it when you can name the second implementation.**
- **SOLID:** O, L, I and D arrived with the first interface. Shapes come next.

## Questions you may have

- **Why column and row, and not x and y?** x and y belong to the world, and are measured from the centre of the screen. Columns and rows belong to the image, and are counted from the top left. Two systems, so two pairs of names.
- **Why add 0.5?** To reach the centre of the pixel. Without it, every ray goes through a corner, and the picture moves by half a pixel.
- **Why does `Image` keep one long vector, and not a vector of rows?** One block of memory, with one size. A vector of vectors would work too. Nobody outside Image can tell, which is the point of keeping `_pixels` private.
- **Why doesn't the camera hold the image's size?** The camera is the eye and the window. How many pixels the picture has is chosen each time: 5 × 3 in a test, 400 × 300 in `main`. *Ray Tracing in One Weekend* keeps the width in its camera. Both work.
- **What does `virtual` cost?** A look-up in the vtable at each call: nothing next to saving a file. It will matter more for shapes, which are asked millions of times per image.
- **Why not keep LodePNG's two files in the repository?** That works too, and doesn't need the network. We chose to download it like Catch2, so that the repository holds only our code, and the exact version is one line in `CMakeLists.txt`.
- **Why PNG and not JPEG?** JPEG loses detail to save space, and blurs sharp edges like ours. PNG keeps every pixel exactly, so a test can check them.
- **Why does the test write a real file?** PngSaver's job is to write a file. A class that wraps a library is tested against the real library, and reading the file back is what the client will do.

## If something goes wrong

### The AI writes the implementation in a "declaration only" step

Reject the change, or run `git restore .`, and ask for the declaration and the tests only.

### In step 8, the AI writes `width / 2`

That's the bug of step 9, for real, and your tests catch it. Read the failure, then ask for `2.0`.

### A hand break in step 9 stays green

Check that the file is saved, and that you changed the line your AI wrote. If its y line reads `(height / 2.0 - (row + 0.5))`, turn the whole expression round instead.

### `fatal error: lodepng.h: No such file or directory`

The test target doesn't link `lodepng`. Ask for it to be added in `tests/CMakeLists.txt`. In one of our rehearsals, with an earlier wording of the prompt, the AI claimed that `raytracer_core` passed LodePNG on. It doesn't: it's `PRIVATE`.

### The AI uses `FetchContent_Populate` in step 14

It works with the CMake in our container. In one rehearsal, the AI said that `FetchContent_MakeAvailable` would fail, because LodePNG has no `CMakeLists.txt`. That's false: it only adds the project when there is one. Ask for `MakeAvailable`, as the prompt says.

### The LodePNG download fails

Check that the container can reach GitHub: `git ls-remote https://github.com/lvandeve/lodepng.git`. Then run `make test` again.

### `make run` doesn't write `image.png`

Look for it where `make run` runs: the root of your project.

### The disc goes down when the sphere moves up

y isn't turned round, and the corner tests of step 7 should have failed. Read `rayThroughPixel` against step 2.

### The image is all black

Check `main`'s numbers against the prompt: the sphere may be outside the screen.

### A step goes wrong and you can't fix it

Go back to your last commit, and try the step again:

```bash
git restore .
git clean -fd src tests    # only if the step created a new file
```

If it goes wrong twice, take the code from the [reference files](/raytracer/from-pixel-to-image/reference-files) and move on.

### CMake says the cache is from a different directory

The AI built outside the container. See [the project setup](/raytracer/project-setup/step-by-step#cmake-says-the-cache-is-from-a-different-directory).
