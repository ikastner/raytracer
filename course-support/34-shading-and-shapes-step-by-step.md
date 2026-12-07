> **Section:** NEW | **Page 34/43:** Step by step | **URL:** https://learn.glassworks.tech/raytracer/shading-and-shapes/step-by-step

# Step by step

> **TL;DR**
> Seventeen steps take your project from a flat red disc to a shaded ball on a floor. First the maths of light, on paper. Then, test first: a Material that knows Lambert's law, a sphere made of one, hits that tell where and which way the surface faces, and the sun. After the break, one interface for every shape, the floor as a Plane, and a Scene that finds the nearest hit. A tech lead's review closes the session, and you tag your project `m1`. If your result goes wrong and you can't fix it, compare with the [reference files](/raytracer/shading-and-shapes/reference-files).

An AI's answer changes from one run to the next, so your code will not match ours word for word. Its names and the number of tests may differ. What must match is **the kind of result of `make test`** at each step (green, a failing test, or a link error), **what `make run` prints**, and **the picture**.

## Before you start

You need:

- **[From pixel to image](/raytracer/from-pixel-to-image/step-by-step), finished.** `make run` writes `image.png`, a red disc on black, `make test` passes, and everything is committed. ImageSaver's promise is written above `save`, and `rayThroughCentre` is gone.
- **Your AI assistant, in a new session.** We used Claude, with the Sonnet model at Medium effort. Keep the same session until the end.
- **A terminal in the dev container**, for `make run` and `make test`. The AI runs on your machine and only edits files.
- **Pen and paper**, for the maths in Part 1.

Set your assistant to ask before each edit.

At every step, the same six moves:

1. Send the prompt.
2. Read what changed.
3. Predict what `make test` or `make run` will say.
4. Run it.
5. Read the message.
6. If it's green, commit.

## Part 1: Light, on paper

### Step 1: How light falls

Hold your hand flat under a lamp, then tilt it. It's brightest when it faces the light, and almost dark edge on.

![Two panels, each with a beam of sunlight 4 units wide coming straight down. Left: the beam falls on a flat surface and lights a strip 4 long. The surface normal N points straight at the sun, along L. Right: the same beam falls on a surface tilted 3 up for every 4 across, and lights a strip 5 long. Its normal N makes an angle θ with the direction L towards the sun, and cos θ = 4/5 = 0.8.](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI2ODAiIGhlaWdodD0iNDUwIiB2aWV3Qm94PSIwIDAgNjgwIDQ1MCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IlR3byBwYW5lbHMsIGVhY2ggd2l0aCBhIGJlYW0gb2Ygc3VubGlnaHQgNCB1bml0cyB3aWRlIGNvbWluZyBzdHJhaWdodCBkb3duLiBMZWZ0OiB0aGUgYmVhbSBmYWxscyBvbiBhIGZsYXQgc3VyZmFjZSBhbmQgbGlnaHRzIGEgc3RyaXAgNCBsb25nLiBUaGUgc3VyZmFjZSBub3JtYWwgTiBwb2ludHMgc3RyYWlnaHQgYXQgdGhlIHN1biwgYWxvbmcgTC4gUmlnaHQ6IHRoZSBzYW1lIGJlYW0gZmFsbHMgb24gYSBzdXJmYWNlIHRpbHRlZCAzIHVwIGZvciBldmVyeSA0IGFjcm9zcywgYW5kIGxpZ2h0cyBhIHN0cmlwIDUgbG9uZy4gSXRzIG5vcm1hbCBOIG1ha2VzIGFuIGFuZ2xlIM64IHdpdGggdGhlIGRpcmVjdGlvbiBMIHRvd2FyZHMgdGhlIHN1biwgYW5kIGNvcyDOuCA9IDQvNSA9IDAuOC4iPgo8cmVjdCB3aWR0aD0iNjgwIiBoZWlnaHQ9IjQ1MCIgcng9IjEwIiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiNCQkJCQkIiIHN0cm9rZS13aWR0aD0iMiIvPgo8bGluZSB4MT0iMzAuMCIgeTE9IjQyMC4wIiB4Mj0iMzAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjcwLjAiIHkxPSI0MjAuMCIgeDI9IjcwLjAiIHkyPSI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxMTAuMCIgeTE9IjQyMC4wIiB4Mj0iMTEwLjAiIHkyPSI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxNTAuMCIgeTE9IjQyMC4wIiB4Mj0iMTUwLjAiIHkyPSI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIxOTAuMCIgeTE9IjQyMC4wIiB4Mj0iMTkwLjAiIHkyPSI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIyMzAuMCIgeTE9IjQyMC4wIiB4Mj0iMjMwLjAiIHkyPSI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIyNzAuMCIgeTE9IjQyMC4wIiB4Mj0iMjcwLjAiIHkyPSI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iNDIwLjAiIHgyPSIyNzAuMCIgeTI9IjQyMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMzgwLjAiIHgyPSIyNzAuMCIgeTI9IjM4MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMzQwLjAiIHgyPSIyNzAuMCIgeTI9IjM0MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMzAwLjAiIHgyPSIyNzAuMCIgeTI9IjMwMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMjYwLjAiIHgyPSIyNzAuMCIgeTI9IjI2MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMjIwLjAiIHgyPSIyNzAuMCIgeTI9IjIyMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMTgwLjAiIHgyPSIyNzAuMCIgeTI9IjE4MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMTQwLjAiIHgyPSIyNzAuMCIgeTI9IjE0MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iMTAwLjAiIHgyPSIyNzAuMCIgeTI9IjEwMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzMC4wIiB5MT0iNjAuMCIgeDI9IjI3MC4wIiB5Mj0iNjAuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iNDYuMCIgeTE9IjM4MC4wIiB4Mj0iMjU0LjAiIHkyPSIzODAuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iNzAuMCIgeTE9Ijc2LjAiIHgyPSI3MC4wIiB5Mj0iMzY2LjQiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjcwLjAsMzc2LjAgNjQuNiwzNjQuMCA3NS40LDM2NC4wIiBmaWxsPSIjQzYyODI4IiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8bGluZSB4MT0iMTEwLjAiIHkxPSI3Ni4wIiB4Mj0iMTEwLjAiIHkyPSIzNjYuNCIgc3Ryb2tlPSIjQzYyODI4IiBzdHJva2Utd2lkdGg9IjIuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iMTEwLjAsMzc2LjAgMTA0LjYsMzY0LjAgMTE1LjQsMzY0LjAiIGZpbGw9IiNDNjI4MjgiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIwIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSIxOTAuMCIgeTE9Ijc2LjAiIHgyPSIxOTAuMCIgeTI9IjM2Ni40IiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMi41IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSIxOTAuMCwzNzYuMCAxODQuNiwzNjQuMCAxOTUuNCwzNjQuMCIgZmlsbD0iI0M2MjgyOCIgc3Ryb2tlPSIjQzYyODI4IiBzdHJva2Utd2lkdGg9IjAiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPGxpbmUgeDE9IjIzMC4wIiB5MT0iNzYuMCIgeDI9IjIzMC4wIiB5Mj0iMzY2LjQiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjIzMC4wLDM3Ni4wIDIyNC42LDM2NC4wIDIzNS40LDM2NC4wIiBmaWxsPSIjQzYyODI4IiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8bGluZSB4MT0iNzAuMCIgeTE9IjY0LjAiIHgyPSIyMzAuMCIgeTI9IjY0LjAiIHN0cm9rZT0iIzE1NjVDMCIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHRleHQgeD0iMTUwLjAiIHk9IjU2LjAiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiMxNTY1QzAiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj40PC90ZXh0Pgo8bGluZSB4MT0iMTUwLjAiIHkxPSIzODAuMCIgeDI9IjE1MC4wIiB5Mj0iMjcwLjQiIHN0cm9rZT0iIzE1NjVDMCIgc3Ryb2tlLXdpZHRoPSIzIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSIxNTAuMCwyNjAuMCAxNTUuOCwyNzMuMCAxNDQuMiwyNzMuMCIgZmlsbD0iIzE1NjVDMCIgc3Ryb2tlPSIjMTU2NUMwIiBzdHJva2Utd2lkdGg9IjAiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPHRleHQgeD0iMTUwLjAiIHk9IjQwNi4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+NDwvdGV4dD4KPHRleHQgeD0iMTYwLjAiIHk9IjI2NC4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj5OID0gTDwvdGV4dD4KPGxpbmUgeDE9IjM2MC4wIiB5MT0iNDIwLjAiIHgyPSIzNjAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjQwMC4wIiB5MT0iNDIwLjAiIHgyPSI0MDAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjQ0MC4wIiB5MT0iNDIwLjAiIHgyPSI0NDAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjQ4MC4wIiB5MT0iNDIwLjAiIHgyPSI0ODAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjUyMC4wIiB5MT0iNDIwLjAiIHgyPSI1MjAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjU2MC4wIiB5MT0iNDIwLjAiIHgyPSI1NjAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjYwMC4wIiB5MT0iNDIwLjAiIHgyPSI2MDAuMCIgeTI9IjYwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjM2MC4wIiB5MT0iNDIwLjAiIHgyPSI2MDAuMCIgeTI9IjQyMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzNjAuMCIgeTE9IjM4MC4wIiB4Mj0iNjAwLjAiIHkyPSIzODAuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iMzYwLjAiIHkxPSIzNDAuMCIgeDI9IjYwMC4wIiB5Mj0iMzQwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjM2MC4wIiB5MT0iMzAwLjAiIHgyPSI2MDAuMCIgeTI9IjMwMC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzNjAuMCIgeTE9IjI2MC4wIiB4Mj0iNjAwLjAiIHkyPSIyNjAuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iMzYwLjAiIHkxPSIyMjAuMCIgeDI9IjYwMC4wIiB5Mj0iMjIwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjM2MC4wIiB5MT0iMTgwLjAiIHgyPSI2MDAuMCIgeTI9IjE4MC4wIiBzdHJva2U9IiNFNEU0RTQiIHN0cm9rZS13aWR0aD0iMSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+CjxsaW5lIHgxPSIzNjAuMCIgeTE9IjE0MC4wIiB4Mj0iNjAwLjAiIHkyPSIxNDAuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iMzYwLjAiIHkxPSIxMDAuMCIgeDI9IjYwMC4wIiB5Mj0iMTAwLjAiIHN0cm9rZT0iI0U0RTRFNCIgc3Ryb2tlLXdpZHRoPSIxIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjM2MC4wIiB5MT0iNjAuMCIgeDI9IjYwMC4wIiB5Mj0iNjAuMCIgc3Ryb2tlPSIjRTRFNEU0IiBzdHJva2Utd2lkdGg9IjEiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8bGluZSB4MT0iMzc2LjAiIHkxPSIzOTguMCIgeDI9IjU4NC4wIiB5Mj0iMjQyLjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSI1IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPGxpbmUgeDE9IjQwMC4wIiB5MT0iNzYuMCIgeDI9IjQwMC4wIiB5Mj0iMzY2LjQiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjQwMC4wLDM3Ni4wIDM5NC42LDM2NC4wIDQwNS40LDM2NC4wIiBmaWxsPSIjQzYyODI4IiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8bGluZSB4MT0iNDQwLjAiIHkxPSI3Ni4wIiB4Mj0iNDQwLjAiIHkyPSIzMzYuNCIgc3Ryb2tlPSIjQzYyODI4IiBzdHJva2Utd2lkdGg9IjIuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iNDQwLjAsMzQ2LjAgNDM0LjYsMzM0LjAgNDQ1LjQsMzM0LjAiIGZpbGw9IiNDNjI4MjgiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIwIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSI1MjAuMCIgeTE9Ijc2LjAiIHgyPSI1MjAuMCIgeTI9IjI3Ni40IiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMi41IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSI1MjAuMCwyODYuMCA1MTQuNiwyNzQuMCA1MjUuNCwyNzQuMCIgZmlsbD0iI0M2MjgyOCIgc3Ryb2tlPSIjQzYyODI4IiBzdHJva2Utd2lkdGg9IjAiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPGxpbmUgeDE9IjU2MC4wIiB5MT0iNzYuMCIgeDI9IjU2MC4wIiB5Mj0iMjQ2LjQiIHN0cm9rZT0iI0M2MjgyOCIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjU2MC4wLDI1Ni4wIDU1NC42LDI0NC4wIDU2NS40LDI0NC4wIiBmaWxsPSIjQzYyODI4IiBzdHJva2U9IiNDNjI4MjgiIHN0cm9rZS13aWR0aD0iMCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCIvPgo8bGluZSB4MT0iNDAwLjAiIHkxPSI2NC4wIiB4Mj0iNTYwLjAiIHkyPSI2NC4wIiBzdHJva2U9IiMxNTY1QzAiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjx0ZXh0IHg9IjQ4MC4wIiB5PSI1Ni4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+NDwvdGV4dD4KPGxpbmUgeDE9IjQ4MC4wIiB5MT0iMzIwLjAiIHgyPSI0ODAuMCIgeTI9IjIxMC40IiBzdHJva2U9IiMxNTY1QzAiIHN0cm9rZS13aWR0aD0iMyIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iNDgwLjAsMjAwLjAgNDg1LjksMjEzLjAgNDc0LjEsMjEzLjAiIGZpbGw9IiMxNTY1QzAiIHN0cm9rZT0iIzE1NjVDMCIgc3Ryb2tlLXdpZHRoPSIwIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSI0MDAuMCIgeTE9IjM4MC4wIiB4Mj0iNTYwLjAiIHkyPSIzODAuMCIgc3Ryb2tlPSIjMTU2NUMwIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iNiA1Ii8+CjxsaW5lIHgxPSI1NjAuMCIgeTE9IjM4MC4wIiB4Mj0iNTYwLjAiIHkyPSIyNjAuMCIgc3Ryb2tlPSIjMTU2NUMwIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iNiA1Ii8+Cjx0ZXh0IHg9IjQ4MC4wIiB5PSI0MDQuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCIgcGFpbnQtb3JkZXI9InN0cm9rZSIgc3Ryb2tlPSIjRkZGRkZGIiBzdHJva2Utd2lkdGg9IjQiIHN0cm9rZS1saW5lam9pbj0icm91bmQiPjQ8L3RleHQ+Cjx0ZXh0IHg9IjU3MC4wIiB5PSIzMjYuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzE1NjVDMCIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+MzwvdGV4dD4KPHRleHQgeD0iNTE0LjAiIHk9IjMzMS4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj41PC90ZXh0Pgo8bGluZSB4MT0iNDgwLjAiIHkxPSIzMjAuMCIgeDI9IjQxNC4yIiB5Mj0iMjMyLjMiIHN0cm9rZT0iIzE1NjVDMCIgc3Ryb2tlLXdpZHRoPSIzIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSI0MDguMCwyMjQuMCA0MjAuNSwyMzAuOSA0MTEuMSwyMzcuOSIgZmlsbD0iIzE1NjVDMCIgc3Ryb2tlPSIjMTU2NUMwIiBzdHJva2Utd2lkdGg9IjAiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPHRleHQgeD0iNDAwLjAiIHk9IjIyOC4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+TjwvdGV4dD4KPHRleHQgeD0iNDkwLjAiIHk9IjIwNC4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI3MDAiIHBhaW50LW9yZGVyPSJzdHJva2UiIHN0cm9rZT0iI0ZGRkZGRiIgc3Ryb2tlLXdpZHRoPSI0IiBzdHJva2UtbGluZWpvaW49InJvdW5kIj5MPC90ZXh0Pgo8cGF0aCBkPSJNNDYyLjAgMjk2LjAgQTMwLjAgMzAuMCAwIDAgMSA0ODAuMCAyOTAuMCIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjMTU2NUMwIiBzdHJva2Utd2lkdGg9IjIiLz4KPHRleHQgeD0iNDc1LjAiIHk9IjI4Mi4wIiBmb250LXNpemU9IjE2IiBmaWxsPSIjMTU2NUMwIiB0ZXh0LWFuY2hvcj0iZW5kIiBmb250LXdlaWdodD0iNzAwIiBwYWludC1vcmRlcj0ic3Ryb2tlIiBzdHJva2U9IiNGRkZGRkYiIHN0cm9rZS13aWR0aD0iNCIgc3Ryb2tlLWxpbmVqb2luPSJyb3VuZCI+zrg8L3RleHQ+Cjwvc3ZnPgo=)

*The same beam of sunlight, 4 wide, on a flat surface and on a tilted one.*

Face on, the beam lights a strip 4 long. Tilted 3 up for every 4 across, the same beam spreads over a strip 5 long, so **each piece of the surface gets 4/5 of the light**.

Two directions decide it:

- **N, the normal**: the direction the surface faces, at right angles to it. [The line the ray met](/raytracer/understanding-the-domain/#any-line) had one.
- **L**: the direction towards the light.

The more the surface turns away from L, the less light each piece gets. The brightness is the cosine of the angle θ\thetaθ between them. That's **Lambert's law**, from 1760.

With unit vectors, [the dot product](/raytracer/understanding-the-domain/#the-dot-product) is that cosine. On the figure, N=(−0.6,0.8)N = (-0.6, 0.8)N=(−0.6,0.8) and L=(0,1)L = (0, 1)L=(0,1), so N⋅L=0.8=45N \cdot L = 0.8 = \frac{4}{5}N⋅L=0.8=54​.

When the surface faces away from the light, N⋅LN \cdot LN⋅L is negative. It gets no light at all: 0, not a negative colour. So:

brightness=max⁡(0, N⋅L)colour seen=brightness×colour of the surface\text{brightness} = \max(0,\ N \cdot L)
\qquad
\text{colour seen} = \text{brightness} \times \text{colour of the surface}brightness=max(0, N⋅L)colour seen=brightness×colour of the surface
Our first light is **the sun**. It's so far away that L is the same at every point. A lamp's L changes from point to point: that's for later.

### Step 2: The plus, in light and shade

For a sphere, the normal at a point P goes from the centre C to P. Its length is the radius r, so:

N=P−CrN = \frac{P - C}{r}N=rP−C​
Take the sphere of the [last session's plus](/raytracer/from-pixel-to-image/step-by-step#step-3-a-loop-inside-a-loop), centre (0, 0, 6) and radius 5, and put the sun behind the eye: L=(0,0,−1)L = (0, 0, -1)L=(0,0,−1). The red points are where each ray hits.

![Left: seen from above, x across and z up the page, the sphere of radius 5 with centre C at (0, 0, 6), and the eye at (0, 0, −1). The sun is behind the eye, so the direction L towards it is (0, 0, −1) everywhere. The ray through the centre pixel hits at (0, 0, 1), where the normal N is (0, 0, −1), the same as L: brightness 1. The ray through x = 1 hits at (3, 0, 2). The 3-4-5 triangle from C to that point gives the normal there, (0.6, 0, −0.8), and its angle with L has a cosine of 0.8. Right: the 5 by 3 image from the front. The centre pixel is red at 1, its four neighbours are red at 0.8, and the ten others are black.](/raytracer/assets/images/02-the-plus-shaded-d47d56d2965b84f8d370db23e4f05236.svg)

*Left: seen from above. Right: the image, from the front.*

Fill in the table:

| Pixel | P | N | N·L | Colour |
| --- | --- | --- | --- | --- |
| (2, 1) | (0, 0, 1) |  |  |  |
| (3, 1) | (3, 0, 2) |  |  |  |
| (1, 1) | (−3, 0, 2) |  |  |  |
| (2, 0) | (0, 3, 2) |  |  |  |

<details>
<summary>Check your table</summary>

| Pixel | P | N | N·L | Colour |
| --- | --- | --- | --- | --- |
| (2, 1) | (0, 0, 1) | (0, 0, −1) | 1 | (1, 0, 0) |
| (3, 1) | (3, 0, 2) | (0.6, 0, −0.8) | 0.8 | (0.8, 0, 0) |
| (1, 1) | (−3, 0, 2) | (−0.6, 0, −0.8) | 0.8 | (0.8, 0, 0) |
| (2, 0) | (0, 3, 2) | (0, 0.6, −0.8) | 0.8 | (0.8, 0, 0) |

(3,0,2)−C=(3,0,−4)(3, 0, 2) - C = (3, 0, -4)(3,0,2)−C=(3,0,−4): **last session's 3-4-5 triangle was the normal all along**, five times too long.

</details>

**That's the new test for the loop**: 1 in the middle, 0.8 around, and black elsewhere.

What does the code need that it hasn't got? From the sphere: where it's hit, P, and which way it faces there, N, not just "hit or not". From the sky: L. And something that knows Lambert's law.

## Part 2: A material

### Step 3: Who knows how a surface takes the light?

Who should compute "max⁡(0,N⋅L)×\max(0, N \cdot L) \timesmax(0,N⋅L)× colour"? Not the camera, and not the sphere's geometry. The client said it: when light hits a surface, "some colours are absorbed and the rest bounce off". That depends on what the surface is made of: **a material**. Every film studio uses the word. Artists give each object a material, and change materials without touching the shapes.

Materials go in their own folder, **`material/`**, which uses `colour/` and `math/`. Shading scales a colour, so Colour gets a `*`, as Vector has.

```text
Today, the sphere gets light and shade, then a floor to stand on. AGENTS.md still applies: tests first, one small step at a time, simple C++, and you don't build or run anything.
First, Material: what a surface is made of. For now, a colour, and Lambert's law: a surface sends back its colour times the cosine of the angle between its normal and the direction towards the light. With unit vectors, that cosine is their dot product. When it is negative, the surface faces away from the light and gets none.
- In src/colour/: declare operator*(number, colour), which scales r, g and b, like the one for Vector. Test it: 0.5 × (1, 0.5, 0) is (0.5, 0.25, 0).
- In src/material/material.h: declare the class Material. Its constructor takes a Colour, kept in a private field _colour, and it has colour() and shade(normal, toLight), which returns a Colour. Test it in tests/material/test_material.cpp, added to tests/CMakeLists.txt, with an orange material (1, 0.5, 0) and the normal (0, 0, -1):
  - toLight (0, 0, -1): (1, 0.5, 0), the whole colour
  - toLight (0.6, 0, -0.8): (0.8, 0.4, 0)
  - toLight (1, 0, 0): black
  - toLight (0, 0, 1): black, not negative
Compare colours with requireColoursEqual. Only the declarations and the tests: no implementation yet.
```

**Check:** `Colour operator*(double t, const Colour& colour);` under the class in `colour.h`, as in `vector.h`, and:

```cpp
class Material {
  public:
    explicit Material(const Colour& colour);

    Colour colour() const;
    Colour shade(const Vector& normal, const Vector& toLight) const;

  private:
    Colour _colour;
};
```

- **`explicit`**: your AI may add it. A constructor with one parameter would otherwise convert silently, so a Colour could be passed where a Material is expected. `explicit` forbids that: you write `Material(Colour(1, 0, 0))`.
- One test per row of your table. The orange (1, 0.5, 0), rather than red, checks that g is scaled too.

Predict, then run `make test`:

```text
undefined reference to `operator*(double, Colour const&)'
undefined reference to `Material::Material(Colour const&)'
undefined reference to `Material::shade(Vector const&, Vector const&) const'
collect2: error: ld returned 1 exit status
```

### Step 4: Lambert's law in code, and break it

```text
Now implement them: operator* in src/colour/colour.cpp, and Material in src/material/material.cpp, added to CMakeLists.txt. In shade, the brightness is the dot product of normal and toLight, never below 0.
```

**Check:**

```cpp
Colour Material::shade(const Vector& normal, const Vector& toLight) const {
    double brightness = std::max(0.0, normal.dot(toLight));
    return brightness * _colour;
}
```

The formula of step 1, in two lines. `std::max` comes from `<algorithm>`. It's `0.0`, not `0`: `std::max` wants two values of the same type, and `0` is an int.

Run `make test`. It's green. From here on, the number of tests depends on how your AI splits them.

Now break it. In `src/material/material.cpp`, forget the max:

```cpp
double brightness = normal.dot(toLight);
```

Which test will fail? Run `make test`. Only the surface facing away:

```text
with expansion:
  -1.0 is within 0.000000001 of 0.0
```

A negative colour would be light that takes light away. The grazing test passes either way, because its cosine is 0. Undo it, run `make test`, and commit:

```bash
git add .
git commit -m "Material: Lambert's law"
```

## Part 3: Is a, or has a?

### Step 5: The sphere is made of a material

How does the sphere get a material? There are two ways.

![Two class diagrams. Left, inheritance: Sphere has two subclasses, MatteSphere and MirrorSphere, and Plane has two, MattePlane and MirrorPlane. Every new shape or material multiplies the classes. Right, composition: Sphere and Plane each have one Material, shown by a filled diamond on the side of the shape. A new shape or a new material is one more class.](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI4MjAiIGhlaWdodD0iMjkwIiB2aWV3Qm94PSIwIDAgODIwIDI5MCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IlR3byBjbGFzcyBkaWFncmFtcy4gTGVmdCwgaW5oZXJpdGFuY2U6IFNwaGVyZSBoYXMgdHdvIHN1YmNsYXNzZXMsIE1hdHRlU3BoZXJlIGFuZCBNaXJyb3JTcGhlcmUsIGFuZCBQbGFuZSBoYXMgdHdvLCBNYXR0ZVBsYW5lIGFuZCBNaXJyb3JQbGFuZS4gRXZlcnkgbmV3IHNoYXBlIG9yIG1hdGVyaWFsIG11bHRpcGxpZXMgdGhlIGNsYXNzZXMuIFJpZ2h0LCBjb21wb3NpdGlvbjogU3BoZXJlIGFuZCBQbGFuZSBlYWNoIGhhdmUgb25lIE1hdGVyaWFsLCBzaG93biBieSBhIGZpbGxlZCBkaWFtb25kIG9uIHRoZSBzaWRlIG9mIHRoZSBzaGFwZS4gQSBuZXcgc2hhcGUgb3IgYSBuZXcgbWF0ZXJpYWwgaXMgb25lIG1vcmUgY2xhc3MuIj4KPHJlY3Qgd2lkdGg9IjgyMCIgaGVpZ2h0PSIyOTAiIHJ4PSIxMCIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjQkJCQkJCIiBzdHJva2Utd2lkdGg9IjIiLz4KPHJlY3QgeD0iNDAuMCIgeT0iNDAuMCIgd2lkdGg9IjEzMC4wIiBoZWlnaHQ9IjQwLjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjEwNS4wIiB5PSI2Ni4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5TcGhlcmU8L3RleHQ+CjxyZWN0IHg9IjIzMC4wIiB5PSI0MC4wIiB3aWR0aD0iMTMwLjAiIGhlaWdodD0iNDAuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iMjk1LjAiIHk9IjY2LjAiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiPlBsYW5lPC90ZXh0Pgo8cmVjdCB4PSIxMC4wIiB5PSIxNzAuMCIgd2lkdGg9IjEwMC4wIiBoZWlnaHQ9IjQwLjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjYwLjAiIHk9IjE5Ni4wIiBmb250LXNpemU9IjEzIiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5NYXR0ZVNwaGVyZTwvdGV4dD4KPGxpbmUgeDE9IjYwLjAiIHkxPSIxNzAuMCIgeDI9Ijk4LjMiIHkyPSI5My40IiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iMTA1LjAsODAuMCAxMDQuMyw5Ny41IDkxLjQsOTEuMSIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPHJlY3QgeD0iMTE1LjAiIHk9IjE3MC4wIiB3aWR0aD0iMTAwLjAiIGhlaWdodD0iNDAuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iMTY1LjAiIHk9IjE5Ni4wIiBmb250LXNpemU9IjEzIiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5NaXJyb3JTcGhlcmU8L3RleHQ+CjxsaW5lIHgxPSIxNjUuMCIgeTE9IjE3MC4wIiB4Mj0iMTEzLjMiIHkyPSI5Mi41IiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iMTA1LjAsODAuMCAxMTkuOSw4OS4zIDEwNy45LDk3LjMiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxyZWN0IHg9IjIyMC4wIiB5PSIxNzAuMCIgd2lkdGg9IjEwMC4wIiBoZWlnaHQ9IjQwLjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjI3MC4wIiB5PSIxOTYuMCIgZm9udC1zaXplPSIxMyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCI+TWF0dGVQbGFuZTwvdGV4dD4KPGxpbmUgeDE9IjI3MC4wIiB5MT0iMTcwLjAiIHgyPSIyOTEuMCIgeTI9Ijk0LjUiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSIyOTUuMCw4MC4wIDI5Ny43LDk3LjMgMjgzLjgsOTMuNSIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPHJlY3QgeD0iMzI1LjAiIHk9IjE3MC4wIiB3aWR0aD0iMTAwLjAiIGhlaWdodD0iNDAuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iMzc1LjAiIHk9IjE5Ni4wIiBmb250LXNpemU9IjEzIiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj5NaXJyb3JQbGFuZTwvdGV4dD4KPGxpbmUgeDE9IjM3NS4wIiB5MT0iMTcwLjAiIHgyPSIzMDUuMCIgeTI9IjkxLjIiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSIyOTUuMCw4MC4wIDMxMS4wLDg3LjIgMzAwLjIsOTYuNyIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPHRleHQgeD0iMjE1LjAiIHk9IjI2MC4wIiBmb250LXNpemU9IjE0IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj4yIHNoYXBlcyDDlyAyIG1hdGVyaWFscyA9IDQgY2xhc3NlczwvdGV4dD4KPGxpbmUgeDE9IjQzMC4wIiB5MT0iMzAuMCIgeDI9IjQzMC4wIiB5Mj0iMjcwLjAiIHN0cm9rZT0iI0JCQkJCQiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iNCA2Ii8+CjxyZWN0IHg9IjQ3MC4wIiB5PSI0MC4wIiB3aWR0aD0iMTMwLjAiIGhlaWdodD0iNDAuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iNTM1LjAiIHk9IjY2LjAiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiPlNwaGVyZTwvdGV4dD4KPHJlY3QgeD0iNjUwLjAiIHk9IjQwLjAiIHdpZHRoPSIxMzAuMCIgaGVpZ2h0PSI0MC4wIiByeD0iNiIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSI3MTUuMCIgeT0iNjYuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCI+UGxhbmU8L3RleHQ+CjxyZWN0IHg9IjU2MC4wIiB5PSIxNzAuMCIgd2lkdGg9IjEzMC4wIiBoZWlnaHQ9IjQwLjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjYyNS4wIiB5PSIxOTYuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCI+TWF0ZXJpYWw8L3RleHQ+CjxsaW5lIHgxPSI1NDcuMiIgeTE9Ijk4LjMiIHgyPSI1OTUuMCIgeTI9IjE3MC4wIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjxwb2x5Z29uIHBvaW50cz0iNTM1LjAsODAuMCA1MzUuMyw5My4wIDU0Ny4yLDk4LjMgNTQ2LjksODUuMyIgZmlsbD0iIzIyMjIyMiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjEuNSIvPgo8bGluZSB4MT0iNzAyLjgiIHkxPSI5OC4zIiB4Mj0iNjU1LjAiIHkyPSIxNzAuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjcxNS4wLDgwLjAgNzAzLjEsODUuMyA3MDIuOCw5OC4zIDcxNC43LDkzLjAiIGZpbGw9IiMyMjIyMjIiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIxLjUiLz4KPHRleHQgeD0iNjI1LjAiIHk9IjI2MC4wIiBmb250LXNpemU9IjE0IiBmaWxsPSIjNkY2RjZGIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj4yIHNoYXBlcyArIDIgbWF0ZXJpYWxzPC90ZXh0Pgo8L3N2Zz4K)

*A hollow triangle means "is a". A filled diamond means "has a", on the side of the owner.*

- **Inheritance: a MatteSphere *is a* Sphere.** Add mirrors, and you need a MirrorSphere. Add a floor, and you need a MattePlane and a MirrorPlane. That's shapes **×** materials, and every new one multiplies the classes.
- **Composition: a Sphere *has a* Material.** That's shapes **+** materials. A sphere can even change its material while the program runs, which an object can't do with its class.

"Favour object composition over class inheritance" is a rule from *Design Patterns*, 1994, the book of the Adapter and Strategy patterns. You've used composition since the Vector class, because a Ray has two Vectors. What's new is that **the part has behaviour**, and the sphere hands it the job. That's **delegation**.

```text
A sphere is made of a material. Replace the sphere's colour with a Material: its constructor takes a Material instead of a Colour, kept in a private field _material. colour() stays, and gives the material's colour. Update every place that builds a Sphere, in main.cpp and in the tests, with Material(...) around the colour. Change nothing else.
```

**Check:**

```cpp
Sphere::Sphere(const Vector& centre, double radius, const Material& material)
    : _centre(centre), _radius(radius), _material(material) {}

Colour Sphere::colour() const { return _material.colour(); }
```

and `Material(Colour(1, 0, 0))` wherever a sphere is built.

Did `trace` change? No: it still asks the sphere for its colour, and the sphere now asks its material. Nobody outside the sphere can tell. That's encapsulation, as with Image's pixels.

Run `make test`: green, with the same tests. Run `make run`: the same flat disc. Commit:

```bash
git add .
git commit -m "A sphere has a material"
```

## Part 4: Where, and which way

### Step 6: A hit, with a point and a normal

The table of step 2 needs P and N, and `isHitBy` only says yes or no.

- The domain model already asked the ray "**where are you at t?**": that's `at(t)`. Its test uses [the client's floor](/raytracer/understanding-the-domain/#the-floor).
- The sphere should answer with t, the point, the normal and its material. Or nothing, when the ray misses.
- **`std::optional`** is a value, or nothing. In TypeScript, you'd write `Hit | undefined`.
- **Hit** holds four values with no rule linking them, so it's a **struct** with public fields. The C++ Core Guidelines use a class for values tied by a rule, like a Vector that never changes, and a struct for values that aren't.

```text
To shade a pixel, "hit or not" isn't enough: we need where the ray hits, and which way the surface faces there.
- In Ray, declare at(t), the point origin + t × direction. Test it with the client's floor: the ray from (0, 8, 0) with direction (3, -4, 0) is at (0, 8, 0) for t = 0, and at (6, 0, 0) for t = 2.
- In src/geometry/hit.h, a struct Hit with four public fields: t, point, normal and material. It's a bundle of values with no rule linking them, so no constructor and no getters.
- In Sphere, declare hit(ray), which returns a std::optional<Hit>: the nearest hit in front of the ray's origin, with t > 0, the point, the unit normal there, pointing out of the sphere, and the sphere's material. Or nothing, if there is no such hit.
Test hit next to the tests of isHitBy, with the ray from (0, 0, -1) with direction (0, 0, 1), and a red sphere of radius 5:
- centre (0, 0, 9): t = 5, point (0, 0, 4), normal (0, 0, -1), and the material's colour is red
- centre (3, 0, 9): t = 6, point (0, 0, 5), normal (-0.6, 0, -0.8)
- centre (6, 0, 9): nothing
- centre (0, 0, -11), behind the eye: nothing
Compare t with WithinAbs and tolerance, as test_vector.cpp does. Only the declarations and the tests: no implementation yet.
```

**Check:**

```cpp
struct Hit {
    double t;
    Vector point;
    Vector normal;
    Material material;
};
```

`std::optional<Hit> hit(const Ray& ray) const;` in `sphere.h`, and tests like this one:

```cpp
std::optional<Hit> hit = sphere.hit(ray);

REQUIRE(hit.has_value());
REQUIRE_THAT(hit->t, WithinAbs(5, tolerance));
requireVectorsEqual(hit->point, Vector(0, 0, 4));
requireVectorsEqual(hit->normal, Vector(0, 0, -1));
```

- **`hit->t`**: `->` reaches inside the optional. It's like `?.` in TypeScript, without the check, so check `has_value()` first.
- These are the four spheres of [the spike's tests](/raytracer/the-pinhole-spike/step-by-step#step-4-the-sphere-in-3d-with-vectors), now with where and which way. With the centre at (3, 0, 9), (0,0,5)−(3,0,9)=(−3,0,−4)(0, 0, 5) - (3, 0, 9) = (-3, 0, -4)(0,0,5)−(3,0,9)=(−3,0,−4): the 3-4-5 triangle again.

Predict, then run `make test`:

```text
undefined reference to `Ray::at(double) const'
undefined reference to `Sphere::hit(Ray const&) const'
collect2: error: ld returned 1 exit status
```

### Step 7: The hit, in code

```text
Now implement at and hit. The normal at a point P of the sphere is (P - centre) / radius.
```

**Check** `at`, then the end of `hit`, after the discriminant from the spike:

```cpp
Vector Ray::at(double t) const {
    return _origin + t * _direction;
}
```

```cpp
double t;
if (t1 > 0.0) {
    t = t1;
} else if (t2 > 0.0) {
    t = t2;
} else {
    return std::nullopt;
}

Vector point = ray.at(t);
Vector normal = (1.0 / _radius) * (point - _centre);
return Hit{t, point, normal, _material};
```

- t1 is the nearer of the two, where the ray enters. If it's behind, t2 is the answer: the eye is inside the sphere. If both are behind, there's no hit: the spike's bug, handled for good.
- `std::nullopt` is the "nothing" of an optional. `Hit{t, point, normal, _material}` fills the four fields, in order.
- `(1.0 / _radius) * (...)`: Vector has a number times a vector, and no division.
- `isHitBy` and `hit` now hold the same maths twice. That breaks DRY, but `trace` still uses `isHitBy`. The next step removes it.

Run `make test`. It's green. Commit:

```bash
git add .
git commit -m "A sphere's hit: t, point, normal and material"
```

## Part 5: Light and shade

### Step 8: The sun, test first

The sun has one direction for the whole scene. We call it **toLight**: from any point, towards the sun. `trace` and `render` need it. First the tests, from your table.

```text
Now the light. Our first light is the sun: so far away that its light comes from the same direction everywhere. We give it as toLight, the unit vector from any point towards the sun.
Add a parameter toLight to trace, after the sphere, and to Camera's render, after the sphere, passed on to trace. Don't use it in trace yet. In main.cpp, the sun shines from above, from the left and from behind the camera: toLight is (-1, 1, -1), normalised.
Then change the tests of trace, with the ray from (0, 0, -1) with direction (0, 0, 1) and a red sphere of radius 5:
- centre (0, 0, 9), toLight (0, 0, -1), the sun behind the eye: (1, 0, 0)
- centre (0, 0, 9), toLight (0.6, 0, -0.8): (0.8, 0, 0)
- centre (3, 0, 9), toLight (0, 0, -1): (0.8, 0, 0), because the normal there is (-0.6, 0, -0.8)
- centre (6, 0, 9): black
And in the plus test of render, with toLight (0, 0, -1): the centre pixel is (1, 0, 0), and its four neighbours are (0.8, 0, 0). The other ten pixels are still black.
```

**Check:** `const Vector& toLight` in `trace.h` and in `render`, and `Vector(-1, 1, -1).normalised()` in `main.cpp`. The plus test now has three kinds of pixel, for example:

```cpp
std::vector<std::string> expected = {
    "..#..",
    ".#O#.",
    "..#..",
};
```

- The first test keeps the old expected value, (1, 0, 0): with the sun behind the eye, the centre faces it.
- Your AI may leave the parameter unnamed in `trace.cpp`, as `const Vector& /* toLight */`. **An unnamed parameter is C++'s way of saying "not used yet"**, and the compiler doesn't warn about it. If it's named, the build warns `unused parameter 'toLight'`. Both are fine.

Predict: the compiler, the linker or a test? Everything is declared and defined, so it's a test: `trace` ignores the light. Run `make test`. Three tests fail, the two `trace` tests at 0.8 and the plus:

```text
with expansion:
  1.0 is within 0.000000001 of 0.8
```

**The code is there, and the answer is wrong.** Most failing tests look like this one. The link errors you've seen all week were missing code. This one is wrong code.

### Step 9: Light and shade

```text
Now make them pass: trace asks the sphere for its hit and, if there is one, asks the hit's material to shade it, with the hit's normal and toLight. After that, isHitBy and the sphere's colour() are only used by their own tests: remove them, and those tests. The tests of hit cover the same cases.
```

**Check:**

```cpp
Colour trace(const Ray& ray, const Sphere& sphere, const Vector& toLight) {
    std::optional<Hit> hit = sphere.hit(ray);
    if (!hit) {
        return Colour(0, 0, 0);
    }
    return hit->material.shade(hit->normal, toLight);
}
```

- `trace` computes no light itself. It asks the sphere where, and the material how: **delegation**.
- `isHitBy`, `colour()` and their tests are gone. No dead code, and the maths lives in one place.

Run `make test`: green. Run `make run`, and open `image.png`: **a ball**, bright at the top left, towards the sun, and dark at the bottom right.

Now move the sun to your right. In `main.cpp`, change toLight to `Vector(1, 0, 0)`. What will you see? Run `make run`, and open the image.

<details>
<summary>Check your answer</summary>

A half moon: the right half lit, brightest at the right edge, and the left half black. The sun is at right angles to your view, so it lights the side of the ball. The middle of the disc faces you, and gets N⋅L=0N \cdot L = 0N⋅L=0.

</details>

Put the sun back to `Vector(-1, 1, -1)`, run `make run`, and commit:

```bash
git add .
git commit -m "Shade the sphere with the sun"
```

## Part 6: Any shape

### Step 10: One interface for every shape

![A class diagram. Scene has toLight(), add(shape) and nearestHit(ray), and holds any number of Shapes. Shape is an interface with one method, hit(ray). Sphere, with a centre and a radius, and Plane, with a point and a normal, implement Shape, and each has one Material, with colour() and shade(normal, toLight). A third implementation is drawn dashed, with a question mark: a shape that could come later. The function trace, given a ray and a scene, uses the Scene.](data:image/svg+xml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHdpZHRoPSI3NzAiIGhlaWdodD0iNDkwIiB2aWV3Qm94PSIwIDAgNzcwIDQ5MCIgZm9udC1mYW1pbHk9Ii1hcHBsZS1zeXN0ZW0sICdIZWx2ZXRpY2EgTmV1ZScsIEFyaWFsLCBzYW5zLXNlcmlmIiByb2xlPSJpbWciIGFyaWEtbGFiZWw9IkEgY2xhc3MgZGlhZ3JhbS4gU2NlbmUgaGFzIHRvTGlnaHQoKSwgYWRkKHNoYXBlKSBhbmQgbmVhcmVzdEhpdChyYXkpLCBhbmQgaG9sZHMgYW55IG51bWJlciBvZiBTaGFwZXMuIFNoYXBlIGlzIGFuIGludGVyZmFjZSB3aXRoIG9uZSBtZXRob2QsIGhpdChyYXkpLiBTcGhlcmUsIHdpdGggYSBjZW50cmUgYW5kIGEgcmFkaXVzLCBhbmQgUGxhbmUsIHdpdGggYSBwb2ludCBhbmQgYSBub3JtYWwsIGltcGxlbWVudCBTaGFwZSwgYW5kIGVhY2ggaGFzIG9uZSBNYXRlcmlhbCwgd2l0aCBjb2xvdXIoKSBhbmQgc2hhZGUobm9ybWFsLCB0b0xpZ2h0KS4gQSB0aGlyZCBpbXBsZW1lbnRhdGlvbiBpcyBkcmF3biBkYXNoZWQsIHdpdGggYSBxdWVzdGlvbiBtYXJrOiBhIHNoYXBlIHRoYXQgY291bGQgY29tZSBsYXRlci4gVGhlIGZ1bmN0aW9uIHRyYWNlLCBnaXZlbiBhIHJheSBhbmQgYSBzY2VuZSwgdXNlcyB0aGUgU2NlbmUuIj4KPHJlY3Qgd2lkdGg9Ijc3MCIgaGVpZ2h0PSI0OTAiIHJ4PSIxMCIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjQkJCQkJCIiBzdHJva2Utd2lkdGg9IjIiLz4KPHJlY3QgeD0iMzAuMCIgeT0iNDAuMCIgd2lkdGg9IjIzMC4wIiBoZWlnaHQ9IjEyMC4wIiByeD0iNiIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSIxNDUuMCIgeT0iNjYuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCI+U2NlbmU8L3RleHQ+CjxsaW5lIHgxPSIzMC4wIiB5MT0iNzYuMCIgeDI9IjI2MC4wIiB5Mj0iNzYuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjEuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjx0ZXh0IHg9IjQ0LjAiIHk9IjEwMC4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI0MDAiPnRvTGlnaHQoKTwvdGV4dD4KPHRleHQgeD0iNDQuMCIgeT0iMTI0LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+YWRkKHNoYXBlKTwvdGV4dD4KPHRleHQgeD0iNDQuMCIgeT0iMTQ4LjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+bmVhcmVzdEhpdChyYXkpPC90ZXh0Pgo8cmVjdCB4PSIzMzAuMCIgeT0iNDAuMCIgd2lkdGg9IjIzMC4wIiBoZWlnaHQ9IjkwLjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjQ0NS4wIiB5PSI2Mi4wIiBmb250LXNpemU9IjEzIiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNDAwIj7Cq2ludGVyZmFjZcK7PC90ZXh0Pgo8dGV4dCB4PSI0NDUuMCIgeT0iODQuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCIgZm9udC1zdHlsZT0iaXRhbGljIj5TaGFwZTwvdGV4dD4KPGxpbmUgeDE9IjMzMC4wIiB5MT0iOTQuMCIgeDI9IjU2MC4wIiB5Mj0iOTQuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjEuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjx0ZXh0IHg9IjM0NC4wIiB5PSIxMTguMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIiBmb250LXN0eWxlPSJpdGFsaWMiPmhpdChyYXkpPC90ZXh0Pgo8cmVjdCB4PSIyMzAuMCIgeT0iMjMwLjAiIHdpZHRoPSIxNzAuMCIgaGVpZ2h0PSI3Mi4wIiByeD0iNiIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSIzMTUuMCIgeT0iMjU2LjAiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiPlNwaGVyZTwvdGV4dD4KPGxpbmUgeDE9IjIzMC4wIiB5MT0iMjY2LjAiIHgyPSI0MDAuMCIgeTI9IjI2Ni4wIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMS41IiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHRleHQgeD0iMjQ0LjAiIHk9IjI5MC4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI0MDAiPmNlbnRyZSwgcmFkaXVzPC90ZXh0Pgo8cmVjdCB4PSI0MzAuMCIgeT0iMjMwLjAiIHdpZHRoPSIxNzAuMCIgaGVpZ2h0PSI3Mi4wIiByeD0iNiIgZmlsbD0iI0ZGRkZGRiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIuNSIvPgo8dGV4dCB4PSI1MTUuMCIgeT0iMjU2LjAiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiPlBsYW5lPC90ZXh0Pgo8bGluZSB4MT0iNDMwLjAiIHkxPSIyNjYuMCIgeDI9IjYwMC4wIiB5Mj0iMjY2LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8dGV4dCB4PSI0NDQuMCIgeT0iMjkwLjAiIGZvbnQtc2l6ZT0iMTUiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+cG9pbnQsIG5vcm1hbDwvdGV4dD4KPHJlY3QgeD0iNjMwLjAiIHk9IjIzMC4wIiB3aWR0aD0iMTEwLjAiIGhlaWdodD0iNDAuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzlFOUU5RSIgc3Ryb2tlLXdpZHRoPSIyLjUiIHN0cm9rZS1kYXNoYXJyYXk9IjggNiIvPgo8dGV4dCB4PSI2ODUuMCIgeT0iMjU2LjAiIGZvbnQtc2l6ZT0iMTciIGZpbGw9IiM5RTlFOUUiIHRleHQtYW5jaG9yPSJtaWRkbGUiIGZvbnQtd2VpZ2h0PSI3MDAiPj88L3RleHQ+CjxyZWN0IHg9IjMzMC4wIiB5PSIzODAuMCIgd2lkdGg9IjIzMC4wIiBoZWlnaHQ9Ijk2LjAiIHJ4PSI2IiBmaWxsPSIjRkZGRkZGIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMi41Ii8+Cjx0ZXh0IHg9IjQ0NS4wIiB5PSI0MDYuMCIgZm9udC1zaXplPSIxNyIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9Im1pZGRsZSIgZm9udC13ZWlnaHQ9IjcwMCI+TWF0ZXJpYWw8L3RleHQ+CjxsaW5lIHgxPSIzMzAuMCIgeTE9IjQxNi4wIiB4Mj0iNTYwLjAiIHkyPSI0MTYuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjEuNSIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIi8+Cjx0ZXh0IHg9IjM0NC4wIiB5PSI0NDAuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIj5jb2xvdXIoKTwvdGV4dD4KPHRleHQgeD0iMzQ0LjAiIHk9IjQ2NC4wIiBmb250LXNpemU9IjE1IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ic3RhcnQiIGZvbnQtd2VpZ2h0PSI0MDAiPnNoYWRlKG5vcm1hbCwgdG9MaWdodCk8L3RleHQ+CjxyZWN0IHg9IjMwLjAiIHk9IjIzMC4wIiB3aWR0aD0iMTUwLjAiIGhlaWdodD0iNzIuMCIgcng9IjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyLjUiLz4KPHRleHQgeD0iMTA1LjAiIHk9IjI1Ni4wIiBmb250LXNpemU9IjE3IiBmaWxsPSIjMjIyMjIyIiB0ZXh0LWFuY2hvcj0ibWlkZGxlIiBmb250LXdlaWdodD0iNzAwIj50cmFjZTwvdGV4dD4KPGxpbmUgeDE9IjMwLjAiIHkxPSIyNjYuMCIgeDI9IjE4MC4wIiB5Mj0iMjY2LjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIxLjUiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8dGV4dCB4PSI0NC4wIiB5PSIyOTAuMCIgZm9udC1zaXplPSIxNSIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIj4ocmF5LCBzY2VuZSk8L3RleHQ+CjxsaW5lIHgxPSIyODIuMCIgeTE9IjEwMC4wIiB4Mj0iMzMwLjAiIHkyPSIxMDAuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjI2MC4wLDEwMC4wIDI3MS4wLDEwNy4wIDI4Mi4wLDEwMC4wIDI3MS4wLDkzLjAiIGZpbGw9IiMyMjIyMjIiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIxLjUiLz4KPHRleHQgeD0iMzE4LjAiIHk9IjkyLjAiIGZvbnQtc2l6ZT0iMTYiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJlbmQiIGZvbnQtd2VpZ2h0PSI0MDAiPio8L3RleHQ+CjxsaW5lIHgxPSIzMTUuMCIgeTE9IjIzMC4wIiB4Mj0iMzk5LjciIHkyPSIxNDAuOSIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iOCA2Ii8+Cjxwb2x5Z29uIHBvaW50cz0iNDEwLjAsMTMwLjAgNDA0LjIsMTQ2LjYgMzkzLjgsMTM2LjYiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSI1MTUuMCIgeTE9IjIzMC4wIiB4Mj0iNDc2LjIiIHkyPSIxNDMuNyIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iOCA2Ii8+Cjxwb2x5Z29uIHBvaW50cz0iNDcwLjAsMTMwLjAgNDgzLjEsMTQxLjYgNDcwLjAsMTQ3LjUiIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSI2ODUuMCIgeTE9IjIzMC4wIiB4Mj0iNTQyLjYiIHkyPSIxMzguMSIgc3Ryb2tlPSIjOUU5RTlFIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIgc3Ryb2tlLWRhc2hhcnJheT0iOCA2Ii8+Cjxwb2x5Z29uIHBvaW50cz0iNTMwLjAsMTMwLjAgNTQ3LjMsMTMyLjYgNTM5LjUsMTQ0LjciIGZpbGw9IiNGRkZGRkYiIHN0cm9rZT0iIzlFOUU5RSIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWpvaW49InJvdW5kIi8+CjxsaW5lIHgxPSIzMzEuMiIgeTE9IjMxNi45IiB4Mj0iNDAwLjAiIHkyPSIzODAuMCIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lY2FwPSJyb3VuZCIvPgo8cG9seWdvbiBwb2ludHM9IjMxNS4wLDMwMi4wIDMxOC40LDMxNC42IDMzMS4yLDMxNi45IDMyNy44LDMwNC4zIiBmaWxsPSIjMjIyMjIyIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMS41Ii8+Cjx0ZXh0IHg9IjQwOC4wIiB5PSIzNzIuMCIgZm9udC1zaXplPSIxNCIgZmlsbD0iIzIyMjIyMiIgdGV4dC1hbmNob3I9InN0YXJ0IiBmb250LXdlaWdodD0iNDAwIj4xPC90ZXh0Pgo8bGluZSB4MT0iNTA4LjMiIHkxPSIzMjMuMCIgeDI9IjQ5MC4wIiB5Mj0iMzgwLjAiIHN0cm9rZT0iIzIyMjIyMiIgc3Ryb2tlLXdpZHRoPSIyIiBzdHJva2UtbGluZWNhcD0icm91bmQiLz4KPHBvbHlnb24gcG9pbnRzPSI1MTUuMCwzMDIuMCA1MDUuMCwzMTAuMyA1MDguMywzMjMuMCA1MTguMywzMTQuNiIgZmlsbD0iIzIyMjIyMiIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjEuNSIvPgo8dGV4dCB4PSI0OTguMCIgeT0iMzcyLjAiIGZvbnQtc2l6ZT0iMTQiIGZpbGw9IiMyMjIyMjIiIHRleHQtYW5jaG9yPSJzdGFydCIgZm9udC13ZWlnaHQ9IjQwMCI+MTwvdGV4dD4KPGxpbmUgeDE9IjEwNS4wIiB5MT0iMjMwLjAiIHgyPSIxMDUuMCIgeTI9IjE2MC4wIiBzdHJva2U9IiMyMjIyMjIiIHN0cm9rZS13aWR0aD0iMiIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtZGFzaGFycmF5PSI4IDYiLz4KPHBvbHlsaW5lIHBvaW50cz0iMTEyLjAsMTc0LjAgMTA1LjAsMTYwLjAgOTguMCwxNzQuMCIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjMjIyMjIyIiBzdHJva2Utd2lkdGg9IjIiIHN0cm9rZS1saW5lam9pbj0icm91bmQiLz4KPC9zdmc+Cg==)

*Where this part ends. The filled diamond from Scene to Shape means the scene owns any number of them.*

[The table of principles](/raytracer/the-vector-class/step-by-step#step-15-the-principles) said it: "A new shape shouldn't mean editing the render loop", and "The renderer knows 'a shape', not 'a sphere'". The last review parked "`render` takes one Sphere" for this moment.

- ImageSaver has one method, `save`. **Shape has one method, `hit`**: it's all `trace` needs to know about anything in the world.
- **Polymorphism**: one call, `shape.hit(ray)`, and the object decides which code runs. That's `virtual`, at work.
- The last review wrote ImageSaver's promise in a comment. This time, **the promise comes with the interface**.

```text
Before a second shape, the interface every shape will share, as ImageSaver does for savers. In src/geometry/shape.h, an abstract class Shape, with a virtual destructor and one pure virtual method, std::optional<Hit> hit(const Ray& ray) const. Above it, say in one comment what every shape promises: its nearest hit in front of the ray's origin, with t > 0 and a unit normal, or nothing. Sphere implements Shape. Change nothing else.
```

**Check:**

```cpp
class Shape {
  public:
    virtual ~Shape() = default;

    // Every shape gives its nearest hit in front of the ray's origin, with t > 0 and a unit normal, or nothing.
    virtual std::optional<Hit> hit(const Ray& ray) const = 0;
};
```

and `class Sphere : public Shape`, with `override` on `hit`. Read the comment as a contract: the sphere keeps it, with t > 0 and a normal of length r/r=1r / r = 1r/r=1.

Run `make test`: green, with the same tests. Commit.

### Step 11: The floor, in 3D

Go back to [a ray meeting any line](/raytracer/understanding-the-domain/#any-line):

t=n⋅(Q−O)n⋅Dt = \frac{n \cdot (Q - O)}{n \cdot D}t=n⋅Dn⋅(Q−O)​
with n⋅D=0n \cdot D = 0n⋅D=0 when the ray is parallel, and t≤0t \le 0t≤0 when the line is behind it. In 3D, the line becomes a **plane**, given by a point Q on it and its normal n, and the formula doesn't change. The numbers of that page still work, with z = 0. A plane faces the same way everywhere, so **its normal is n**, made length 1: (3, 4, 0) becomes (0.6, 0.8, 0).

```text
Now a plane: the client's floor, in 3D. A plane is a point Q on it and its normal n. A ray hits it at t = n·(Q - O) / (n·D). If n·D is 0, the ray is parallel to the plane, and if t is not above 0, the plane is behind the ray: no hit, in both cases.
In src/geometry/plane.h, declare a class Plane that implements Shape. Its constructor takes a point, a normal and a Material. It keeps the normal normalised, in a private field _normal, and its hits have that normal. Test it in tests/geometry/test_plane.cpp, added to tests/CMakeLists.txt, with the client's numbers and a green material:
- the floor: point (0, 0, 0), normal (0, 1, 0), and the ray from (0, 8, 0) with direction (3, -4, 0): t = 2, point (6, 0, 0), normal (0, 1, 0), and the material's colour is green
- the line 3x + 4y = 24: point (8, 0, 0), normal (3, 4, 0), and the ray from (-8, 0, 0) with direction (4, 3, 0): t = 2, point (0, 6, 0), normal (0.6, 0.8, 0)
- the floor, with the direction (5, 0, 0): nothing, it's parallel
- the floor, with the direction (3, 4, 0): nothing, it's behind
Only the declaration and the tests: no implementation yet.
```

**Check:** `class Plane : public Shape`, with `_point`, `_normal` and `_material`, and four tests with the numbers of that page.

Predict, then run `make test`:

```text
undefined reference to `Plane::Plane(Vector const&, Vector const&, Material const&)'
undefined reference to `Plane::hit(Ray const&) const'
undefined reference to `vtable for Plane'
collect2: error: ld returned 1 exit status
```

The vtable again: Plane has a virtual method, and no code for it yet.

### Step 12: The plane, in code, and break it

```text
Now implement Plane in src/geometry/plane.cpp, and add it to CMakeLists.txt.
```

**Check:**

```cpp
Plane::Plane(const Vector& point, const Vector& normal, const Material& material)
    : _point(point), _normal(normal.normalised()), _material(material) {}

std::optional<Hit> Plane::hit(const Ray& ray) const {
    double nDotD = _normal.dot(ray.direction());
    if (nDotD == 0.0) {
        return std::nullopt;
    }

    double t = _normal.dot(_point - ray.origin()) / nDotD;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
```

- The formula of step 11, line for line. **`ray.at(t)` again**: written once, in Ray, and used by both shapes.
- `nDotD == 0.0` compares doubles with `==`. Here it means "exactly parallel", which is what the numbers of the tests give. Note it for the review.

Run `make test`. It's green.

Now break it. In `src/geometry/plane.cpp`, delete the three lines of `if (t <= 0.0)`. Which test will fail? Run `make test`. Only "behind":

```text
with expansion:
  !true
```

"A hit only counts if t > 0": the client's rule, and the spike's sphere behind the eye. Every shape must keep it, and it's in Shape's promise. Undo it, run `make test`, and commit:

```bash
git add .
git commit -m "Plane: the floor in 3D"
```

### Step 13: A scene, test first

With two shapes, a ray can hit both. The pixel takes the colour of the nearest: the client's "what does it hit first?". Something has to hold the shapes and the sun: **a Scene**, in its own folder, `scene/`. `render/` uses `scene/`, which uses `geometry/`.

**Who owns the shapes?** In TypeScript, the garbage collector frees an object when nothing refers to it any more. In C++, every object has an owner, which destroys it. Here, the scene owns its shapes.

- A list of Shapes can't hold a Sphere and a Plane directly. They aren't the same size, and a Shape itself can't be created, because it's abstract. So the list holds **pointers** to them.
- **`std::unique_ptr<Shape>`** is a pointer that is the only owner of its object. When the scene goes, its shapes go with it. `std::make_unique<Sphere>(...)` creates a sphere and hands back its owner.
- Why not create the shapes in `main` and point to them? Today it would work. Later, shapes will come from a file, and `main` won't know how many there are. Someone has to own them.

```text
With two shapes, a ray can hit both, and the pixel shows the nearest. A Scene holds the shapes and the sun.
In src/scene/scene.h, declare a class Scene. Its constructor takes toLight, and it has toLight(), add(shape) and nearestHit(ray). The scene owns its shapes, and each can be any Shape: keep them in a private field std::vector<std::unique_ptr<Shape>> _shapes, and add takes a std::unique_ptr<Shape>. nearestHit returns the hit with the smallest t among all the shapes, or nothing. Test it in tests/scene/test_scene.cpp, added to tests/CMakeLists.txt, with the ray from (0, 0, -1) with direction (0, 0, 1), and a red sphere with centre (0, 0, 9) and radius 5, which it hits at t = 5:
- the sphere, then a blue plane through (0, 0, 2) with normal (0, 0, -1): the hit is the plane's, at t = 3
- the sphere, then a blue plane through (0, 0, 20) with normal (0, 0, -1): the hit is the sphere's, at t = 5
- only a sphere with centre (6, 0, 9): nothing
Check the t and the colour of the hit's material. Only the declaration and the tests: no implementation yet.
```

**Check** the header, and the tests:

```cpp
Scene scene(Vector(0, 0, -1));
scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
scene.add(std::make_unique<Plane>(Vector(0, 0, 2), Vector(0, 0, -1), Material(Colour(0, 0, 1))));
```

Draw it, seen from above: the eye, the ray along z, a wall across it at z = 2, the sphere hit at z = 4, and a wall at z = 20. **The nearer shape is added second in one test, and first in the other.** Why both? The next step answers it.

Run `make test`: a link error for `Scene`'s constructor, `add` and `nearestHit`.

### Step 14: The nearest, and break it

```text
Now implement Scene in src/scene/scene.cpp, and add it to CMakeLists.txt.
```

**Check:**

```cpp
void Scene::add(std::unique_ptr<Shape> shape) {
    _shapes.push_back(std::move(shape));
}

std::optional<Hit> Scene::nearestHit(const Ray& ray) const {
    std::optional<Hit> nearest;
    for (const std::unique_ptr<Shape>& shape : _shapes) {
        std::optional<Hit> hit = shape->hit(ray);
        if (hit && (!nearest || hit->t < nearest->t)) {
            nearest = hit;
        }
    }
    return nearest;
}
```

- **`shape->hit(ray)` is polymorphism at work.** One line, and the sphere's maths or the plane's runs, decided while the program runs.
- **`std::move`**: a `unique_ptr` can't be copied, since there is only one owner. It can be moved, and `add` hands it over to the list.
- `std::optional<Hit> nearest;` starts empty. The condition reads: "no nearest yet, or this one is nearer".

Run `make test`. It's green.

Now break it: in `nearestHit`, turn `<` into `>`, so that the farthest wins. Which tests will fail? Run `make test`: the two with both shapes.

And if the code kept **the first hit it found**? Only the test where the nearer shape comes second would fail. **That's why the tests use both orders**: with one order only, that bug gets through. Undo it, run `make test`, and commit:

```bash
git add .
git commit -m "Scene: the nearest hit among all shapes"
```

### Step 15: The scene in the picture

```text
Now trace and render take a Scene, instead of a sphere and toLight: trace(ray, scene) and render(scene, width, height). trace shades the scene's nearest hit with the scene's toLight. Update the tests of trace and render: each builds a Scene with the same sphere and toLight as before, and expects the same colours. In main.cpp, build a scene with the same sun and sphere, and add a grey floor under the sphere: a plane through (0, -5, 0) with normal (0, 1, 0) and the colour (0.8, 0.8, 0.8).
```

**Check:**

```cpp
Colour trace(const Ray& ray, const Scene& scene) {
    std::optional<Hit> hit = scene.nearestHit(ray);
    if (!hit) {
        return Colour(0, 0, 0);
    }
    return hit->material.shade(hit->normal, scene.toLight());
}
```

`Image render(const Scene& scene, int width, int height) const;`, and in `main.cpp`:

```cpp
Scene scene(Vector(-1, 1, -1).normalised());
scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(1, 0, 0))));
scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), Material(Colour(0.8, 0.8, 0.8))));
```

- Does `trace` know about Plane? Does Camera? No: they know a Scene, and the Scene knows "a Shape". **That's dependency inversion**: the high-level code depends on the abstraction. Only `main` names Sphere and Plane, because that's where the concrete choices are made, as with PngSaver.
- A sphere and toLight always travelled together, and they are the world. They became one object. Martin Fowler calls this refactoring **Introduce Parameter Object**.

Run `make test`: green, with the same expected values. Run `make run`, and open the image: **a shaded ball on a grey floor**, which stops at the horizon, half way up.

<details>
<summary>Why is the floor one flat grey? And where's the ball's shadow?</summary>

The sun's L is the same everywhere, and so is the plane's N, so N⋅LN \cdot LN⋅L is the same at every point of the floor: 13×0.8≈0.46\frac{1}{\sqrt{3}} \times 0.8 \approx 0.463​1​×0.8≈0.46.

There's no shadow because nothing asks whether the sun is hidden. A shadow takes a second ray, from the hit towards the sun.

</details>

Commit:

```bash
git add .
git commit -m "Render a scene: a sphere on a floor"
```

## Part 7: The tech lead's review

### Step 16: Review it yourself, then ask

At the end of the Vector class, [the table of principles](/raytracer/the-vector-class/step-by-step#step-15-the-principles) said that O, L, I and D would come with the second shape. Here it is.

**Review it yourself first.** Go through the table, line by line, for this session's code. Does each principle apply now? Is it respected? Then answer one more question: **to add a new kind of shape, which existing files would have to change?** Write your answers down, then ask:

```text
Act as the tech lead of this project. Review what we wrote today: Colour, Material, Ray, Hit, Shape, Sphere, Plane, Scene, trace, Camera, main.cpp and their tests, against SOLID, DRY and Clean Code. There are two shapes now: for each of S, O, L, I and D, say how it applies and whether it is respected. Then say which existing files would have to change to add a new kind of shape, a cylinder for example. Point to the exact lines. Don't invent problems. Don't change any code.
```

Your AI may ask to run a command that prints the files. It only reads, so you can allow it, or refuse: the review comes either way.

Compare its answer with yours, and check its line numbers and its claims. In one of our rehearsals, the review said "DRY and Clean Code: no issues", while a branch of `Sphere::hit` had no test at all. **"No issues" is a claim to check, like any other.**

<details>
<summary>Where SOLID stands</summary>

| Principle | Today | In our code |
| --- | --- | --- |
| S | **Applies, respected** | Material knows the light, each shape its own maths, Scene the nearest hit, and `trace` the colour of one ray. **Camera still has two reasons to change**: how rays leave the eye, and the loop |
| O | **Applies, respected for shapes** | A new shape is a new class. Not yet for lights or materials: there's one of each |
| L | **Applies, respected** | The promise is written above `hit`, and both shapes keep it: t > 0 and a unit normal. `nearestHit` compares the t of different shapes, which only works because they all keep it |
| I | **Applies, respected** | One method |
| D | **Applies, respected** | `trace` and Camera know Scene, and Scene knows Shape. Only `main` names Sphere and Plane |

And the last question: **no existing class changes.** A new shape touches the two CMake lists, and `main` if it's in the picture.

</details>

For each finding, decide: **fix, park, keep or reject**, and say why.

<details>
<summary>What the class decided</summary>

| Finding | Decision | Why |
| --- | --- | --- |
| The branch of `Sphere::hit` for a ray that starts inside the sphere has no test | **Fix** | It was written without a failing test, and nothing notices if it goes. **Every branch earns a test** |
| `shade` needs unit vectors, and nothing says so. Plane normalises its normal, Scene doesn't normalise toLight, and `main` does it by hand | **Fix** | One rule, applied three ways. Write the promise where `shade` is, and let the scene normalise, as the plane does |
| Camera has two reasons to change | Park | Split it when the loop changes, for example when the work is spread over many machines |
| One light, a direction, held by the Scene | Park | A lamp would be a second kind of light: an interface then |
| Material is one concrete class, with one law | Park | Mirrors will be a second material. Then we'll know what `shade` needs |
| Each shape has a `_material` field, and passes it into its Hit | Park | Three lines of plumbing, not knowledge. Decide with the third shape |
| `sphere.h` still includes `colour/colour.h` | **Fix in passing** | One line, if your project has it |
| Comments in the tests that say "this morning's" or "the board's" | **Fix** | They age. Say what the test checks, not when it was written |
| `Material::colour()` and `Hit::point` are only read by tests | **Keep** | The tests need to tell materials apart, and the point is part of a hit |
| `nDotD == 0.0` compares doubles | **Keep** | Exactly 0 is what division by zero needs. A nearly parallel ray gives a hit far away, which is right |
| The same ray and sphere written out in every test | Reject | Numbers in plain sight read like a specification. Your call |

</details>

### Step 17: Apply the fixes, and write your decisions down

```text
We'll fix two things now, and park the rest:
- the branch of Sphere::hit for a ray that starts inside the sphere has no test. Add one: the ray from (0, 0, -1) with direction (0, 0, 1), and a sphere with centre (0, 0, 1) and radius 5, around the eye: t = 7, point (0, 0, 6), normal (0, 0, 1)
- shade expects unit vectors, and nothing says so: say it in one comment above shade, in material.h. Plane normalises its normal, but Scene keeps toLight as it is given: make Scene normalise it in its constructor, as Plane does. Test that a scene made with toLight (0, 3, -4) gives back (0, 0.6, -0.8), and pass (-1, 1, -1) to it in main.cpp as it is
Don't change any other expected value.
```

Work out the new sphere test before you read it: L=O−C=(0,0,−2)L = O - C = (0, 0, -2)L=O−C=(0,0,−2), so a=1a = 1a=1, b=−4b = -4b=−4, c=4−25=−21c = 4 - 25 = -21c=4−25=−21 and Δ=16+84=100\Delta = 16 + 84 = 100Δ=16+84=100. The two roots are t=−3t = -3t=−3, behind the eye, and t=7t = 7t=7, in front. The point is (0,0,6)(0, 0, 6)(0,0,6), and the normal, (0,0,6)−(0,0,1)5=(0,0,1)\frac{(0, 0, 6) - (0, 0, 1)}{5} = (0, 0, 1)5(0,0,6)−(0,0,1)​=(0,0,1), points out of the sphere, away from the eye.

**Check:**

- a new sphere test with those numbers;
- `// normal and toLight must be unit vectors.` above `shade`;
- `_toLight(toLight.normalised())` in Scene's constructor, with its test;
- `Scene scene(Vector(-1, 1, -1));` in `main.cpp`.

Run `make test`. It's green, and the new sphere test passed at once: the code was already there. So prove that it can fail. In `src/geometry/sphere.cpp`, delete the `else if (t2 > 0.0)` branch, and run `make test`. The new test fails, and only that one. Before this step, every test passed without that branch.

Undo it, run `make test` and `make run`, and check that the picture hasn't changed. Commit:

```bash
git add .
git commit -m "Tech lead review: the ray inside the sphere, unit vectors"
```

Then bring your project's documents up to date:

- **Your domain model.** Sphere has a **Material**, Plane joins it, both are **Shapes**, and a **Scene** holds them with the sun. The figure of step 10 is the result.
- **An ADR: "a shape has a material".** Composition rather than inheritance is a decision about the architecture: give the reason, and the option you didn't take. The [example ADR](/raytracer/the-vector-class/reference-files#an-example-adr) shows the expected length and tone.

Commit and push:

```bash
git add .
git commit -m "Domain model and ADR: a shape has a material"
git push
```

Your project is now where it should be at the end of the week. [Milestone m1](/raytracer/shading-and-shapes/milestone-m1) says how to hand it in.

## What to remember

- **Lambert's law:** brightness = max(0, N·L), with unit vectors. A sphere's normal is (P − C) / r, and a plane's is the same everywhere.
- **Composition:** a sphere *has a* material, and hands it the light. Shapes + materials, not shapes × materials.
- **Polymorphism:** `trace` asks "a shape", never "a sphere". A new shape is a new class.
- **SOLID:** O, L, I and D, for shapes, as the Vector class's table promised.
- **Ownership:** in C++, every object has an owner. A `unique_ptr` is the only one.
- **A failing test that runs** is the usual red. And a test with only one order of shapes lets a bug through.

## Questions you may have

- **Why the sun, and not a lamp?** With the sun, L is the same everywhere, so every number in the maths is exact. A lamp's L is (lamp − P), normalised, at each point. It's one more line, and a second kind of light: an interface, when it comes.
- **Why is the dark side pitch black?** Nothing lights it. In a real room, light bounces off the walls and fills the shadows. Some ray tracers add a constant "ambient" light. Ours will get light from other surfaces once rays bounce.
- **Why `std::optional`, and not a `bool`, or −1 for no hit?** A bool says nothing about where. −1 is a value that means "no value", and nothing forces the caller to check it. An optional has to be opened, and its type says it may be empty.
- **Why `unique_ptr`, and not a vector of Shapes?** A Shape can't be created, because it's abstract, and a vector of Spheres can't hold a Plane. Copying a Sphere into a Shape would also lose everything that makes it a sphere. That's called slicing.
- **Why not `shared_ptr`?** That's for an object with several owners. A shape has one: the scene.
- **What does `virtual` cost now?** One look-up per call, and `hit` runs once per shape per pixel: 240,000 times for our picture. It's still nothing next to the maths inside `hit`.
- **Why does the floor stop half way up?** It's flat and endless, so it meets the sky at the horizon, which is at the height of the eye: y = 0, the middle of the screen.
- **What if the camera is under the floor?** The ray hits the floor from below, where its normal points away from the camera. The sun is above, so N⋅L<0N \cdot L < 0N⋅L<0, and the floor is black. Our plane only lights one side.
- **Could the Scene itself be a Shape?** It answers the same question: "what does this ray hit first?". That's the **Composite** pattern, a group of shapes that is itself a shape. It's useful for models made of many parts.

## If something goes wrong

### The AI writes the implementation in a "declaration only" step

Reject the change, or run `git restore .`, and ask for the declarations and the tests only.

### `'REQUIRE_THAT' was not declared in this scope`, in step 6

The test uses `WithinAbs` without its header. Ask your AI to include `<catch2/matchers/catch_matchers_floating_point.hpp>`, as `test_vector.cpp` does. In one of our rehearsals, with an earlier wording of the prompt, the AI claimed that the helper header brought it in. It doesn't.

### Step 8 is green

The AI used `toLight` in `trace`, although the prompt said not to. Read what it wrote, compare it with step 9, and go on.

### The ball is black, or lit from the wrong side

Check toLight in `main.cpp`: (−1, 1, −1), normalised. Up is +y, left is −x, and behind the camera is −z.

### `use of deleted function` and `unique_ptr`

A `unique_ptr` was copied. Ask for `std::move` in `add`, and for the loop in `nearestHit` to take each shape by `const` reference.

### The floor is missing, or black

Check its point and normal: (0, −5, 0) and (0, 1, 0). With the normal (0, −1, 0), it faces down, away from the sun, and it's as black as the sky.

### A step goes wrong and you can't fix it

Go back to your last commit, and try the step again:

```bash
git restore .
git clean -fd src tests    # only if the step created a new file
```

If it goes wrong twice, take the code from the [reference files](/raytracer/shading-and-shapes/reference-files) and move on.

### CMake says the cache is from a different directory

The AI built outside the container. See [the project setup](/raytracer/project-setup/step-by-step#cmake-says-the-cache-is-from-a-different-directory).
