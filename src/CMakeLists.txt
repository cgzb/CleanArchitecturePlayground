# Domain layer - no external dependencies
add_library(domain_entities STATIC
    domain/entities/User.cpp
)

target_include_directories(domain_entities PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Application layer (placeholder for future use cases)
# add_library(application_use_cases STATIC)

# Infrastructure layer (placeholder for future implementations)
# add_library(infrastructure STATIC)

# Presentation layer (placeholder for future controllers)
# add_library(presentation STATIC)
