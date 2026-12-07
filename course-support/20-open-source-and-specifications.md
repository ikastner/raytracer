> **Section:** REFERENCE | **Page 20/22:** Open source and specifications | **URL:** https://learn.glassworks.tech/raytracer/engineering-glossary/open-source-and-specifications

# Open source and specifications

Open source is a way of working between people who may never meet: everything goes through the repository, in writing. In week 2, the class worked that way twice: each group on one project, and everyone on one RFC.

## Preparing a project for contributors

What an outside contributor needs to build the project, run the tests and submit a change: a licence, a contribution guide, a code of conduct, templates for issues and pull requests, and CI.

- **In this course:** [prepare for open source](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-7-prepare-for-open-source), with the AI listing what's missing first, and changing nothing until you agreed. Then [the real test](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-8-check-the-whole-setup): a classmate builds your project with only your README.
- **In industry:** the files GitHub lists in a repository's community profile. Many companies apply the same rules to internal projects, so that other teams can contribute, which they call inner source.

## Licences

A licence says what others may do with your code, and what they must do in return. Permissive licences, such as MIT or zlib, ask little. Copyleft licences, such as the GPL, ask that derived work be shared under the same terms.

- **In this course:** [the licence is your decision](https://learn.glassworks.tech/raytracer/project-setup/step-by-step#step-7-prepare-for-open-source), thinking of the client and its partner studios. And every library's licence was a criterion of its comparison.
- **In industry:** every `npm install` brings licences with it. Companies check them, with dependency review tools, because some licences set conditions on any product that ships the code.

## Protected branches and pull requests

No one pushes to `main` directly. Every change is a pull request, reviewed by someone else before it's merged.

- **In this course:** in week 2, the owner of your group's project protects `main`, and the RFC merges a change only with approvals from two other groups. A pull request has one topic, with what it changes, why, and what else you considered.
- **In industry:** branch protection is the default in companies: no direct push, at least one approval, and CI green before the merge.

## Reviews

A review says what's wrong or missing, and why, or proposes something better. "LGTM" and "+1" add nothing.

- **In this course:** what counts for your mark: a review that finds a problem or proposes better, especially when the text changes because of it, and reviews of other groups' proposals, not only your own group's.
- **In industry:** a team's review culture shows in its comments. Good ones point at a line, ask a question, or propose a change. A quick approval of a large change is a rubber stamp, and everyone knows it.

## Issues

A question or an idea, written down where everyone can find it: the options you see, and what each one costs.

- **In this course:** step 1 of how the RFC decides, with a label for its part.
- **In industry:** bug reports, feature requests and tickets. An issue that lays out the options and their costs gets decided. "It doesn't work" waits.

## Maintainers and editors

The people who merge, and tag the versions. Their approval says that the process was followed, not that they agree.

- **In this course:** the RFC's editors, one per group.
- **In industry:** the maintainers of an open-source project, and code owners in a company: GitHub's `CODEOWNERS` file names who must approve a change to which files.

## Specifications and interoperability

A written agreement, precise enough that two teams who never talk can build parts that fit together.

- **In this course:** why an RFC: any group's worker has to work for any group's controller, and nobody has time to read everyone's code.
- **In industry:** a front-end team and a back-end team that agree on an API's contract first, in OpenAPI for example, can build at the same time and meet in the middle. Email works between every provider because they all follow the same RFCs.

## RFCs and design docs

A proposal, in writing, reviewed and decided before it's built. An ADR records one decision, in one project. An RFC holds many decisions, for many projects.

- **In this course:** from RFC 1, in 1969, to HTTP/3, then the class's own, in its repository, in eight parts.
- **In industry:** React's RFCs, JavaScript's proposals to TC39, Rust's RFCs and Python's PEPs, and design docs at Google and other companies. At an internship, a large change often starts with a short design doc that the team reviews.

## MUST, SHOULD and MAY

The words of [RFC 2119](https://www.rfc-editor.org/rfc/rfc2119), in capitals, that separate what a specification requires from what is merely a good idea.

- **In this course:** MUST, SHOULD and MAY in the RFC: not doing a MUST is a bug, and a MAY is your choice, which others must cope with.
- **In industry:** the specifications you'll read at work, such as HTTP, OAuth or JSON Web Tokens, are written this way. "The server MUST NOT send content in the response" to a HEAD request is a rule every web server follows.

## Rough consensus

Deciding without a vote: once every strong objection has been heard and answered, the group goes ahead. The IETF's motto is "rough consensus and running code", and it finds out with a hum.

- **In this course:** the meeting: two minutes for each side, then a hum, and the decision written in the issue at once.
- **In industry:** "disagree and commit", at Amazon and elsewhere: once the objections have been heard, the team commits to the decision, including those who preferred another.

## Versions, errata and freezes

A version number says what can change. After a release, only errata: fixes that don't make a working implementation wrong. A freeze stops changes altogether.

- **In this course:** the RFC's dates: a draft, version 1.0, then errata only, then final.
- **In industry:** semantic versioning, where a patch version fixes without breaking and a major version may break. A feature freeze before a release, and an API's `/v1/` that stays stable while `/v2/` is built.

## Credit for shared work

A commit records one author. A `Co-authored-by:` line at the end of its message gives credit to the others.

- **In this course:** pair work on the RFC counts for both of you only with that line.
- **In industry:** GitHub shows a co-authored commit on each co-author's profile, and pairs who program together use the line every day.

## Written, or it didn't happen

A contribution counts when it's in the repository. What was said aloud and never written down is lost.

- **In this course:** your RFC mark is only what you wrote in its repository, and what was decided at the meeting is written in the issue at once.
- **In industry:** decisions made in a meeting or in a chat are forgotten within weeks, so teams write them in the ticket, the pull request or an ADR. In open source, only what's in the repository exists.
