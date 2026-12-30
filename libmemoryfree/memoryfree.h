/*
    Simple library to ease memory management in C

    Copyright 2026 Vincent Stevencent


    * BSD 2-Clause License
    * http://www.opensource.org/licenses/BSD-2-Clause
    *
    * Redistribution and use in source and binary forms, with or without
    * modification, are permitted provided that the following conditions are
    * met:
    *
    * * Redistributions of source code must retain the above copyright notice,
    *   this list of conditions and the following disclaimer.
    * * Redistributions in binary form must reproduce the above copyright
    *   notice, this list of conditions and the following disclaimer in the
    *   documentation and/or other materials provided with the distribution.
    *
    * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
    * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
    * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
    * PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
    * HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED
    * TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
    * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
    * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
    * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
    * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

# ifndef MEMORYFREE_H
# define MEMORYFREE_H 1

/*
    Set MemoryFreeVerboseMessages to 1 at compile-time to get more detailed output
*/
# ifndef MemoryFreeVerboseMessages
# define MemoryFreeVerboseMessages 0
# endif

# ifndef kMemoryAllocationError
# define kMemoryAllocationError 127
# endif

# include <stdio.h>
/*
    Alias for size_t
*/
typedef size_t tSize;

# include <stdbool.h>
/*
    Register a manually-allocated pointer in memory.
    All previously registered pointers will be freed automatically on exit.
    If exitOnFailure is false, 1 is returned on failure. 2 is returned if the provided pointer is already in the registry.
*/
int MemoryRegister (void * candidate, const bool exitOnFailure);

/*
    Unregister a previously registered pointer. The requested pointer will no longer be automatically freed on program exit.
*/
int MemoryUnregister (void * candidate);

/*
    Free all previously registered pointers.
*/
void MemoryRelease (void);

# endif