Valgrind and AI memory tracer

I ran all four programs with Valgrind 3.24.0 Memcheck and checked each finding against the C source and analysis/memory_maps.md. For each executable, I used --leak-check=full to get individual leak records, --show-leak-kinds=all to include reachable blocks, and --track-origins=yes to trace the source of any uninitialized values. I used --log-file to capture each program's diagnostics separately. Memcheck reported no use of uninitialized values in these runs.

Stack example

Memcheck reported 0 errors and 0 bytes left on the heap. Each recursive call uses its own marker while that call is active. In dump_frame, p_local points to the current call's local_int. The function prints local_buf[0] after setting it and never reads the uninitialized tail of the buffer.

Heap example

Memcheck reported 6 bytes in one block as definitely lost, for a total of 1 error. The allocation trace goes to person_new at heap_example.c:21, called for Alice at line 51. The block contains five letters and the terminating zero byte. The Person struct is a separate allocation. At line 69, person_free_partial(alice) frees just the struct. The name buffer stays allocated, but the program loses its only reference to it when the struct's lifetime ends. This is a leak due to lost ownership. Bob's name buffer and struct are both freed.

Aliasing example

Memcheck reported 3 errors. All three involve the same 20-byte heap block allocated by make_numbers at aliasing_example.c:12 and freed by free(a) at line 38. The memory map shows that b = a copied the address, so a and b referred to the same five-int array.

Line 42 reads b[2], a four-byte invalid read eight bytes into the freed block. Line 44 writes to b[3], a four-byte invalid write twelve bytes into that block. Line 45 reads b[3] to print it, another four-byte invalid read at the same offset. All three are use-after-free because the array's lifetime ended at line 38. Memcheck found no leaks in this run.

Crash example

Memcheck reported one invalid write of four bytes at address 0x0 at crash_example.c:32, followed by SIGSEGV. The memory map shows that allocate_numbers(0) returns NULL before malloc. So nums[0] = 42 tries to write through a null pointer and there is no array object at that address.

Memcheck also listed 4,096 bytes in one block as still reachable. The allocation trace goes through libc's output buffer setup when the program prints its banner at line 27. The C library still had a reference to the buffer when the crash interrupted normal exit. Memcheck reported zero definitely, indirectly, or possibly lost bytes for this program.

AI correction

A first-pass AI interpretation called the aliasing errors out-of-bounds accesses. The diagnostic says the addresses are eight and twelve bytes inside a 20-byte block. The source shows that both indices fit the original five-element array and that free(a) runs first. The memory map shows why the free affects b too. The correct classification is use-after-free because those elements no longer exist when the program tries to access them.
