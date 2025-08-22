#include "types.h"
#include "user.h"
#include "fs.h"
#include "stat.h"
#include "autocomplete.h"

// function to open and read the root of the file system of the OS and get command names
static int get_cmds(char cmds[][32], int max_cmds)
{
    int fd, ncmds = 0;
    struct dirent de;
    struct stat st;
    if ((fd = open(".", 0)) < 0)
        return 0;

    while (read(fd, &de, sizeof(de)) == sizeof(de))
    {
        if (de.inum == 0)
            continue;
        char path[64];
        strcpy(path, "./");
        memmove(path + 2, de.name, DIRSIZ);
        path[2 + DIRSIZ] = 0;
        if (stat(path, &st) < 0)
            continue;
        if (st.type == T_FILE)
        {
            // Copy name, trim trailing spaces
            int k = DIRSIZ;
            while (k > 0 && de.name[k - 1] == ' ')
                k--;
            int j;
            for (j = 0; j < k && j < 31; j++)
                cmds[ncmds][j] = de.name[j];
            cmds[ncmds][j] = 0;
            ncmds++;
            if (ncmds >= max_cmds)
                break;
        }
    }
    close(fd);
    return ncmds;
}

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

    // get command list from user commands in file system
    char cmds[64][32];
    int ncmds = get_cmds(cmds, 64);

    // search for matches in cmds
    int nmatch = 0;
    char matches[20][32];
    for (i = 0; i < ncmds; i++)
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