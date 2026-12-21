# native-harness

**A native C++ agent harness inspired by DeepSeek Harness.**

`native-harness` is an independent, native C++ implementation of a modular AI agent runtime. It aims to bring together agent orchestration, LLM integration, tool execution, session management, and extensible plugins in a single native application.

The project takes inspiration from the architecture and design principles of [DeepSeek Harness](https://github.com/deepseek-ai/deepseek-harness), particularly its plugin-oriented runtime and composable capabilities.

Rather than wrapping the original TypeScript application, this project aims to build the core harness natively in C++.

> **Project status:** Early development / Architecture and runtime foundation.

---

## Vision

Build a lightweight, extensible, and reliable native agent runtime that can:

- Run AI agents locally through a native CLI.
- Connect to LLM providers through provider-independent interfaces.
- Execute tools through a unified tool registry.
- Manage persistent agent sessions and conversation history.
- Support extensible built-in and external plugins.
- Compose capabilities through profiles and configuration.
- Support agent workflows, subagents, and background tasks.
- Run on Linux initially, with portability considered in the architecture.

The long-term goal is to provide a native foundation for building and running sophisticated AI agents without depending on a JavaScript runtime.

## Project Goals

### Primary goals

1. **Native implementation**

   Build the runtime and application in modern C++ without relying on a web-based application stack.

2. **Plugin-first architecture**

   Make runtime capabilities extensible through a consistent plugin interface.

3. **Hybrid plugin system**

   Support both statically linked built-in plugins and dynamically loaded external plugins.

4. **Provider-independent LLM integration**

   Separate the agent runtime from individual LLM providers.

5. **Reliable session management**

   Persist agent activity as an event log and derive model history from recorded events.

6. **Composable agent capabilities**

   Allow tools, services, and other capabilities to be registered and managed through plugins.

### Non-goals for the initial releases

- Reimplementing the original TypeScript codebase line by line.
- Providing a web frontend or Electron application.
- Supporting every LLM provider immediately.
- Implementing an unrestricted workflow automation engine.
- Supporting untrusted native plugins inside the host process.
- Prioritizing cross-platform support over a reliable Linux implementation.

---

## Technology Stack

| Component | Technology |
|---|---|
| Language | C++20 |
| Build system | CMake |
| Build generator | Ninja |
| Dependency management | CPM.cmake / system packages |
| HTTP client | libcurl |
| JSON | nlohmann/json |
| Configuration | yaml-cpp |
| Database | SQLite |
| Logging | spdlog |
| CLI | CLI11 |
| Testing | Catch2 |
| Schema validation | nlohmann/json-schema-validator |
| Cryptography | OpenSSL |
| External plugin loading | POSIX `dlopen` / `dlsym` |

The project will initially target Linux, particularly development and deployment environments such as Fedora and Kali Linux.

Dependencies should be kept modular. The core runtime should not depend directly on a particular LLM provider, CLI implementation, or plugin.

---

## Architecture

The project is organized around a plugin-driven runtime.

The runtime provides shared services and lifecycle management. Plugins register capabilities such as tools, providers, event handlers, and application services.

### High-level architecture

```text
                  Native Harness Application
                            |
                            v
                      Runtime Context
                            |
          +-----------------+-----------------+
          |                 |                 |
          v                 v                 v
     Plugin Manager    Service Registry    Event Bus
          |                 |                 |
          +-----------------+-----------------+
                            |
                      Plugin System
                            |
               +------------+------------+
               |                         |
               v                         v
         Built-in Plugins          External Plugins
               |                         |
               +------------+------------+
                            |
              +-------------+-------------+
              |             |             |
              v             v             v
          LLM Layer     Tool Registry   Session Store
              |             |             |
              v             v             v
        LLM Providers    Tool Execution  SQLite
```

### Core subsystems

#### 1. Runtime

Responsible for initializing and coordinating the application.

Responsibilities:

- Runtime context.
- Service registry.
- Event bus.
- Plugin manager.
- Configuration management.
- Lifecycle management.
- Graceful shutdown.

#### 2. Plugin system

The plugin system is a central architectural component.

It supports two plugin types:

**Built-in plugins**

- Compiled and linked with the application.
- Use the internal C++ plugin interface.
- Provide essential runtime capabilities.
- Do not require dynamic library loading.

**External plugins**

- Distributed as shared libraries.
- Loaded dynamically at runtime.
- Use a versioned C ABI.
- Can be discovered and enabled through configuration.
- Must pass ABI and dependency validation.

Both plugin types are adapted to the same internal plugin lifecycle.

Plugin lifecycle:

```text
DISCOVERED
    |
    v
VALIDATED
    |
    v
INITIALIZED
    |
    v
STARTED
    |
    v
STOPPED
    |
    v
UNLOADED
```

The plugin manager is responsible for dependency resolution, initialization order, failure handling, and orderly shutdown.

#### 3. Service registry

Provides a common mechanism for registering and accessing runtime services.

Initial services:

- Logger.
- Configuration.
- Event bus.
- Tool registry.
- LLM client.
- Session store.

Services should be accessed through explicit interfaces rather than direct dependencies on implementation classes.

#### 4. Event system

Provides typed event publishing and subscription.

Initial events:

- Runtime started.
- Runtime stopped.
- Plugin loaded.
- Plugin started.
- Plugin stopped.
- Session created.
- User message received.
- Assistant message received.
- Tool execution started.
- Tool execution completed.
- Turn completed.

Event subscriptions should be automatically cleaned up when their owning plugin is stopped.

#### 5. Agent runtime

Responsible for executing agent turns.

Expected responsibilities:

- Accept user input.
- Create or resume sessions.
- Assemble system prompts.
- Build model history.
- Send requests to LLM providers.
- Process streamed responses.
- Detect and execute tool calls.
- Append results to session history.
- Complete or continue agent turns.

The agent loop should depend on provider-neutral interfaces and the tool registry.

#### 6. LLM integration

Provides a provider-independent interface for model communication.

Initial implementation:

- DeepSeek API adapter.
- HTTP request handling.
- Streaming response parsing.
- Tool-call support.
- Error handling and retry policies.
- Token usage tracking.

Additional providers can be introduced as plugins without changing the agent loop.

#### 7. Tool system

Tools are registered through a unified tool registry.

A tool definition should include:

- Name.
- Description.
- Input schema.
- Output schema.
- Execution handler.
- Timeout configuration.
- Cancellation support.
- Optional presentation metadata.

Tool arguments and results must be validated before being passed through the agent runtime.

#### 8. Session management

Sessions should use an append-only event log as their source of truth.

SQLite will provide the initial persistent storage backend.

The system should derive LLM conversation history from recorded session events rather than maintaining a separate, independently mutable message history.

---

## Repository Structure

The initial repository structure is expected to follow this layout:

```text
native-harness/
├── CMakeLists.txt
├── CMakePresets.json
├── README.md
├── LICENSE
├── .gitignore
│
├── cmake/
│   ├── Dependencies.cmake
│   ├── CompilerOptions.cmake
│   └── CPM.cmake
│
├── include/
│   └── native_harness/
│       ├── api/
│       │   ├── plugin.hpp
│       │   └── plugin_abi.h
│       │
│       ├── runtime/
│       │   ├── context.hpp
│       │   ├── service_registry.hpp
│       │   ├── plugin_manager.hpp
│       │   └── event_bus.hpp
│       │
│       ├── agent/
│       ├── llm/
│       ├── tools/
│       ├── session/
│       └── config/
│
├── src/
│   ├── runtime/
│   ├── agent/
│   ├── llm/
│   ├── tools/
│   ├── session/
│   └── config/
│
├── apps/
│   └── cli/
│       └── main.cpp
│
├── plugins/
│   ├── builtin/
│   │   ├── core/
│   │   ├── config/
│   │   ├── session/
│   │   ├── deepseek/
│   │   ├── filesystem/
│   │   └── shell/
│   │
│   └── external/
│       └── example-plugin/
│
├── profiles/
│   └── default.yaml
│
├── tests/
│   ├── unit/
│   ├── integration/
│   └── fixtures/
│
└── docs/
    ├── architecture.md
    ├── development.md
    ├── plugin-development.md
    └── roadmap.md
```

The structure may evolve as the implementation progresses. Subsystems should remain independently testable.

---

# Development Roadmap

Development is divided into milestones. Each milestone should deliver a working, testable component rather than only introducing interfaces or placeholder implementations.

## Milestone 0: Project Foundation

**Objective:** Establish the native C++ project and development infrastructure.

Tasks:

- [ ] Initialize the CMake project.
- [ ] Configure C++20.
- [ ] Configure Ninja build presets.
- [ ] Establish compiler warnings and build options.
- [ ] Set up dependency management.
- [ ] Configure logging with spdlog.
- [ ] Establish the initial directory structure.
- [ ] Configure Catch2 and CTest.
- [ ] Add a basic CLI executable.
- [ ] Add development and build documentation.

**Deliverable:** A cleanly building native C++ project with working tests and CLI entry point.

## Milestone 1: Runtime Foundation

**Objective:** Implement the core runtime and built-in plugin lifecycle.

Tasks:

- [ ] Implement runtime context.
- [ ] Implement typed service registry.
- [ ] Implement typed event bus.
- [ ] Define the internal C++ plugin interface.
- [ ] Implement plugin registration.
- [ ] Implement plugin dependency declarations.
- [ ] Implement dependency resolution.
- [ ] Implement plugin initialization.
- [ ] Implement plugin startup and shutdown.
- [ ] Implement registration cleanup.
- [ ] Implement startup failure rollback.
- [ ] Add lifecycle and dependency tests.

Initial example plugins:

- Core plugin.
- Configuration plugin.
- Greeting plugin.

**Deliverable:** A working runtime that loads and coordinates multiple built-in plugins.

## Milestone 2: Hybrid Plugin Infrastructure

**Objective:** Introduce dynamically loaded external plugins.

Tasks:

- [ ] Define the versioned C plugin ABI.
- [ ] Implement Linux shared-library loading.
- [ ] Implement plugin discovery.
- [ ] Define plugin manifests.
- [ ] Validate plugin metadata and ABI versions.
- [ ] Validate plugin dependencies.
- [ ] Implement external plugin lifecycle adapters.
- [ ] Implement capability declarations.
- [ ] Implement plugin enable/disable configuration.
- [ ] Add an external example plugin.
- [ ] Test invalid ABI and missing dependency handling.

**Deliverable:** Built-in and external plugins operating through the same internal plugin management system.

## Milestone 3: Tool Infrastructure

**Objective:** Build the tool execution subsystem.

Tasks:

- [ ] Define the tool interface.
- [ ] Implement the tool registry.
- [ ] Define input and output schemas.
- [ ] Implement argument validation.
- [ ] Implement result validation.
- [ ] Implement execution contexts.
- [ ] Add timeout handling.
- [ ] Add cooperative cancellation.
- [ ] Add tool execution events.
- [ ] Implement a basic tool discovery mechanism.

Initial tools:

- File read.
- File write.
- File search.
- Shell command execution.

Shell and filesystem operations should have configurable permission policies. Destructive or sensitive operations should support explicit user approval.

**Deliverable:** A plugin-driven tool system with validated inputs, outputs, and execution lifecycle.

## Milestone 4: LLM Integration

**Objective:** Introduce provider-independent LLM communication.

Tasks:

- [ ] Define provider-neutral message types.
- [ ] Define content block types.
- [ ] Define model request and response interfaces.
- [ ] Implement HTTP transport.
- [ ] Implement streaming response parsing.
- [ ] Implement provider registration.
- [ ] Implement DeepSeek API adapter.
- [ ] Implement tool-call parsing.
- [ ] Implement error handling.
- [ ] Implement retry policies.
- [ ] Implement token usage tracking.
- [ ] Add provider integration tests.

**Deliverable:** A working DeepSeek provider integrated through a generic LLM interface.

## Milestone 5: Agent Loop

**Objective:** Implement the core agent execution cycle.

Tasks:

- [ ] Implement agent lifecycle.
- [ ] Implement user input handling.
- [ ] Implement system prompt assembly.
- [ ] Implement model history construction.
- [ ] Implement LLM request execution.
- [ ] Implement streamed response processing.
- [ ] Implement tool-call dispatch.
- [ ] Implement tool-result handling.
- [ ] Implement multi-step agent turns.
- [ ] Implement cancellation.
- [ ] Implement turn completion events.
- [ ] Add agent loop integration tests.

**Deliverable:** A functioning native agent that can communicate with DeepSeek and execute registered tools.

## Milestone 6: Session Persistence

**Objective:** Introduce durable sessions and conversation recovery.

Tasks:

- [ ] Define session data structures.
- [ ] Implement append-only session event log.
- [ ] Implement SQLite storage.
- [ ] Implement session creation.
- [ ] Implement session lookup.
- [ ] Implement session resume.
- [ ] Implement event replay.
- [ ] Derive model history from session events.
- [ ] Handle interrupted agent turns.
- [ ] Add persistence and recovery tests.

**Deliverable:** Persistent agent sessions that can be resumed without losing the recorded execution history.

## Milestone 7: CLI and Configuration

**Objective:** Make the harness usable as a native application.

Initial commands:

```bash
native-harness
native-harness chat
native-harness chat --session <session-id>

native-harness runtime info

native-harness plugins list
native-harness plugins enable <name>
native-harness plugins disable <name>

native-harness sessions list
native-harness sessions show <session-id>
```

Tasks:

- [ ] Implement CLI command structure.
- [ ] Implement configuration loading.
- [ ] Implement profile loading.
- [ ] Implement environment variable support.
- [ ] Implement API key configuration.
- [ ] Implement session selection.
- [ ] Implement plugin management commands.
- [ ] Implement interactive chat mode.
- [ ] Add user-friendly error reporting.

**Deliverable:** A usable command-line agent harness.

## Milestone 8: Advanced Agent Capabilities

**Objective:** Expand the harness beyond basic single-agent conversations.

Tasks:

- [ ] Implement subagent orchestration.
- [ ] Implement task management.
- [ ] Implement background execution.
- [ ] Implement agent-to-agent communication.
- [ ] Implement configurable system prompts.
- [ ] Implement plugin-provided workflows.
- [ ] Implement execution tracing.
- [ ] Implement structured agent output.
- [ ] Improve cancellation and recovery behavior.

**Deliverable:** A modular agent runtime supporting more advanced workflows.

## Milestone 9: Hardening and Extensibility

**Objective:** Prepare the runtime for broader usage and third-party development.

Tasks:

- [ ] Harden plugin ABI compatibility.
- [ ] Add plugin version compatibility checks.
- [ ] Improve plugin failure isolation.
- [ ] Add security policy enforcement.
- [ ] Improve filesystem and shell restrictions.
- [ ] Add resource and execution limits.
- [ ] Add diagnostic and profiling tools.
- [ ] Improve build and installation packaging.
- [ ] Document the external plugin SDK.
- [ ] Add CI for Linux builds and tests.
- [ ] Evaluate additional operating system support.

**Deliverable:** A stable native agent runtime with a documented plugin development interface.

---

## Design Principles

The following principles should guide implementation decisions throughout development.

### 1. Plugin-first design

Capabilities should be registered through plugins instead of being hardcoded into the agent loop.

### 2. Explicit dependencies

Subsystems should depend on interfaces and declared services rather than concrete implementations.

### 3. Clear ownership

Runtime services, plugins, sessions, and execution contexts should have clear ownership and cleanup rules.

### 4. Event-driven architecture

Events should communicate lifecycle and execution changes without forcing unrelated components to depend directly on each other.

### 5. Provider independence

The agent runtime must not depend on DeepSeek-specific request or response structures.

### 6. Persistence as a first-class concern

Session events should provide a reliable record of agent execution and support recovery.

### 7. Native plugin safety

External plugins are native code and execute with the host process's privileges. Only trusted plugins should be loaded in-process. ABI validation must not be treated as a security sandbox.

### 8. Incremental implementation

Every milestone should leave the project buildable and testable.

Avoid introducing abstractions without a concrete use case. Implement the smallest reliable version first, then extend it as requirements become clear.

---

## Build and Development

### Requirements

- C++20-compatible compiler.
- CMake 3.25 or newer.
- Ninja.
- Git.
- Required development libraries and headers.

### Build

```bash
git clone <repository-url>
cd native-harness
```

Configure and build Debug:

```bash
cmake --preset debug
cmake --build --preset debug
```

Run the CLI:

```bash
./build/debug/native-harness --help
./build/debug/native-harness --version
./build/debug/native-harness
```

Run tests:

```bash
ctest --preset debug
```

Release:

```bash
cmake --preset release
cmake --build --preset release
ctest --preset release
```

## Configuration options

| Option | Default | Purpose |
|---|---:|---|
| `NATIVE_HARNESS_BUILD_TESTS` | `ON` | Build and register tests |
| `NATIVE_HARNESS_WARNINGS_AS_ERRORS` | `OFF` | Treat project warnings as errors |

Example:

```bash
cmake --preset debug -DNATIVE_HARNESS_WARNINGS_AS_ERRORS=ON
```
### Run the application

Debug:

```bash
./build/debug/native-harness --help
```

Release: 

```bash
./build/release/native-harness --help
```


The exact CLI commands will evolve as the relevant milestones are implemented.

---

## Dependencies

Dependencies are declared in `cmake/Dependencies.cmake` and fetched by
CMake FetchContent. Versions are pinned to tags. The first configure
requires network access; subsequent builds use the populated dependency
source trees.

---

## Project Status

| Component | Status |
|---|---|
| Project architecture | Planned |
| CMake foundation | Planned |
| Runtime context | Planned |
| Service registry | Planned |
| Event bus | Planned |
| Built-in plugin system | Planned |
| External plugin system | Planned |
| Tool registry | Planned |
| DeepSeek provider | Planned |
| Agent loop | Planned |
| Session persistence | Planned |
| CLI | Planned |
| Advanced agent capabilities | Planned |

---

## Contributing

The project is under active development.

Contributions should follow the architecture and development principles documented in this repository.

Before introducing a new subsystem:

1. Identify its responsibilities and dependencies.
2. Define the public interfaces.
3. Keep implementation details separate from public contracts.
4. Add tests for expected behavior and failure cases.
5. Update relevant architecture documentation.

Avoid coupling plugins directly to internal runtime implementation details.

---

## License

License: To be determined.

---

**native-harness** is an independent project inspired by the architectural ideas of DeepSeek Harness. It is not an official DeepSeek project or an official port of the original implementation.
