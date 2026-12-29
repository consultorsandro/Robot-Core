# Development documentation governance

**Project:** Robot Core
**Policy version:** 1.0

**Prepared:** 2026-10-11

**Adopted:** 2026-12-28 by the project owner during Phase 04.06 documentation reconciliation (Prompt 04.2)

**Status:** Current

## 1. Purpose and scope

This document defines how Robot Core records engineering decisions, development progress, test evidence, phase closure, and transitions between working sessions. It governs documentation placement, format, naming, precedence, traceability, and maintenance. It does not amend an existing architectural contract or authorize new implementation.

## 2. Language and canonical format

- Use **English** for all technical documentation committed to the repository, including titles, comments, examples, and commit messages.
- Use **Markdown (`.md`)** as the canonical format for repository documentation.
- Preserve DOCX exports, transcripts and conversation-specific originals in the external historical archive. Keep reviewed technical conclusions in repository Markdown.
- A DOCX must never be the sole repository source of a technical decision, phase closure, or handoff. Preserve its substantive information in the appropriate Markdown document before relying on it as project state.
- Do not duplicate the same authoritative content in multiple competing files. Link to a canonical source and summarize only what is necessary for navigation.

## 3. Documentation taxonomy

| Location | Purpose | Primary record |
| --- | --- | --- |
| `README.md` | Project overview and entry point | Current project overview |
| `docs/architecture/` | Architecture baselines, contracts, and decisions | Baselines and ADRs |
| `docs/development/` | Plans, phase progress, closure, handoffs, and history | One document per phase and role |
| `docs/development/templates/` | Reusable Markdown structures | Templates, not evidence |
| `docs/testing/` | Testing strategy and commands | `README.md` |
| `docs/testing/sessions/` | Selected test execution evidence | Dated session reports |

Architectural rules belong in architecture documents; a development record should reference them rather than silently redefine them. Test policy belongs in `docs/testing/README.md`; phase files report verified outcomes and link to detailed evidence when available.

## 4. Phase identifiers and filenames

Use the stable phase identifier `NN.NN`, with two digits for both the major phase and its increment: `04.03`, `04.04`, `04.05`, `04.06`, and `04.10`.

Create new phase documents using the pattern:

`docs/development/phase-NN.NN-ROLE.md`

Allowed roles and responsibilities:

| Role | Purpose | Example |
| --- | --- | --- |
| `plan` | Scope, entry conditions, design questions, and acceptance criteria | `phase-04.06-plan.md` |
| `continuation` | Living record of reviewed increments and current progress | `phase-04.06-continuation.md` |
| `closure` | Final verified phase snapshot and restart handoff | `phase-04.05-closure.md` |
| `chat-history` | Chronological account of a working chat, when requested | `phase-04.06-chat-history.md` |

For separately approved subphases, extend the identifier (for example `04.06.01`) without retroactively changing existing phase names. For test sessions, use `docs/testing/sessions/YYYY-MM-DD-phase-NN.NN-short-topic.md`. For architectural decisions, use `docs/architecture/adr-NNNN-short-title.md` (sequential four-digit number and lowercase kebab-case).

New names use lowercase kebab-case; avoid spaces and mixed capitalization. **Do not rename existing documents solely for cosmetic consistency.** Before any rename, search for references and update them in the same reviewed change.

## 5. Canonical record and precedence

1. Architecture baselines and accepted ADRs define approved requirements. Label proposals explicitly. A commit alone does not prove approval or implementation.
2. Public C++ headers define the exposed API. Implementations establish actual behavior. Report discrepancies against approved requirements for review.
3. Automated tests express executable expectations. Only observed builds and test executions support verification claims. Record the revision, environment, commands, outcomes and limitations under the [testing policy](../testing/README.md).
4. Plans describe intended work. Continuations track reviewed increments and evidence. A phase closure preserves the accepted technical snapshot at a specific date.
5. A curated chat history records reasoning and chronology. The external archive preserves original context and provenance. Neither can change a contract. Preserve dates and qualify later corrections explicitly.

Every substantial document must identify its **status** (`Proposed`, `Current`, `Historical`, `Superseded`, or `Template`), **owner phase**, **as-of date**, **canonical relationships**, and **source or evidence** where relevant. `Superseded` records remain readable and link to their successors.

## 6. Architecture baseline versioning

Keep the existing baseline files intact. In the current historical record:

- `docs/architecture/robot-core-architecture-baseline.md`: historical v1.0.
- `docs/architecture/robot-core-architecture-baseline-v1.1.md`: historical cumulative v1.1.
- `docs/architecture/robot-core-architecture-baseline-v1.2.md`: primary baseline for the initial component and control architecture.
- `docs/architecture/robot-core-architecture-baseline-v1.3.md`: **supplement** to v1.2 for spatial relationships and `Displacement`, not a self-contained replacement.

Future complete baselines should be explicitly self-contained. Incremental changes should normally use an ADR or a clearly named supplement, without misrepresenting a supplement as a complete replacement.

## 7. Phase workflow and evidence rules

Follow: **Understand → Design → Implement → Build → Test → Debug → Refactor → Document → Commit → Push**. Record only steps actually performed. A push is never implied by a commit.

For every coherent increment, document:

- Problem, approved contract, and relevant architecture reference.
- Changed files and reasons for material design choices.
- Build and test commands and outcomes, including exact test totals **only when observed**.
- Commit identifier and subject **only after** confirming them in Git.
- Outstanding issues, deliberate exclusions, and next design questions.

Before committing documentation: inspect `git status`, review staged files and diffs, check Markdown links and encoding, run appropriate build/regression tests for code changes, and keep documentation changes separate from implementation when practical. Never stage unrelated untracked files implicitly.

## 8. Closing a phase and transferring work

Chat closure ends one development session. Phase closure additionally requires separate acceptance of the phase scope and evidence. A phase can span several chats. Use the templates below for the appropriate record. A draft or progress report does not authorize a handoff.

Before any future chat closure or handoff, complete and document all of the following:

1. Audit every session change, including evidence, untracked files and exclusions.
2. Audit the active local repository. Record branch, full HEAD, upstream, index and working tree.
3. Verify the independent DEV Git backup, including storage independence, repository integrity, branch and full commit ID. Preserve required working-state records separately and verify their manifests, payload hashes and patches.
4. Query the live GitHub branch and full commit ID independently of the local tracking reference.
5. Obtain explicit developer authorization for publication before any push. Record its scope.
6. Synchronize approved committed history across the active local repository, independent DEV Git backup and live GitHub repository. Recheck all three branch tips against the approved full commit ID and record the evidence.
7. Resolve all outstanding audit findings and record the resolution.

**Closure and handoff remain blocked** while any check is incomplete, required publication authorization is missing or synchronization is outstanding. These requirements apply prospectively. At restart, recheck the live repository and distinguish prior evidence from fresh verification.

## 9. Current documentation map

| Area | Current source | Interpretation |
| --- | --- | --- |
| Project overview | [`../../README.md`](../../README.md) | Tracked overview |
| Initial architecture | [`../architecture/robot-core-architecture-baseline-v1.2.md`](../architecture/robot-core-architecture-baseline-v1.2.md) | Primary initial architecture |
| Spatial architecture | [`../architecture/robot-core-architecture-baseline-v1.3.md`](../architecture/robot-core-architecture-baseline-v1.3.md) | Supplement; read with v1.2 |
| Phase 04.03 | [`04.3-continuation.md`](04.3-continuation.md) | Existing tracked record; filename retained |
| Phase 04.04 | [`04.4-continuation.md`](04.4-continuation.md) | Existing tracked implementation record |
| Phase 04.04 closure | [Canonical closure](phase-04.04-closure.md) | Accepted historical technical record |
| Phase 04.05 | [`04.5-continuation.md`](04.5-continuation.md) | Existing tracked implementation record |
| Phase 04.05 closure | [`phase-04.05-closure.md`](phase-04.05-closure.md) | Accepted historical technical record |
| Phase 04.06 plan | [`phase-04.06-plan.md`](phase-04.06-plan.md) | Historical planning record; the RobotCommand contract was subsequently approved and implemented |
| Phase 04.06 continuation | [`phase-04.06-continuation.md`](phase-04.06-continuation.md) | Current RobotCommand implementation and verification record; broader Phase 04.06 work remains open |
| Test policy | [`../testing/README.md`](../testing/README.md) | Existing tracked testing guidance |
| Phase 04.03 test evidence | [Position distance session](../testing/sessions/2026-09-14-position-distance-to-red.md) | Historical failure and verification |
| Phase 04.06 test evidence | [Primary build restoration](../testing/sessions/2026-12-28-phase-04.06-build-environment-restoration.md) | Debug x64 regression checkpoint |
| Templates | [Chat history](templates/chat-history-template.md) and [phase handoff](templates/phase-handoff-template.md) | Include the mandatory closure audit |

### Historical preservation

As of 2026-12-28, the Phase 04.04 and 04.05 technical closures have been consolidated and accepted. Durable Phase 04.06 handoff information is reflected in the active continuation, project roadmap and testing records. Consolidation does not authorize removal of original working copies.

Keep unique historical material outside generated build trees in the external historical archive. Preserve original names and bytes, record provenance and compare source and archive SHA-256 hashes against a manifest. Verify an independent backup and recovery before removal. Retain working copies until reconciliation, preservation review and explicit removal approval are complete. A sibling folder on the same drive provides no independent backup.

## 10. Controlled change procedure

1. Inspect the live repository and existing references.
2. Draft a small, coherent Markdown change.
3. Review facts, status labels, and file ownership.
4. Verify internal links, Git status, and all intended diffs.
5. Approve and commit documentation changes separately where useful.
6. Record how any deprecated or supplemented document can be found.

Publication always requires explicit developer authorization.
