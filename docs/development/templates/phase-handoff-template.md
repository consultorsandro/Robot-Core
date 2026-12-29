# Phase NN.NN — Closure and handoff

**Project:** [PROJECT NAME]
**Phase status:** [Active / Partial / Suspended / Closed after separate acceptance]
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
| Independent DEV branch, full commit ID and integrity evidence | [ ] |
| Verified working-state records | [ ] |
| Live GitHub branch and full commit ID | [ ] |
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

## Mandatory closure and handoff audit

**Default status — Blocked.** Follow the [governance policy](../README.md). Record evidence for each item before declaring chat closure or issuing a handoff. A chat ending does not complete an architectural phase.

- [ ] Audit every session change, including untracked material and exclusions.
- [ ] Audit the active local repository. Record branch, full HEAD, upstream, staged and unstaged changes.
- [ ] Verify the independent DEV Git backup. Record storage independence, integrity check, branch and full commit ID.
- [ ] Preserve required working-state records separately. Verify manifests, file hashes and patches.
- [ ] Query the live GitHub branch and full commit ID independently of local tracking.
- [ ] Record explicit developer authorization for required publication before publishing.
- [ ] Synchronize approved committed history. Recheck and record matching full commit IDs for the active local, independent DEV and live GitHub branches.
- [ ] Resolve all audit findings and record evidence of resolution.

Keep closure and handoff blocked while any item is outstanding, including missing required publication authorization or incomplete synchronization. Record phase acceptance separately.
