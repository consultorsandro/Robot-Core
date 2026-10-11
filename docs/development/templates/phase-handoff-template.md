# Phase NN.NN — Closure and handoff

**Project:** [PROJECT NAME]
**Phase status:** [Closed / Partial / Suspended]
**Snapshot date:** [YYYY-MM-DD, timezone if significant]
**Document status:** [Proposed / Current / Historical]
**Canonical development record:** [relative Markdown link]
**Next-phase plan:** [relative Markdown link, if available]

> A closure is a dated evidence-based snapshot. It does not promise that the repository, remote branch, test suite, or dependencies remain unchanged after this date.

## 1. Purpose and scope

[Briefly state the phase's purpose, approved boundaries, and what was actually addressed.]

## 2. Starting point

[Identify inherited contracts, available implementation, relevant baselines, and starting Git commit.]

## 3. Decisions and trade-offs

| Decision | Reason | Alternative considered | Evidence/source |
| --- | --- | --- | --- |
| [Decision] | [Reason] | [Alternative] | [Link/reference] |

Keep approved decisions separate from hypotheses and future proposals.

## 4. Implemented changes

[Summarize work actually completed. Link relevant source files, commits, and the phase continuation record. Do not paste unnecessary code.]

## 5. Build and test evidence

| Check | Exact command or method | Observed result | Evidence/time |
| --- | --- | --- | --- |
| [Build] | [Command] | [Observed] | [Reference] |
| [Test] | [Command] | [N passed, M failed OR not run] | [Reference] |

If verification was not performed, explicitly state `Not verified in this phase/chat`.

## 6. Git and publication snapshot

| Property | Observed value / not checked |
| --- | --- |
| Branch | [ ] |
| HEAD | [ ] |
| Working-tree changes | [ ] |
| Untracked files and exclusion decisions | [ ] |
| Upstream local reference | [ ] |
| Remote publication verified | [Yes / No / Not checked] |

Never infer live remote state from a local tracking reference without a relevant network check.

## 7. Documentation status

[Canonical Markdown records, architecture references, test policy, stale links, duplicate exports, and files intentionally not modified.]

## 8. Deferred work and risks

[Open decisions, known failures, exclusions, operational cautions, and unresolved questions.]

## 9. Recommended next chat

**Suggested title:** [PHASE AND TOPIC]
**First subject:** [ ]
**Do not start before:** [review gates / missing evidence]
**Proposed work, not approved implementation:** [ ]

## 10. Mandatory restoration procedure

1. Inspect the live Git working tree and recent commits.
2. Read canonical Markdown architecture, development, and testing references.
3. Compare the closure's dated claims with current files and test results.
4. Identify unexpected modifications or untracked files before staging anything.
5. Resolve open contracts with the user before implementing new behavior.

## 11. Concise restoration point

[In one paragraph: implemented domain, verified test status, current known local commit at closure, unresolved questions, and the immediate next design action.]

## 12. Traceability and provenance

**Source documents:** [relative links]
**Author/reviewer:** [ ]
**Date of approval:** [ ]
**Amendment policy:** [append a dated correction; do not silently rewrite verified historical facts]
