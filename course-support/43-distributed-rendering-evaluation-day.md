> **Section:** NEW | **Page 43/43:** Evaluation day | **URL:** https://learn.glassworks.tech/raytracer/distributed-rendering/evaluation-day

# Evaluation day

> **TL;DR**
> On **Monday 4 January**, the client runs each group's controller in turn, on its farm, from your tag `m3`, due Monday 4 January at 12:30. Every worker in the room works for every render: you start yours once, and leave it. During each render, the client's gateway breaks some workers on purpose, and you won't know whose. There's nothing to hand in: the client keeps what your controller saves, and records everything. **The minimum: every one of you runs a worker that connects through the gateway, and gets work accepted by other groups' controllers.**

## The morning

| When | What |
| --- | --- |
| 9:00 | Preparation. Build your worker in your project's dev container, while there's internet |
| 9:45 | Push your work to `main`: the rehearsal's controllers are built from it |
| 10:00 | **Rehearsal** on the client's farm: each group's controller in turn, a short render, every worker in the room |
| 12:30 | Tag `m3` on your group's project, and push it. The client builds every controller from it |

```bash
git tag m3
git push origin m3
```

## The afternoon

At 13:30, check out your group's `m3`, build your worker, and start it with your own line from `http://<address>:8080/workers`. Leave it running until the end. Then the order of the groups is drawn.

Then each group, in turn, for about 20 minutes:

1. **The client puts your group on stage.** Your controller starts on the client's laptop, with the scene, and its output is on the second screen.
2. **Go:** as soon as it listens, every worker in the room connects to it through the gateway, and the timer starts.
3. **During the render**, the gateway breaks three workers from other groups: a crash, a freeze and a cut. Each shows on the dashboard as it happens.
4. **The image on the screen.** You explain your controller's summary: who connected, how the work was shared out, what happened at each failure. The class asks questions.

The scene is the same for every group, and the client gives it to each controller. You can already see what it looks like: the client's render of it is in the [RFC repository](https://github.com/glassworks/raytracer-rfc), in `client/test-scene.png`. It's built from the same models and kinds of objects as set 1, and its file will follow the final RFC.

The rules:

- **Your controller may be restarted once** during your render. A second crash ends it.
- **Don't touch your worker** during the afternoon. If it crashes by itself, start it again: it loses the work it lost.

### Be ready

- **Everything on [What your project must do](/raytracer/distributed-rendering/the-clients-farm#what-your-project-must-do).** The client runs your project exactly that way, and doesn't adapt to it.
- **Try it at the first test together and at the rehearsal**, not at 13:30: a controller that doesn't build or start there won't on the day.
- **Know your line**: your port, your group's name as on the sign-up sheet, and your GitHub login.
- **Bring your charger.**

## How you are evaluated

Everything is measured from the client's record, kept by the gateway: every connection, task and result, with its time, on one clock. And from what your controller saved in `runs/`.

### Your group: the controller

During your own render:

- **It finishes**, and saves the final image. Without this, the rest of the controller is 0, except the report.
- **The image is complete:** every tile, once, in its place.
- **Each failure:** its work given to another worker within 30 seconds of the moment the gateway broke the connection, the render carries on, and a worker that comes back is used again.
- **How fast:** the total time, and how quickly a free worker gets new work, compared with the other groups.
- **The report** follows the RFC, and the summary says who, how and how long.

Your controller isn't marked down for other groups' wrong results: that's their worker's mark.

### Your group: the worker

In every render, the results your group's workers sent, as the gateway recorded them:

- **The minimum:** your workers connect to other groups' controllers, and get work accepted. If they can't, your group gets 0 for the worker.
- **Quality:** every result is compared with a reference image, using the acceptance criteria of the RFC. The scene and the camera are the same for every render, so each pixel is rendered several times, by different groups. **The reference is the median of all the day's renders**, pixel by pixel. Your score is the share of your results that pass.
- **Interoperability:** how many of the controllers your workers could work for.

### You: the RFC

Your contributions, written in the RFC's repository: see [What counts for your mark](/raytracer/distributed-rendering/the-rfc#what-counts-for-your-mark).
