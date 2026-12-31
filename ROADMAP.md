# Silent Heritage Mobile roadmap

The roadmap is provisional. Milestones depend on Android testing and approval.

| Milestone | Scope and acceptance |
| --- | --- |
| v0.9.0 | Android Extended baseline with the touch improvements already validated on the Galaxy S23. This is the reference for the next round of tests. |
| v1.0.0-rc.1 and later RCs | The touch milestones are accepted, including bottom bar precision, and an in-place update to the persistently signed dev build preserved saves on Galaxy S23. The signed RC on the final approved commit still needs authorization and acceptance. |
| v1.0.0 | First stable Mobile release. Functional scope accepted. Publication awaits RC acceptance, validation of the stable upgrade on the Galaxy S23 and separate approval. |
| v1.1.0 and later | New visual and functional improvements. Select scope from the backlog based on testing and distribution rights. |

Patch releases address defects within a milestone. The
[existing mobile backlog](docs/mobile-backlog.md)
remains the record for individual proposals and acceptance criteria.

## Post-1.0: independent mobile product (proposed programme)

This is a distinct product track, not a change to the scope, naming, release
numbering or approval process above. Close the stable Mobile 1.0 release
first under [PR #14](https://github.com/pblangar/SilentHeritage/pull/14) and
`RELEASING.md`. Preserve the legacy edition, its supported installation and
save/update compatibility. The [product vision](docs/product-vision.md)
defines the agreed direction, uncertainties and commercial constraints.
Work items and acceptance criteria remain in the single [backlog](docs/mobile-backlog.md#9-conversión-a-producto-independiente-post-10).

| Decision gate | Deliverable / evidence | Backlog |
| --- | --- | --- |
| G0 — Close Mobile 1.0 | Approved signed candidate, accepted stable upgrade and separate publication authorization. No standalone work in the release. | Existing 1.0 scope |
| G1 — Feasibility | Dependency/EXE/third-party inventory; original-content boundary and clean Android technical proof; estimate residual effort and rights risks. | PUB-001, PUB-002, PUB-003 |
| G2 — Identity and asset pipeline | Provisional name/style comparison; independently designed interior station and multi-angle ship proof; measured production/integration effort. May overlap G1 after 1.0. | PUB-004, VIS-012, VIS-013 |
| G3 — Vertical slice | Original playable mission in a distinct 2D presentation, basic navigation/contact/mission loop and persistence on a clean device; legacy regression. | PUB-005, existing UX/SIM/AND/QA items as justified |
| G4 — Product validation | Small replayable patrol scope, onboarding, device QA, independent content inventory and audience feedback; reassess scope, pricing and workload. | PUB-005, PUB-006 |
| G5 — Commercial readiness | Confirm rights/attributions, complete provenance, package isolation and store compliance; separate authorization to distribute. | PUB-001, PUB-006 |

Use the same engine where legally and technically sound. Work incrementally:
conversion plus selected shared gameplay improvements, not a wholesale
asset swap after years of legacy-only development. The independent edition
has its own future versions and package identity; no dates or feature
commitments are made here. Keep 1.0 fixes and future legacy releases within
the existing release governance.
