#include "types.h"
#include "defs.h"
#include "autocomplete.h"

// Helper function to print a char array as a string using cprintf
void print_chars_as_string(const char *arr, int len)
{
    char tmp[64];
    int i;
    if (len > 63)
        len = 63;
    for (i = 0; i < len; i++)
        tmp[i] = arr[i];
    tmp[len] = 0;
    cprintf("%s", tmp);
}
// Hardcoded command list
static char *cmds[] = {
    "ls", "cat", "echo", "mkdir", "rm", "sh", "grep", "kill", "ln", "stressfs", "usertests", "wc", "zombie", "init", 0};

void autocomplete(char *buf, int start, uint *end)
{
    // buf[start] to buf[end-1] is the current line/command
    int wordlen = *end - start;
    char word[32];
    int i;
    for (i = 0; i < wordlen && i < 31; i++)
        word[i] = buf[start + i];
    word[i] = 0;

    // search for matches in cmds
    int nmatch = 0;
    char matches[20][32];
    for (i = 0; cmds[i]; i++)
    {
        int j = 0;
        while (word[j] && cmds[i][j] && word[j] == cmds[i][j])
            j++;
        if (word[j] == 0)
        {
            // prefix matches
            int k;
            for (k = 0; cmds[i][k] && k < 31; k++)
                matches[nmatch][k] = cmds[i][k];
            matches[nmatch][k] = 0;
            nmatch++;
        }
    }

    if (nmatch == 1)
    {
        int cmdlen = strlen(matches[0]);
        int j;
        // Overwrite the buffer from wordstart with the matched command
        for (j = 0; j < cmdlen; j++)
            buf[start + j] = matches[0][j];
        buf[start + cmdlen] = 0; // Null terminate
        // Print the rest of the command after the match
        print_chars_as_string(&matches[0][*end - start], cmdlen - *end + start);
        *end = start + cmdlen; // Update end to point after the new command
    }
    else if (nmatch > 1)
    {
        cprintf("\n"); 
        // print all the matched commands
        for (i = 0; i < nmatch; i++)
            cprintf("%s ", matches[i]);
        cprintf("\n$ ");
        //re-print the already typed part of the word
        print_chars_as_string(&buf[start], *end - start);
    }
    // If no match, do nothing
}