> **Section:** NEW | **Page 41/43:** The demo | **URL:** https://learn.glassworks.tech/raytracer/distributed-rendering/the-demo

# The demo

> **TL;DR**
> Before your group builds its own farm, the class runs a toy one together: the client's gateway on the teacher's laptop, a toy controller, and a worker on every laptop in the room. Nothing is rendered: the controller deals out squares of an image, and each worker waits a moment before sending its square back. You start your worker exactly as you will on evaluation day: the same command, with your own port.

## The example farm

[raytracer-distributed-example](https://dev.glassworks.tech/courses/raytracer/raytracer-distributed-example) is a controller and a worker in C++, with the two commands every group's project must have: see [What your project must do](/raytracer/distributed-rendering/the-clients-farm#what-your-project-must-do).

- **The controller** splits an image into 300 squares, deals them out over TCP, one at a time, and puts the image back together in `runs/`.
- **A worker** waits between 1 and 3 seconds for each square, as if it were rendering, then sends it back unchanged.
- **A square whose worker goes away, or goes silent,** goes to another worker.

Its `docs/rfc.md` is a toy RFC, for its toy protocol. Read it as an example of what an RFC pins down, not as the answer: it leaves out the scene, the rendering rules, a version for the protocol, how results are checked and the report, and the class's RFC chooses its own protocol.

## Before the demo: build it

The build downloads its libraries, so do it before the demo starts. In a terminal on your laptop:

```bash
git clone https://dev.glassworks.tech/courses/raytracer/raytracer-distributed-example.git
```

Open the folder in VS Code, then run **Dev Containers: Reopen in Container**. In the container's terminal:

```bash
make build
make run
```

`make run` is a whole farm on your laptop: a controller and four workers, in one program. About ten seconds later, the image is in `runs/`, with `report.json`, which says who did how many squares.

## During the demo: your worker

1. **Find your line.** The teacher puts the farm's page on the screen: `http://<address>:8080/workers`. Find your name.
2. **Run it** in the example's dev container, and leave it running:

  ```bash
  make worker CONTROLLER=<address>:<your port> GROUP=<your group> LOGIN=<your login>
  ```

  The port after the address is yours: the gateway knows your worker by it. Use your own line, not a neighbour's.
3. **Watch the dashboard**, `http://<address>:8080/`. Your name turns grey: your worker is waiting at the gateway for a controller.

Then the teacher puts the example's controller on stage, and starts it:

- every worker in the room connects to it, through the gateway, and your name turns green;
- the controller's output is on the dashboard: who joined, and the progress;
- a few seconds in, the gateway breaks three workers on purpose: one crashes, one freezes, one loses its network. Watch the controller notice, and give their squares to others;
- the image is saved, and the controller stops. Your worker waits for the next one. Ctrl-C stops it.

## What to look for

- **The crash is noticed at once:** the connection closes. The freeze and the cut are noticed only when a timeout runs out. Only a clock can tell silence from slowness: see [what can go wrong](/raytracer/distributed-rendering/the-request#what-can-go-wrong).
- **In the code**, in the example's `README.md`: a thread for each worker in `Controller::work`, the shared queue in `TaskQueue::giveBack`, and reads that give up at a deadline in `net/connection`.
- **What it leaves to you:** the scene and how it reaches workers, rendering, a version for the protocol, checking results, and the report. That's what the RFC is for.

## Next

[The client's farm](/raytracer/distributed-rendering/the-clients-farm): how the client runs your group's controller and your workers, and what your project must do.
