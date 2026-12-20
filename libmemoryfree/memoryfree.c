# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include "memoryfree.h"

/*
    The memory record, a table stored in-memory
*/
static struct memoryRecord
{
    void * * Container;
    tSize Size;
    tSize Pointer;
}
memoryRecord = {NULL, 0, 0};

int MemoryRegister (void * candidate, const bool exitOnFailure)
{
    /*
        Requested pointer does not exist, possibly due to malloc () failing
    */
    if (! candidate)
    {
        if (MemoryFreeVerboseMessages)
        {
            fprintf (stderr, "MemoryRegister: requested candidate invalid\n");
        }

        if (exitOnFailure)
        {
            exit (kMemoryAllocationError);
        }
        return 1;
    }

    if (! memoryRecord . Container || ! memoryRecord . Size || ! memoryRecord . Pointer)
    {
        /*
            Container unallocated yet, or no size / length recorded
        */
        memoryRecord . Size = sizeof (void *);
        memoryRecord . Container = malloc (memoryRecord . Size);
        if (! memoryRecord . Container)
        {
            if (MemoryFreeVerboseMessages)
            {
                fprintf (stderr, "MemoryRegister: failed to initialize memoryRecord\n");
            }

            if (exitOnFailure)
            {
                /*
                    free () candidate before we exit to avoid memory leaks
                */
                free (candidate);
                exit (kMemoryAllocationError);
            }
            return 1;
        }

        /*
            Non-zero return value from atexit (), indicating a failure.
            Could not clean up automatically at program exit, panic to avoid memory leaks.
        */
        if (atexit (MemoryRelease) )
        {
            if (MemoryFreeVerboseMessages)
            {
                fprintf (stderr, "MemoryRegister: failed to initialize memoryRecord\n");
            }

            if (exitOnFailure)
            {
                /*
                    Again, free () candidate before we exit
                */
                free (candidate);
                MemoryRelease ();
                exit (kMemoryAllocationError);
            }
            return 1;
        }
    }
    else
    {
        /*
            Container already in use
        */

        /*
            Do not register the same address twice to avoid double-free
        */
        for (tSize position = 0; position < memoryRecord . Pointer; position ++)
        {
            if (memoryRecord . Container [position] == candidate)
            {
                if (MemoryFreeVerboseMessages)
                {
                    fprintf (stderr, "MemoryRegister: requested candidate already registered\n");
                }
                return 2;
            }
        }

        /*
            Expand one sizeof (void *) at a time to avoid wasting space
        */
        memoryRecord . Size = memoryRecord . Size + sizeof (void *);
        void * * memoryRecordBuffer = realloc (memoryRecord . Container, memoryRecord . Size);

        if (! memoryRecordBuffer)
        {
            /*
                Could not expand the container, no space for new records
            */
            if (MemoryFreeVerboseMessages)
            {
                fprintf (stderr, "MemoryRegister: failed to reallocate memoryRecord\n");
            }

            if (exitOnFailure)
            {
                free (candidate);
                exit (kMemoryAllocationError);
            }
            return 1;
        }

        memoryRecord . Container = memoryRecordBuffer;
        memoryRecordBuffer = NULL;
    }

    /*
        Container set up. Write the record.
    */
    memoryRecord . Container [memoryRecord . Pointer] = candidate;
    memoryRecord . Pointer ++;

    return 0;
}

int MemoryUnregister (void * candidate)
{
    if (! candidate)
    {
        if (MemoryFreeVerboseMessages)
        {
            fprintf (stderr, "MemoryRegister: requested candidate invalid\n");
        }
        return 1;
    }

    for (tSize position = 0; position < memoryRecord . Pointer; position ++)
    {
        /*
            Find the corresponding registry and erase it
        */
        if (memoryRecord . Container [position] == candidate)
        {
            memoryRecord . Container [position] = NULL;
            return 0;
        }
    }

    /*
        Requested pointer not found in the registry
    */
    if (MemoryFreeVerboseMessages)
    {
        fprintf (stderr, "MemoryUnregister: failed to unregister requested candidate\n");
    }
    
    return 1;
}

void MemoryRelease (void)
{
    /*
        Container absent or already freed, return without doing anything
    */
    if (! memoryRecord . Container)
    {
        return;
    }

    for (tSize i = 0; i < memoryRecord . Pointer; i ++)
    {
        /*
            Free every record in the registry, except NULLs
        */
        if (memoryRecord . Container [i] )
        {
            free (memoryRecord . Container [i] );
            memoryRecord . Container [i] = NULL;
        }
    }
    /*
        Free container after all entries have been erased
    */
    free (memoryRecord . Container);

    /*
        Reset the whole registry to avoid reusing stale values
    */
    memoryRecord . Container = NULL;
    memoryRecord . Size = memoryRecord . Pointer = 0;

    return;
}