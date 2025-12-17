# CLAUDE.md - AI Assistant Guide

## Repository Overview

**CleanArchitecturePlayground** is a learning and experimentation repository for exploring Clean Architecture principles in C/C++ projects. This repository serves as a sandbox for implementing, testing, and understanding Clean Architecture patterns, dependency management, and software design best practices.

## Project Purpose

This playground is designed to:
- Demonstrate Clean Architecture principles in practice
- Experiment with different architectural patterns and design decisions
- Provide a safe environment for learning and refactoring
- Serve as a reference implementation for future projects

---

## Codebase Structure

### Expected Architecture Layers

Following Clean Architecture principles by Robert C. Martin, the codebase should be organized into concentric layers with clear dependency rules:

```
CleanArchitecturePlayground/
├── src/
│   ├── domain/              # Enterprise Business Rules (innermost layer)
│   │   ├── entities/        # Core business objects
│   │   ├── value_objects/   # Immutable value types
│   │   └── interfaces/      # Abstract interfaces (ports)
│   │
│   ├── application/         # Application Business Rules (use cases)
│   │   ├── use_cases/       # Application-specific business rules
│   │   ├── services/        # Application services
│   │   └── dto/             # Data Transfer Objects
│   │
│   ├── infrastructure/      # Frameworks & Drivers (outermost layer)
│   │   ├── persistence/     # Database implementations
│   │   ├── external/        # External service integrations
│   │   ├── config/          # Configuration management
│   │   └── logging/         # Logging implementations
│   │
│   └── presentation/        # Interface Adapters
│       ├── controllers/     # Request handlers
│       ├── presenters/      # Response formatters
│       └── cli/             # Command-line interface
│
├── tests/
│   ├── unit/               # Unit tests for individual components
│   ├── integration/        # Integration tests
│   └── acceptance/         # End-to-end acceptance tests
│
├── docs/                   # Project documentation
├── build/                  # Build artifacts (gitignored)
├── include/                # Public header files
└── CMakeLists.txt          # Build configuration (when added)
```

### Current State

The repository is currently in its initial state with minimal setup:
- `.gitignore` configured for C/C++ projects
- Ready for architecture implementation

---

## Clean Architecture Principles

### The Dependency Rule

**Critical**: Dependencies must point inward only. Source code dependencies can only point towards higher-level policies.

1. **Domain Layer** (innermost)
   - Contains enterprise business rules
   - No dependencies on outer layers
   - Pure C/C++ with no framework dependencies
   - Most stable layer

2. **Application Layer**
   - Contains application-specific business rules
   - Depends only on Domain layer
   - Implements use cases
   - Defines interfaces for infrastructure

3. **Infrastructure Layer**
   - Implements interfaces defined in inner layers
   - Depends on Application and Domain layers
   - Contains framework-specific code
   - Database, file system, external APIs

4. **Presentation Layer**
   - Handles user interaction
   - Depends on Application layer
   - Converts data between use cases and external format

### Key Architectural Patterns

#### Dependency Inversion
- High-level modules should not depend on low-level modules
- Both should depend on abstractions (interfaces)
- Use abstract interfaces defined in inner layers, implemented in outer layers

#### Interface Segregation
- Clients should not depend on interfaces they don't use
- Create specific, focused interfaces

#### Single Responsibility
- Each class/module should have one reason to change
- Separate concerns clearly across layers

---

## Development Workflows

### Starting a New Feature

1. **Define the Domain**
   - Start with domain entities and value objects
   - Define business rules in the domain layer
   - Create abstract interfaces (ports) for dependencies

2. **Implement Use Cases**
   - Create use case classes in the application layer
   - Define input/output DTOs
   - Specify required repository/service interfaces

3. **Add Infrastructure**
   - Implement repository interfaces
   - Add external service integrations
   - Keep framework-specific code isolated

4. **Create Presentation Layer**
   - Build controllers/handlers
   - Format responses with presenters
   - Wire dependencies (dependency injection)

5. **Test at Each Layer**
   - Unit test domain entities (no mocks needed)
   - Test use cases with mocked repositories
   - Integration test infrastructure implementations
   - End-to-end test through presentation layer

### Build and Test Workflow

When build configuration is added (CMake, Make, etc.):

```bash
# Build the project
mkdir -p build && cd build
cmake ..
make

# Run tests
make test

# Run specific test suite
./tests/unit_tests
./tests/integration_tests
```

### Git Workflow

- Work on feature branches with descriptive names
- Commit frequently with clear messages
- Use conventional commit format:
  - `feat:` for new features
  - `fix:` for bug fixes
  - `refactor:` for code refactoring
  - `test:` for adding tests
  - `docs:` for documentation
  - `chore:` for maintenance tasks

---

## Key Conventions for AI Assistants

### Code Organization

1. **Always Respect Layer Boundaries**
   - Never allow outer layers to be imported by inner layers
   - Domain layer must have zero external dependencies
   - Use dependency injection for cross-layer communication

2. **File Naming Conventions**
   - Use snake_case for C files: `user_repository.c`
   - Use PascalCase for C++ classes: `UserRepository.cpp`, `UserRepository.h`
   - Use `.h` for headers, `.c`/`.cpp` for implementation
   - Test files: `*_test.cpp` or `test_*.cpp`

3. **Directory Structure**
   - Group by feature/component within each layer
   - Keep related files together
   - Example: `domain/entities/user/` for User entity and related value objects

### Code Quality Standards

1. **Header Guards**
   ```cpp
   #ifndef DOMAIN_ENTITIES_USER_H
   #define DOMAIN_ENTITIES_USER_H
   // ... content ...
   #endif // DOMAIN_ENTITIES_USER_H
   ```

2. **Include Order**
   ```cpp
   // 1. Corresponding header (for .cpp files)
   // 2. C standard library headers
   // 3. C++ standard library headers
   // 4. Third-party library headers
   // 5. Project headers (innermost to outermost layers)
   ```

3. **Error Handling**
   - Use exceptions for exceptional cases (C++)
   - Use error codes with clear return values (C)
   - Always validate inputs at layer boundaries
   - Document error conditions in comments

4. **Memory Management**
   - Prefer RAII in C++ (smart pointers, containers)
   - Clear ownership semantics
   - No raw `new`/`delete` in modern C++
   - For C: clear allocation/deallocation responsibilities

### Testing Conventions

1. **Test Structure**
   - Arrange-Act-Assert pattern
   - One assertion concept per test
   - Descriptive test names: `test_user_creation_with_valid_email()`

2. **Test Coverage**
   - Unit test all domain entities and use cases
   - Mock external dependencies in use case tests
   - Integration test infrastructure implementations
   - Aim for high coverage in domain and application layers

3. **Test Data**
   - Use test builders/factories for complex objects
   - Keep test data realistic
   - Avoid hardcoded magic values

### Documentation Standards

1. **Code Comments**
   - Document WHY, not WHAT (code should be self-explanatory)
   - Use comments for complex business rules
   - Document interface contracts and invariants

2. **Public API Documentation**
   - Use Doxygen-style comments for public interfaces
   ```cpp
   /**
    * @brief Creates a new user with validated email
    * @param email User's email address (must be valid format)
    * @param name User's display name
    * @return Pointer to created User entity
    * @throws InvalidEmailException if email format is invalid
    */
   ```

3. **Architecture Documentation**
   - Update this file when adding new layers or major components
   - Document architectural decisions in `docs/adr/` (Architecture Decision Records)
   - Keep diagrams updated in `docs/diagrams/`

### Refactoring Guidelines

1. **When to Refactor**
   - When adding new features that don't fit current structure
   - When tests become difficult to write
   - When layer boundaries are violated
   - When code duplication emerges

2. **How to Refactor Safely**
   - Ensure tests are green before starting
   - Make small, incremental changes
   - Run tests after each change
   - Commit working states frequently

3. **Red Flags to Address**
   - Circular dependencies between layers
   - Domain entities depending on infrastructure
   - Use cases with database-specific code
   - Presentation logic in domain layer

### Dependency Management

1. **Adding Dependencies**
   - Minimize external dependencies
   - Add dependencies only to outer layers when possible
   - Document dependency rationale
   - Pin versions in build configuration

2. **Interface Design**
   - Define interfaces in the layer that uses them
   - Keep interfaces focused and minimal
   - Use dependency inversion for testability

### AI-Specific Guidelines

When working with this codebase as an AI assistant:

1. **Always Ask Before Major Changes**
   - Architectural decisions (adding new layers, major refactoring)
   - Adding new external dependencies
   - Changing build configuration significantly

2. **Prioritize Clean Architecture**
   - If user requests violate layer boundaries, suggest proper alternatives
   - Educate about dependency rules when relevant
   - Propose refactoring when architecture erosion is detected

3. **Be Explicit About Trade-offs**
   - Explain when quick solutions violate clean architecture
   - Suggest proper solutions even if more complex
   - Document technical debt if shortcuts are taken

4. **Test-Driven Development**
   - Offer to write tests first when implementing features
   - Ensure tests pass before marking tasks complete
   - Suggest test cases for edge conditions

5. **Code Review Mindset**
   - Check for layer violations before committing
   - Verify header guards and include orders
   - Ensure memory safety
   - Look for potential undefined behavior

---

## Common Patterns and Examples

### Repository Pattern

```cpp
// domain/interfaces/user_repository.h (interface in domain)
class IUserRepository {
public:
    virtual ~IUserRepository() = default;
    virtual User* findById(const UserId& id) = 0;
    virtual void save(const User& user) = 0;
};

// infrastructure/persistence/in_memory_user_repository.cpp (implementation)
class InMemoryUserRepository : public IUserRepository {
    // Implementation details...
};
```

### Use Case Pattern

```cpp
// application/use_cases/create_user_use_case.h
class CreateUserUseCase {
private:
    IUserRepository& repository;
    IEmailValidator& emailValidator;

public:
    CreateUserUseCase(IUserRepository& repo, IEmailValidator& validator);
    CreateUserResponse execute(const CreateUserRequest& request);
};
```

### Dependency Injection

```cpp
// main.cpp - composition root
int main() {
    // Infrastructure
    auto userRepo = std::make_unique<InMemoryUserRepository>();
    auto emailValidator = std::make_unique<EmailValidator>();

    // Application
    auto createUserUseCase = std::make_unique<CreateUserUseCase>(
        *userRepo, *emailValidator
    );

    // Presentation
    auto userController = std::make_unique<UserController>(*createUserUseCase);

    // Run application...
}
```

---

## Resources and References

### Clean Architecture
- **Book**: "Clean Architecture" by Robert C. Martin
- **Article**: [The Clean Architecture](https://blog.cleancoder.com/uncle-bob/2012/08/13/the-clean-architecture.html)
- **Concept**: Separation of Concerns, Dependency Inversion

### Design Patterns
- Repository Pattern
- Use Case Pattern
- Dependency Injection
- Factory Pattern
- Builder Pattern

### C/C++ Best Practices
- RAII (Resource Acquisition Is Initialization)
- Rule of Three/Five/Zero
- Const correctness
- Header-only libraries for templates
- Forward declarations to reduce compile-time dependencies

---

## Troubleshooting

### Common Issues

**Issue**: Compilation errors due to circular dependencies
- **Solution**: Use forward declarations, move implementation to .cpp files

**Issue**: Tests are hard to write
- **Solution**: Check if layer boundaries are respected, ensure proper dependency injection

**Issue**: Code is tightly coupled to framework
- **Solution**: Extract framework-specific code to infrastructure layer, define abstractions

---

## Getting Help

When stuck or uncertain:
1. Review Clean Architecture principles above
2. Check if the change violates dependency rules
3. Look for similar patterns in existing code
4. Consider if the feature belongs in a different layer
5. Ask for clarification on architectural decisions

---

## Maintenance Notes

**Last Updated**: 2025-12-17
**Repository Status**: Initial setup - ready for implementation
**Next Steps**:
- Choose build system (CMake recommended)
- Set up testing framework (Google Test, Catch2, etc.)
- Implement first domain entity as example
- Create sample use case with tests

---

*This document is a living guide. Update it as the architecture evolves and new patterns emerge.*
