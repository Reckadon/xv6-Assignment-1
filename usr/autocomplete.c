#include "types.h"
#include "user.h"
#include "autocomplete.h"

// Hardcoded command list
static char *cmds[] = {
    "ls", "cat", "echo", "mkdir", "rm", "sh", "grep", "kill", "ln", "stressfs", "usertests", "wc", "zombie", "init", 0};

void autocomplete(char *buf, int start, int *end)
{
    // printf(2, "\nautocomplete called with %s and end = %d\n", buf, *end);
    // buf[start] to buf[end-1] is the current line/command
    int wordlen = *end;
    char word[32];
    int i;
    for (i = 0; i < wordlen && i < 31; i++)
        word[i] = buf[i];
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
        // Overwrite the buffer from wordth the matched command
        for (j = 0; j < cmdlen; j++)
            buf[j] = matches[0][j];
        buf[cmdlen] = 0; // Null terminate
        // Print the rest of the command after the match
        printf(2, "%s", &matches[0][*end]);
        *end = cmdlen; // Update end to point after the new command
    }
    else if (nmatch > 1)
    {
        printf(2, "\n");
        // print all the matched commands
        for (i = 0; i < nmatch; i++)
            printf(2, "%s ", matches[i]);
        printf(2, "\n$ ");
        // re-print the already typed part of the word
        printf(2, "%s", buf);
    }
    // If no match, do nothing
}