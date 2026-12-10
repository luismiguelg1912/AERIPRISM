# AGENTS.md

## 1. Project Overview

- Project name: AERIPRISM
- Project description: Aerial Image Projection and Reprojection for Integrated Sensing and Mapping
- Project objectives: Develop a general framework for remote sensing tasks using aeroal images (mainly acquired by UAS) optimizing the usage of the available data of each image, instead of working with orthoimages
- Application domain: remote sensing, UAS imagery.
- Target platform: C++ backend library
- Technical constraints: not defined yet
- Project scope and exclusions: not definet yet

This repository follows a structured software engineering workflow with requirements management, architecture documentation, implementation, testing, and traceability.

## 2. Technology Stack

- Programming language: C++
- C++ standard: C++ 17
- Build system: CMake
- Unit testing framework: GoogleTest
- Test execution: CTest
- Requirements management: OpenFastTrace
- Static architecture: Structurizr DSL / C4 model
- Dynamic architecture: Draw.io
- Version control: Git
- Continuous integration: GitHub Actions
- Development environment: Visual Studio Code
- Operating system: Ubuntu22
- External dependencies: OpenCV, PointCloudLibrary, Open3D

Do not introduce new dependencies, frameworks, or programming languages without justification and explicit approval.

## 3. Repository Structure

- `Architecture/`: static and dynamic software architecture.
- `Specs/`: software requirements and traceability.
- `Code/`: software implementation and build configuration.
- `Code/include/`: all `.hpp` files, including public, internal, and test headers.
- `Code/src/`: production `.cpp` files.
- `Code/tests/`: unit, integration, and system test sources and resources.
- `Data/`: local datasets, recordings, and experimental data.
- `Scripts/`: build, execution, testing, and automation scripts.
- `Config/`: configuration files, when applicable.
- `Docs/`: supplementary technical documentation, when applicable.
- `.vscode/`: shared IDE configuration.
- `.github/workflows/`: continuous integration workflows.

Preserve the repository structure unless a modification is explicitly requested.

## 4. Sources of Truth

The following files and directories define the authoritative project artifacts:

| Information | Source |
|---|---|
| Project overview and usage | `README.md` |
| Agent instructions | `AGENTS.md` |
| Software requirements | `Specs/specs.md` |
| Static architecture | `Architecture/soft_arq.dsl` |
| Dynamic execution flow | `Architecture/main-flow.drawio` |
| Additional dynamic diagrams | `Architecture/*.drawio` |
| Software implementation | `Code/` |
| Verification tests | `Code/tests/` |
| Build configuration | `Code/CMakeLists.txt` |
| Development commands | `Scripts/` |
| CI configuration | `.github/workflows/` |

Consult the sources relevant to the current task.

If inconsistencies exist between requirements, architecture, implementation, or tests, report them. Do not silently resolve conflicting artifacts by assuming which one is correct.

## 5. General Working Rules

- Analyze relevant existing artifacts before modifying them.
- Base conclusions on available source code, requirements, architecture, and verified evidence.
- Do not invent requirements, functionality, interfaces, components, or test results.
- Respect the requested scope.
- Make the smallest consistent change necessary.
- Avoid unrelated refactoring and formatting changes.
- Preserve existing functionality unless changes are explicitly requested.
- Report material assumptions, uncertainties, and limitations.
- Do not modify production source code during documentation-only or analysis-only tasks.
- Do not modify AGENTS.md without explicit approval.
- Do not overwrite or revert existing user changes.

## 6. Development Workflow

For implementation tasks:

1. Understand the requested functionality.
2. Identify relevant requirements.
3. Review affected architecture components and execution flows.
4. Analyze the existing implementation.
5. Identify affected interfaces, dependencies, and tests.
6. Establish an implementation plan proportional to the complexity of the task.
7. Implement the authorized changes.
8. Add or update relevant tests.
9. Update affected requirements and architecture artifacts as authorized.
10. Verify traceability.
11. Build and execute relevant tests.
12. Review the final changes.

For significant architectural changes, new public interfaces, or changes affecting approved requirements, present the proposed design and obtain approval before implementation.

For small, localized changes, a separate approval step is not required unless requested.

## 7. Requirements Management

Software requirements are maintained in:

`Specs/specs.md`

Requirements use OpenFastTrace-compatible Markdown.

Rules:

- Use unique and stable requirement identifiers.
- Preserve requirement identifiers and revision conventions.
- Maintain hierarchical relationships between requirements.
- Requirements must be clear, unambiguous, and verifiable.
- Separate requirements from implementation descriptions.
- Maintain relationships between requirements, design, implementation, and verification.
- Do not silently modify the intended behavior of existing requirements.
- Do not create requirements solely to justify existing code.
- Report missing, contradictory, or unverifiable requirements.
- Update traceability when authorized changes affect requirements.
- Validate requirements using the configured OpenFastTrace workflow when available.

The project-specific requirement types and coverage rules must be defined before formal traceability validation is enabled.

## 8. Static Architecture

The static architecture is maintained in:

`Architecture/soft_arq.dsl`

Architecture is documented using Structurizr DSL and the C4 model.

Rules:

- Model the architecture at System Context, Container, and Component levels where applicable.
- Use stable identifiers for architecture elements and views.
- Clearly define system boundaries and component responsibilities.
- Represent real dependencies and interfaces.
- Distinguish application processes, libraries, components, threads, and external systems.
- Do not model individual functions as C4 components.
- Reference relevant implementation classes and source files where useful.
- Keep descriptions concise and factual.
- Preserve existing view identifiers and layouts where possible.
- Keep the architecture consistent with approved requirements and implementation.
- Validate Structurizr DSL after modification when a validator is available.

For reverse-engineering tasks, distinguish implemented architecture from proposed architecture.

Do not modify production source code during architecture-only tasks.

## 9. Dynamic Architecture

The main dynamic execution diagram is maintained in:

`Architecture/main-flow.drawio`

Additional diagrams may be stored in Architecture/ when necessary.

Rules:

- Use native editable draw.io files.
- Represent actual execution behavior.
- Use meaningful function and class names.
- Show relevant execution sequences, decisions, loops, and error-handling paths.
- Distinguish synchronous calls from asynchronous communication.
- Represent thread and process boundaries accurately.
- Show relevant initialization, normal operation, and shutdown behavior.
- Include important data flows and shared-state interactions.
- Avoid expanding trivial helper functions.
- Preserve readability by grouping detailed behavior into separate diagrams or pages.
- Preserve existing diagram pages and unrelated elements when modifying a diagram.
- Use the installed draw.io tools or MCP integration when useful.
- Do not use Draw.io to duplicate the static C4 architecture.

For reverse-engineering tasks, distinguish source-code-reachable execution paths from behavior observed during actual runtime executions.

## 10. Coding Standards

- Place every `.hpp` file under `Code/include/` and production `.cpp` files under `Code/src/`. Place test `.cpp` files under `Code/tests/` in their corresponding test category.
- Follow the configured C++ language standard.
- Follow existing project naming and formatting conventions.
- Prefer clear, maintainable, and modular implementations.
- Maintain separation of responsibilities.
- Minimize unnecessary coupling between components.
- Prefer explicit interfaces and well-defined ownership.
- Use RAII and appropriate resource-management mechanisms.
- Prefer const-correctness and type safety.
- Avoid unnecessary global mutable state.
- Avoid unexplained magic numbers.
- Handle errors and invalid inputs explicitly.
- Document non-obvious algorithms, assumptions, and design decisions.
- Consider thread safety when working with concurrent components.
- Preserve public interfaces unless changes are authorized.

Project-specific naming, formatting, numerical, memory, and performance constraints: [TO BE DEFINED]

## 11. Testing and Verification

C++ test sources are maintained in:

- `Code/tests/unit/`
- `Code/tests/integration/`
- `Code/tests/system/`

Generate test executables under `tests/unit/`, `tests/integration/`, or `tests/system/` within the CMake build directory, according to their category.

Rules:

- Add or update tests when functionality changes.
- Test nominal behavior, relevant boundary conditions, and failure cases.
- Maintain traceability between tests and requirements.
- Prefer deterministic and reproducible tests.
- Keep unit tests isolated from unnecessary external dependencies.
- Use integration tests to verify component interactions.
- Use system tests to verify complete software behavior.
- Do not weaken existing tests merely to make modified code pass.
- Do not remove failing tests without justification and approval.
- Do not fabricate test results.
- Report tests that were not executed and explain why.

Acceptance criteria and numerical tolerances must be defined by the relevant requirements or approved test specifications.

## 12. Traceability

Maintain bidirectional traceability between applicable engineering artifacts:

Requirements → Architecture → Implementation → Tests

Rules:

- Use stable identifiers.
- Maintain OpenFastTrace-compatible coverage links where applicable.
- Update affected traceability links when functionality changes.
- Identify missing implementation or verification coverage.
- Identify obsolete or broken references.
- Do not claim that a requirement is verified solely because a test exists.
- Distinguish test implementation from successful test execution.
- Report traceability validation failures.

## 13. Build and Execution

Run the following commands from the repository root. Use `Code/build/` for the CMake build tree. The main executable is `Code/build/aeriprism_main`. Test executables go in their category directories under `Code/build/tests/`.

- Dependency installation: on Ubuntu 22.04, run `sudo apt install build-essential cmake libgtest-dev libc++1`. Extract the official Open3D 0.19 C++ SDK with the CXX11 ABI and pass its installation directory as `CMAKE_PREFIX_PATH`. Open3D must provide `RaycastingScene`.
- CMake configuration: `cmake -S Code -B Code/build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="/path/to/open3d-sdk"`. Use `-DBUILD_TESTING=OFF` for an application-only build.
- Build: `./Scripts/build.sh -DCMAKE_PREFIX_PATH="/path/to/open3d-sdk"`. After configuration, `cmake --build Code/build --parallel` also builds the project.
- Unit tests: `ctest --test-dir Code/build --output-on-failure -R '^SurfaceModelTest[.]'`.
- Integration tests: no integration tests are registered with CTest yet.
- System tests: no system tests are registered with CTest yet.
- Application execution: `./Scripts/run.sh "/path/to/model.ply"`. Relative PLY paths are resolved from the caller's working directory.
- Requirements validation: with OpenFastTrace installed, run `java -jar "/path/to/openfasttrace.jar" trace Specs Architecture Code/include Code/src Code/tests`. The current requirements-to-tests mapping is provisional and the test coverage tags are pending.
- Architecture validation: with Structurizr CLI installed, run `/path/to/structurizr.sh validate -workspace Architecture/soft_arq.dsl`.
- Code formatting: there is no configured formatter. Follow the established source style and use `git diff --check` to check patch whitespace.
- Static analysis: there is no configured standalone analyzer. For compiler diagnostics, run `./Scripts/build.sh -DCMAKE_CXX_FLAGS="-Wall -Wextra -Wpedantic"` after configuring Open3D.

Prefer existing scripts in `Scripts/` and documented project commands.

Do not invent unavailable build, test, or validation commands.

## 14. Data Management

The `Data/` directory contains local datasets, recordings, and experimental data.

Rules:

- Do not commit datasets or generated experimental data to Git.
- Respect .gitignore.
- Preserve original datasets.
- Do not overwrite or delete original data without explicit approval.
- Store generated results separately from original inputs.
- Use configurable or repository-relative paths where possible.
- Document dataset dependencies and expected directory structures.
- Maintain reproducibility of experiments and evaluations.

## 15. Git and Version Control

- Inspect the repository status before modifying files.
- Preserve existing uncommitted changes.
- Keep changes focused on the requested task.
- Review the final Git diff.
- Do not commit generated binaries, temporary files, or ignored datasets.
- Do not commit credentials, secrets, or machine-specific private settings.
- Do not modify .gitignore to bypass project restrictions.
- Do not create commits, push changes, or create branches unless explicitly requested.
- Do not rewrite Git history or execute destructive Git operations without explicit approval.
- Keep shared IDE and CI configurations consistent with the project.

## 16. Definition of Done

A development task is complete when all applicable conditions are satisfied:

- Requested functionality has been implemented.
- Relevant requirements have been addressed.
- Affected architecture artifacts are consistent.
- Relevant dynamic execution diagrams have been updated when necessary.
- Code follows project standards.
- Relevant tests have been added or updated.
- Compilation succeeds.
- Relevant tests pass.
- Traceability has been updated and validated where applicable.
- The final Git diff has been reviewed.
- No unrelated modifications have been introduced.
- Known limitations and unverified conditions have been reported.

If any applicable condition cannot be satisfied, report the task as partially complete or unverified rather than claiming successful completion.

## 17. Task Reporting

At the end of each task, provide a concise summary including, where applicable:

- Changes implemented.
- Files modified.
- Requirements affected.
- Architecture components affected.
- Tests added or modified.
- Build and test results.
- Traceability validation results.
- Assumptions and limitations.
- Remaining issues.

Distinguish verified results from assumptions and unverified conclusions.