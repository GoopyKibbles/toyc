/*
    Simple library that implement strings in C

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

# ifndef GETSTRING_H
# define GETSTRING_H 1

/*
    Variable type "string", identified as tString (string_t)
*/
typedef char * tString;
typedef tString string_t;

# include <stdio.h>
/*
    Read an LF or CRLF terminated line from a given stream, then return the string.
    When EOF is reached before any character read, NULL is returned.
    Returned string will be automatically freed on program exit.
*/
char * FGetString (FILE * stream);

/*
    Read an LF or CRLF terminated line from stdin, then return the string.
    Returned string will be automatically freed on program exit.
*/
char * GetString (void);

/*
    Read a "separator"-separated token from a given stream, then return the token.
    If separator is NULL, the content of stream is returned.
    NULL is returned on EOF.
    Returned token will be automatically freed on program exit.
*/
char * FGetToken (FILE * stream, const char * separator);

/*
    Read a "separator"-separated token from stdin, then return the token.
    Returned token will be automatically freed on program exit.
*/
char * GetToken (const char * separator);

# endif