<!--
Sync Impact Report:
- Version change: unversioned template -> 1.0.0
- Modified principles: none (initial populated constitution)
- Added sections: Additional Constraints; Development Workflow
- Removed sections: none
- Deferred TODOs: RATIFICATION_DATE - original adoption date is unknown
-->

# my-project Constitution

## Core Principles

### I. Test-First Delivery

Every behavioral change MUST begin with a focused test that demonstrates the required behavior.
The test MUST be observed failing before implementation, then passing after the implementation.
This requirement prevents unverified changes and keeps observable behavior as the acceptance
criterion.

### II. Small, Complete Changes

Changes MUST be scoped to the requested outcome and MUST preserve existing behavior outside that
scope. Related code, documentation, and configuration MUST be updated together so each change
remains coherent and independently reviewable. Broad rewrites or unrelated cleanup are prohibited
without separate approval.

### III. Explicit Interfaces and Stable Behavior

Public interfaces, commands, data formats, and configuration MUST be documented and use stable,
backward-compatible conventions. Breaking changes require a migration path and an explicit
governance review before adoption. This protects consumers and makes operational behavior
predictable.

### IV. Verification and Evidence

Every change MUST pass the smallest relevant automated checks before completion. Builds, tests,
linters, and manual verification applicable to the change MUST be reported with their outcomes.
Failures MUST be resolved or explicitly recorded before the work is considered complete.

### V. Security and Data Protection

Secrets, credentials, personal data, and private repository content MUST NOT be committed or
exposed through logs, examples, or generated artifacts. Inputs and external boundaries MUST be
validated; least-privilege access and secure dependency practices MUST be used. These controls
protect users and reduce operational risk.

## Additional Constraints

The project MUST use repository-local configuration and scripts where available. Dependencies
MUST be added only after a dependency-manifest change or a demonstrated missing dependency.
Runtime requirements and supported platforms MUST be documented when they affect development or
deployment. Generated files and temporary artifacts MUST NOT be committed unless the repository
workflow requires them.

## Development Workflow

Implementation MUST follow repository patterns and existing tooling. Changes MUST include focused
tests for behavior that is introduced or corrected. Reviewers MUST verify scope, test evidence,
security implications, and compliance with these principles before approval. Complexity MUST be
justified against the simplest solution that satisfies the requirement.

## Governance

This constitution supersedes informal project practices. Amendments require a documented change,
review by the repository maintainers, and an updated version and amendment date. Material
governance changes MUST include a migration plan for affected workflows.

Version numbers use semantic versioning: MAJOR for incompatible governance or principle changes,
MINOR for added principles or materially expanded guidance, and PATCH for clarifications or
non-semantic refinements. Compliance MUST be reviewed for every pull request and for every
constitution amendment.

**Version**: 1.0.0 | **Ratified**: TODO(RATIFICATION_DATE): Record the original adoption date | **Last Amended**: 2026-12-05
