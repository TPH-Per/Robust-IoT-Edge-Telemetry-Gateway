# Include directories
include_directories(../../src/common)
include_directories(../../src/core)

add_executable(test_queue test_queue.c ../../src/core/queue.c)
target_link_libraries(test_queue Threads::Threads)

add_executable(test_ring_buffer test_ring_buffer.c ../../src/core/ring_buffer.c)
target_link_libraries(test_ring_buffer Threads::Threads)

add_executable(test_mem_pool test_mem_pool.c ../../src/core/mem_pool.c)
target_link_libraries(test_mem_pool Threads::Threads)
