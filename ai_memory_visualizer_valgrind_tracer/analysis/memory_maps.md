# C memory maps 
I built the four examples with the provided Makefile and ran them without Valgrind. Plain Make stopped becuase GCC treated the interntional use-after-free warning as an error. I mean make with the original flags including -wno-error=use-after-free.

## Stack example 
Each call to walk-stack gets its own stack freame. As the recursion goes from depth 0 to depth 3, the marker values are 0, 10,20 anbd 30. All four markers are alive at depth 3 because the earlier calls are still waiting. The output showed the calls exiting in reverse order. Each marker's lifetime ends when its call returns. This example makes no heap allocations of its own.

Each dump-frame call its own local-int, buffer, and pointer p-local. The pointer holds the adderess of that call's local-int. Those variables go out of lifttime when dump-frame returns.

## Heap example 
The pointers alice and bob belong to main's stack frame. Each call to person-new makes two heap allocations, one for the Person struct and one for the name. The helper's local pointer goes out of liftietime when it returns, but main recives a copy of the address and the heap allocations stay alive.

Bob's name and struct are both freed. For Alice, only the struct is freed. The name buffer stays allocated, but the pointer to it was inside the struct. That's the leak. The program still exited with status 0.

## Aliasing example 
make-numbers creates one heap array and returns its address to a. The assignment b = a copies that address into a second pointer variable in main. Both pointers access the same array, so a[2] and b[2] both printed 22.

free(a) ends the array's lifetime. Both pointer variables still exist, but the array they sshared is gone. Reading b[2] or writing b[3] after the free is undefined behavior. The run printed a strange value for b[2] and still exited with status 0.

## Crash example 
main has a local pointer nums. It calls allocate-numbers with n equal to zero. The helper returns NULL before reaching malloc, so there is no heap array. The next line, nums[0] = 42, tries to write through NULL. On this run, the program segfaulted and BAsh reported status 139.

## AI correction
One misleading AI explantion was that local-int survived the recursion because its address matched in the enter and exit output. The first dump- frame call returns before returns recursion starts. The second dump-frame call creates a new local-int and resues the same stack address in this run. The marker in walk-stack is a separate case. It stays alive while that call waits for the deeper call to finish.
