# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>

# include "../libmemoryfree/memoryfree.h"
# include "getstring.h"

char * FGetString (FILE * stream)
{
    tSize bufferSize = sizeof (void * ) * 2;
    tString buffer = malloc (bufferSize);
    if (! buffer)
    {
        fprintf (stderr, "allocation error\n");
        exit (kMemoryAllocationError);
    }
    int c = 0;
    tSize position = 0;

    while (true)
    {
        if (position >= bufferSize)
        {
            bufferSize = bufferSize + sizeof (void * ) * 2;
            tString tmpBuffer = realloc (buffer, bufferSize);
            if (! tmpBuffer)
            {
                fprintf (stderr, "allocation error\n");
                free (buffer);
                exit (kMemoryAllocationError);
            }
            buffer = tmpBuffer;
        }

        c = fgetc (stream);
        if (c == '\0' || c == '\r' || c == '\n' || c == EOF)
        {
            if (c == '\r')
            {
                /*
                    CRLF handling here. Why can't they just use LF???
                */
                c = fgetc (stream);
                if (c != '\n' && c != '\0' && c != EOF)
                {
                    ungetc (c, stream);
                    buffer [position] = '\r';
                    position ++;
                    continue;
                }
            }
            buffer [position] = '\0';
            break;
        }
        else
        {
            buffer [position] = c;
        }
        position ++;
    }

    MemoryRegister (buffer, true);
    return buffer;
}

char * GetString (void)
{
    return FGetString (stdin);
}