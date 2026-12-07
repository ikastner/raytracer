> **Section:** MILESTONE 0 | **Page 6/22:** Deliverable (Milestone m0) | **URL:** https://learn.glassworks.tech/raytracer/veille-perspective/livrable-et-evaluation

# Milestone m0

> **[TIP: TL;DR]**
> By **Monday 16 November at 23:00**, your report is tagged `m0` on GitHub, your project is shared with `glassworks`, and your details are in the class sheet.

## What you hand in

|  |  |
| --- | --- |
| **Due** | Monday 16 November at 23:00 |
| **Tag** | `m0` |
| **Evaluated** | `docs/discovery/discovery-report.md`, as it stands at the tag |

Anything you commit after the tag is not part of this deliverable, even if it is on your main branch.

## Before the deadline

1. **Fill in the [class sheet](https://docs.google.com/spreadsheets/d/1iy5ryZ4w0Hk_DC-taq4zpf2zPQrsz0NaER8peg6MzVA/edit?usp=sharing):** your name, your surname and the link to your project, such as `https://github.com/your-username/your-project`. Link to the project, not to your profile.
2. **Invite `glassworks` to your project.** In your repository's settings on GitHub, go to **Collaborators** and add `glassworks`. Without this, your project cannot be read and you will get 0.
3. **Check your report** against the [list at the end of the report page](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report#before-you-finish).
4. **Commit, push and create the tag** with the commands below.

## Git tags: a reference

A tag is a name attached to one commit. Unlike a branch, it does not move when you add commits.

### Create a tag

Commit and push your work first, because a tag marks a commit that already exists.

```bash
git tag m0            # local: tag your current commit
git push origin m0    # remote: send the tag to GitHub
```

### Check a tag

```bash
git tag                       # local: list your tags
git ls-remote --tags origin   # remote: list the tags on GitHub
```

### Remove a tag

```bash
git tag -d m0                 # local: delete the tag
git push origin --delete m0   # remote: delete the tag on GitHub
```

### Move a tag

If you change your report after tagging it, the tag still points to the old commit. Before the deadline, you can remove the tag and create it again on your latest commit:

```bash
git tag -d m0
git push origin --delete m0
git tag m0
git push origin m0
```

## How you are evaluated

Your report is evaluated in two passes:

1. **Automated first pass.** A script reads the class sheet, gets your repository at the tag `m0` and checks that your report is there. It then uses Claude to evaluate your discovery report.
2. **Teacher's second pass.** The teacher validates the conclusions of the first pass.

Your guide is the [discovery report page](https://learn.glassworks.tech/raytracer/veille-perspective/discovery-report). If the script cannot find your project, the tag or the file, there is nothing to evaluate.
