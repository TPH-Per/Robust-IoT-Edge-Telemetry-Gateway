# Include directories
include_directories(../src/common)
include_directories(../src/core)

add_executable(test_queue test_queue.c ../src/core/queue.c)
target_link_libraries(test_queue Threads::Threads)

# Add other tests...
