> **Section:** REFERENCE | **Page 21/22:** Distributed systems | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/distributed-systems

# Distributed systems

A distributed system is one where the work runs on several machines, and any of them can fail without warning. In week 2, the class's laptops became a render farm. These entries name the ideas behind it. What each group does about them is for the class to decide, in the RFC.

## Coordinator and workers

One coordinator cuts a job into pieces, hands them out to workers, and puts the results together. Workers only know how to do one piece. It's also called controller and workers, or master and workers.

- **In this course:** a worker and a controller in your group's ray tracer, and the client's ten requirements. MapReduce, from Google, is the classic description.
- **In industry:** job queues in web back ends. The web server puts a job in a queue, such as "resize this photo" or "send this email", and workers take jobs from it: BullMQ for Node.js, Sidekiq for Ruby, Celery for Python. CI services work the same way, with runners that pick up jobs.

## Splitting the work

Cutting a job into pieces that need nothing from each other. The more independent the pieces, the better the work shares out.

- **In this course:** an image cut into tiles. Each pixel's colour depends only on the scene, so any worker can render any tile.
- **In industry:** a test suite split into shards that run in parallel, such as Playwright's `--shard=1/4`. A video platform that encodes each chunk of a video separately. A thumbnail job per image.

## Heartbeats and timeouts

A crash closes the connection, and the other side can hear it. A frozen machine or a cut network says nothing at all: **only a clock can tell silence from slowness.** So the side that waits needs a timeout, and often a regular "I'm alive" from the other side, called a heartbeat.

- **In this course:** what can go wrong, and the figure of a lost tile, with a worker that says it's alive twice, then goes quiet.
- **In industry:** WebSocket ping and pong frames, Kubernetes liveness probes and load balancers' health checks all ask "are you still there?" on a clock. A network call without a timeout, in a mobile app on a bad connection, can leave a spinner turning for minutes.

## Reassigning lost work

When a worker disappears, its work goes to another one. The job finishes, as long as one worker is left.

- **In this course:** the client's requirement: no tile is lost, and the work of a worker that disappears goes to another within 30 seconds.
- **In industry:** Amazon SQS hides a message while a worker processes it. If the worker doesn't confirm in time, the message becomes visible again, and another worker takes it: a lost tile, given to someone else.

## Late and duplicate results

A worker that was slow, not dead, can send its result after its work was given to someone else. The same result can then arrive twice. An operation that gives the same outcome however many times it's applied is called idempotent.

- **In this course:** the frozen worker that wakes up and sends its tile anyway. What the controller does with it is for the RFC.
- **In industry:** queues such as SQS deliver messages "at least once", and webhooks are sent again when they fail, so the same message can arrive twice. Payment APIs such as Stripe's accept an idempotency key, so that a request sent again doesn't charge the customer twice.

## Backup tasks

Near the end of a job, the last pieces of work are given to a second worker as well, and the first result wins. One slow machine then can't hold up everyone.

- **In this course:** section 3.6 of the MapReduce paper, and the RFC's example of a MAY: a controller MAY give the last tasks of a render to two workers.
- **In industry:** Hadoop and Spark call it speculative execution. Google's "hedged requests" send the same request to two servers, and keep the faster answer.

## The fallacies of distributed computing

Eight things everyone assumes, and the network doesn't promise: that it's reliable, that latency is zero, that bandwidth is infinite, that it's secure, that the topology doesn't change, that there's one administrator, that transport costs nothing, and that the network is the same everywhere.

- **In this course:** a reading for week 2, before your controller's laptop has to accept connections from the whole room.
- **In industry:** a mobile app in a train tunnel breaks most of them at once. Offline modes, retries and loading states are the answers, and every app needs them.

## Fault tolerance

A system that keeps working, perhaps more slowly, when some of its parts fail. You design for the failures you expect, and test that it survives them.

- **In this course:** evaluation day: each failure's work given to another worker within 30 seconds, the render carrying on, and a worker that comes back used again.
- **In industry:** retries with a growing delay between them, circuit breakers that stop calling a service that keeps failing, and a web app spread over several servers in several data centres, so that losing one isn't an outage.

## Chaos engineering

Breaking your own system on purpose, at planned times, to find out how it fails before it fails for real.

- **In this course:** your sealed sheet: some workers stop, freeze or lose their network during a render, and nobody knows whose.
- **In industry:** Netflix's Chaos Monkey switches off servers in production, on purpose, and cloud providers sell services that inject failures. Teams run "game days" to practise. For a mobile app, a network conditioner turns a good connection into a bad one, on purpose, to see what the app does.

## Results from machines you don't control

Work done elsewhere can come back wrong, through a bug or on purpose. So every result is checked before it's trusted.

- **In this course:** every result is checked against a reference, and on the day, the reference is the median of all the renders. BOINC, behind SETI@home, trusts volunteers' results in a similar way: by comparing several.
- **In industry:** never trust the client. A web back end checks every request, even from its own front end, because anyone can send anything.

## Interoperability

Parts built by different teams, which work together because they follow the same specification.

- **In this course:** any worker works for any controller, and part of your group's mark is how many controllers your workers could work for. See [specifications](https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications#specifications-and-interoperability).
- **In industry:** a web app, an iOS app and an Android app, built by three teams, talking to one API. Payment terminals that accept any bank's card.

## Seeing what's happening

During the run, who's connected and how far it's got. Afterwards, a record of what happened, precise enough to explain every failure.

- **In this course:** the client's requirements that the controller shows what's happening, and keeps a record: progress, a summary, a report, and every result as it was received, with who sent it.
- **In industry:** logs, metrics and traces, in tools such as Grafana, Datadog or Sentry, which is called observability. Dashboards for job queues, and audit logs that record who did what, for the day something goes wrong.
