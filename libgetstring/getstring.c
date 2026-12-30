# include <stdio.h>
# include <stdlib.h>
# include <stdbool.h>
# include <string.h>

# include "../libmemoryfree/memoryfree.h"
# include "getstring.h"

/*
    Check whether candidate is a pre-defined separator
*/
static bool IsSeparator (const int candidate, const char * separator)
{
    if (candidate == EOF || candidate == '\0')
    {
        return true;
    }

    for (tSize i = 0; i < strlen (separator); i ++)
    {
        if (candidate == separator [i] )
        {
            return true;
        }
    }

    return false;
}

char * FGetString (FILE * stream)
{
    if (! stream)
    {
        return NULL;
    }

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
            if (c == EOF && position == 0)
            {
                free (buffer);
                return NULL;
            }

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

    if (MemoryRegister (buffer, true) != 0)
    {
        /*
            buffer can't be registered, so we have to take care of it here
        */
        free (buffer);
        exit (kMemoryAllocationError);
    }

    return buffer;
}

char * GetString (void)
{
    return FGetString (stdin);
}

char * FGetToken (FILE * stream, const char * separator)
{
    /*
        Return NULL if stream is invalid
    */
    if (! stream)
    {
        return NULL;
    }
    if (! separator)
    {
        /*
            Return the whole stream,
        */
        return FGetToken (stream, "\0");
    }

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

        if (IsSeparator (c, separator) )
        {
            if (position == 0)
            {
                if (c == EOF || c == '\0')
                {
                    free (buffer);
                    return NULL;
                }

                continue;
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

    if (MemoryRegister (buffer, true) != 0)
    {
        /*
            buffer can't be registered, so we have to take care of it here
        */
        free (buffer);
        exit (kMemoryAllocationError);
    }

    return buffer;
}

char * GetToken (const char * separator)
{
    return FGetToken (stdin, separator);
}