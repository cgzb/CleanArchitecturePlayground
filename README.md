# Clean Architecture Playground

[![CI](https://github.com/cgzb/CleanArchitecturePlayground/workflows/CI/badge.svg)](https://github.com/cgzb/CleanArchitecturePlayground/actions)
[![codecov](https://codecov.io/gh/cgzb/CleanArchitecturePlayground/branch/main/graph/badge.svg)](https://codecov.io/gh/cgzb/CleanArchitecturePlayground)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A learning and experimentation repository for exploring Clean Architecture principles in C++ projects.

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Getting Started](#getting-started)
- [Project Structure](#project-structure)
- [Building](#building)
- [Testing](#testing)
- [CI/CD Pipeline](#cicd-pipeline)
- [Contributing](#contributing)
- [Resources](#resources)

## 🎯 Overview

This repository serves as a sandbox for implementing, testing, and understanding Clean Architecture patterns, dependency management, and software design best practices in C++. It follows the principles outlined by Robert C. Martin in his book "Clean Architecture."

## ✨ Features

- **Clean Architecture Layers**: Properly organized domain, application, infrastructure, and presentation layers
- **Dependency Inversion**: Inner layers define interfaces, outer layers implement them
- **Comprehensive Testing**: Unit, integration, and acceptance tests
- **Modern C++17**: Leveraging modern C++ features and best practices
- **CMake Build System**: Cross-platform build configuration
- **CI/CD Pipeline**: Automated builds, tests, and code quality checks
- **Code Coverage**: Integrated coverage reporting
- **Static Analysis**: clang-tidy for code quality

## 🚀 Getting Started

### Prerequisites

- CMake 3.14 or higher
- C++17 compatible compiler:
  - GCC 7+ or Clang 5+ (Linux/macOS)
  - MSVC 2017+ (Windows)

### Quick Start

```bash
# Clone the repository
git clone https://github.com/cgzb/CleanArchitecturePlayground.git
cd CleanArchitecturePlayground

# Build the project
mkdir build && cd build
cmake ..
cmake --build .

# Run tests
ctest --output-on-failure
```

## 📁 Project Structure

```
CleanArchitecturePlayground/
├── src/
│   ├── domain/              # Enterprise Business Rules
│   │   ├── entities/        # Core business objects
│   │   ├── value_objects/   # Immutable value types
│   │   └── interfaces/      # Abstract interfaces (ports)
│   ├── application/         # Application Business Rules
│   │   ├── use_cases/       # Application-specific business rules
│   │   ├── services/        # Application services
│   │   └── dto/             # Data Transfer Objects
│   ├── infrastructure/      # Frameworks & Drivers
│   │   ├── persistence/     # Database implementations
│   │   ├── external/        # External service integrations
│   │   └── config/          # Configuration management
│   └── presentation/        # Interface Adapters
│       ├── controllers/     # Request handlers
│       └── presenters/      # Response formatters
├── tests/
│   ├── unit/               # Unit tests
│   ├── integration/        # Integration tests
│   └── acceptance/         # End-to-end tests
├── include/                # Public header files
└── docs/                   # Documentation
```

### The Dependency Rule

**Critical**: Dependencies must point inward only. Source code dependencies can only point towards higher-level policies.

```
┌─────────────────────────────────────┐
│         Presentation Layer          │
│     (Controllers, Presenters)       │
├─────────────────────────────────────┤
│       Infrastructure Layer          │
│    (DB, APIs, External Services)    │
├─────────────────────────────────────┤
│        Application Layer            │
│          (Use Cases)                │
├─────────────────────────────────────┤
│          Domain Layer               │
│    (Entities, Business Rules)       │
└─────────────────────────────────────┘
```

## 🔨 Building

### Standard Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Build Types

```bash
# Debug build (with debugging symbols)
cmake -DCMAKE_BUILD_TYPE=Debug ..

# Release build (optimized)
cmake -DCMAKE_BUILD_TYPE=Release ..

# With code coverage
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON ..
```

### Build Options

- `BUILD_TESTING`: Build test suite (default: ON)
- `ENABLE_COVERAGE`: Enable code coverage (default: OFF)

## 🧪 Testing

### Run All Tests

```bash
cd build
ctest --output-on-failure
```

### Run Specific Test Suite

```bash
# Unit tests
./tests/unit/domain_entities_test

# Integration tests (when available)
./tests/integration/integration_test
```

### Generate Coverage Report

```bash
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON ..
cmake --build .
ctest
lcov --directory . --capture --output-file coverage.info
lcov --remove coverage.info '/usr/*' '*/tests/*' --output-file coverage.info
genhtml coverage.info --output-directory coverage_report
```

## 🔄 CI/CD Pipeline

This project uses GitHub Actions for continuous integration and deployment. The pipeline includes:

### Build and Test
- **Multi-platform**: Ubuntu, macOS, Windows
- **Multi-compiler**: GCC, Clang, MSVC
- **Build types**: Debug and Release
- **Automated testing**: All tests run on every push/PR

### Code Coverage
- Coverage analysis using lcov
- Reports uploaded to Codecov
- Minimum coverage thresholds enforced

### Static Analysis
- **clang-tidy**: Static code analysis
- **clang-format**: Code formatting checks
- Runs on all source files

### Workflow Triggers
- Push to `main`, `develop`, or `claude/*` branches
- Pull requests to `main` or `develop`

## 🤝 Contributing

This is a learning playground, but contributions are welcome! Please:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Follow the coding conventions in [CLAUDE.md](CLAUDE.md)
4. Ensure all tests pass
5. Commit your changes (`git commit -m 'feat: add amazing feature'`)
6. Push to the branch (`git push origin feature/amazing-feature`)
7. Open a Pull Request

### Coding Standards

- Follow Clean Architecture principles
- Respect layer boundaries
- Write tests for new features
- Use meaningful commit messages (conventional commits)
- Document public APIs with Doxygen-style comments

See [CLAUDE.md](CLAUDE.md) for detailed guidelines.

## 📚 Resources

### Clean Architecture
- [Clean Architecture Book](https://www.amazon.com/Clean-Architecture-Craftsmans-Software-Structure/dp/0134494164) by Robert C. Martin
- [The Clean Architecture](https://blog.cleancoder.com/uncle-bob/2012/08/13/the-clean-architecture.html) - Blog post by Uncle Bob

### C++ Best Practices
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Modern C++ Features](https://github.com/AnthonyCalandra/modern-cpp-features)

### Design Patterns
- [Repository Pattern](https://martinfowler.com/eaaCatalog/repository.html)
- [Dependency Injection](https://martinfowler.com/articles/injection.html)

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- Robert C. Martin for Clean Architecture principles
- The C++ community for best practices and guidelines
- Google Test team for the excellent testing framework

---

**Note**: This is a learning project. The code examples are meant to demonstrate Clean Architecture principles and may not represent production-ready implementations.
