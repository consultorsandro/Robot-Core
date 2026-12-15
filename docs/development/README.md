# Development documentation governance

**Project:** Robot Core
**Policy version:** 1.0 (proposed for repository adoption)
**Prepared:** 2026-10-11
**Status:** Proposed — becomes effective only after review and adoption in Git

## 1. Purpose and scope

This document defines how Robot Core records engineering decisions, development progress, test evidence, phase closure, and transitions between working sessions. It governs documentation placement, format, naming, precedence, traceability, and maintenance. It does not amend an existing architectural contract or authorize new implementation.

## 2. Language and canonical format

- Use **English** for all technical documentation committed to the repository, including titles, comments, examples, and commit messages.
- Use **Markdown (`.md`)** as the canonical format for repository documentation.
- Standalone DOCX deliverables may be produced when explicitly requested. They are noncanonical exports or working aids unless an exception is documented and reviewed. Prefer storing such exports outside the Git repository.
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

1. Existing source code and test results establish what is actually implemented and verified. Documentation must not claim more.
2. Architecture baselines and accepted ADRs define approved architectural intent and contracts. A proposed design or handoff cannot override them.
3. The phase `continuation` describes implemented increments and accumulated evidence while development is active.
4. The phase `closure` freezes the state and decisions verified at closure, including a handoff to the next session. It is a dated historical snapshot, **not** a live Git status feed.
5. A `plan` states intended work, not completed work. A `chat-history` recounts the conversation and does not override implementation or authoritative contracts.
6. Standalone DOCX exports and old chat transcripts are secondary references. If they contain an important decision missing from canonical Markdown, incorporate the decision with a source note and review it before treating it as binding.

Every substantial document must identify its **status** (`Proposed`, `Current`, `Historical`, `Superseded`, or `Template`), **owner phase**, **as-of date**, **canonical relationships**, and **source or evidence** where relevant. `Superseded` records remain readable and link to their successors.

## 6. Architecture baseline versioning

Keep the existing baseline files intact. In the current historical record:

- `docs/architecture/robot-core-architecture-baseline.md`: historical v1.0.
- `docs/architecture/robot-core-architecture-baseline-v1.1.md`: historical cumulative v1.1.
- `docs/architecture/robot-core-architecture-baseline-v1.2.md`: primary baseline for the initial component and control architecture.
- `docs/architecture/robot-core-architecture-baseline-v1.3.md`: **supplement** to v1.2 for spatial relationships and `Displacement`, not a self-contained replacement.

This interpretation is based on the 2026-10-11 local documentation audit and must be confirmed against the files when adopted. Future complete baselines should be explicitly self-contained. Incremental changes should normally use an ADR or a clearly named supplement, without misrepresenting a supplement as a complete replacement.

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

Use [`templates/phase-handoff-template.md`](templates/phase-handoff-template.md) for a phase closure/handoff. It must distinguish verified facts, dated snapshots, unverified assumptions, and proposed next steps. Include a reliable restoration point, relevant commit IDs, evidence, document links, pending work, and constraints.

If the user also requests the history of the chat, create a **separate** record using [`templates/chat-history-template.md`](templates/chat-history-template.md). A chat history is not a replacement for the concise technical handoff, and a handoff is not a full chat transcript.

At the start of the next chat, recheck the repository. Never assume that the previous snapshot still describes the current working tree, remote state, build, or test suite.

## 9. Current documentation map

| Area | Current source | Interpretation |
| --- | --- | --- |
| Project overview | [`../../README.md`](../../README.md) | Tracked overview |
| Initial architecture | [`../architecture/robot-core-architecture-baseline-v1.2.md`](../architecture/robot-core-architecture-baseline-v1.2.md) | Primary initial architecture |
| Spatial architecture | [`../architecture/robot-core-architecture-baseline-v1.3.md`](../architecture/robot-core-architecture-baseline-v1.3.md) | Supplement; read with v1.2 |
| Phase 04.03 | [`04.3-continuation.md`](04.3-continuation.md) | Existing tracked record; filename retained |
| Phase 04.04 | [`04.4-continuation.md`](04.4-continuation.md) | Existing tracked implementation record |
| Phase 04.05 | [`04.5-continuation.md`](04.5-continuation.md) | Existing tracked implementation record |
| Phase 04.05 closure | [`phase-04.05-closure.md`](phase-04.05-closure.md) | Proposed canonical Markdown transcription of the supplied handoff |
| Phase 04.06 plan | [`phase-04.06-plan.md`](phase-04.06-plan.md) | Historical planning record; the RobotCommand contract was subsequently approved and implemented |
| Phase 04.06 continuation | [`phase-04.06-continuation.md`](phase-04.06-continuation.md) | Current RobotCommand implementation and verification record; broader Phase 04.6 work remains open |
| Test policy | [`../testing/README.md`](../testing/README.md) | Existing tracked testing guidance |

The documentation audit also found these **untracked** local artifacts:

- `docs/development/Robot_Core_Phase_04.4_Closure_and_Continuation.md`
- `docs/development/Robot_Core_Phase_04.4_Closure_and_Continuation.docx`
- `docs/development/Robot_Core_Phase_04.5_Closure_and_04.6_Continuation.docx`

**Migration decision is pending:** compare the Phase 04.04 Markdown handoff with `04.4-continuation.md`, retain unique substantive context if needed, and classify both DOCX files as standalone exports or local historical aids. Do not delete, rename, stage, or commit those three artifacts without a separate review.

## 10. Controlled change procedure

1. Inspect the live repository and existing references.
2. Draft a small, coherent Markdown change.
3. Review facts, status labels, and file ownership.
4. Verify internal links, Git status, and all intended diffs.
5. Approve and commit documentation changes separately where useful.
6. Record how any deprecated or supplemented document can be found.

These rules become enforceable only upon explicit repository adoption. Until then, this file is a proposed documentation governance standard.
