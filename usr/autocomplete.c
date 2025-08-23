#include "types.h"
#include "user.h"
#include "fs.h"
#include "stat.h"
#include "autocomplete.h"

// this file uses `tries` data structure, popularly used for this exact purpose of autocomplete suggestions, to store the available user commands, parsed from the OS' filesystem. Then, traversal is performed on the trie to provide autocomplete functionality.

#define MAX_TRIE_NODES 1024
#define MAX_CMD_LEN 32

struct TrieNode
{
    char is_end;
    struct TrieNode *children[128];
};

static struct TrieNode trie_nodes[MAX_TRIE_NODES];
static int trie_node_count = 0;
static struct TrieNode *trie_root = 0;
static int trie_built = 0;

static struct TrieNode *new_trie_node()
{
    if (trie_node_count >= MAX_TRIE_NODES)
        return 0;
    struct TrieNode *node = &trie_nodes[trie_node_count++];
    node->is_end = 0;
    for (int i = 0; i < 128; i++)
        node->children[i] = 0;
    return node;
}

static void trie_insert(struct TrieNode *root, char *word)
{
    struct TrieNode *node = root;
    for (int i = 0; word[i]; i++)
    {
        unsigned char c = word[i];
        if (!node->children[c])
            node->children[c] = new_trie_node();
        node = node->children[c];
    }
    node->is_end = 1;
}

// function to start from a node and collect all the branches words
static void trie_collect(struct TrieNode *node, char *prefix, int depth, char matches[][MAX_CMD_LEN], int *nmatch, int maxmatch)
{
    if (!node || *nmatch >= maxmatch)
        return;
    if (node->is_end)
    {
        prefix[depth] = 0;
        int k;
        for (k = 0; prefix[k] && k < MAX_CMD_LEN - 1; k++)
            matches[*nmatch][k] = prefix[k];
        matches[*nmatch][k] = 0;
        (*nmatch)++;
        if (*nmatch >= maxmatch)
            return;
    }
    for (int i = 0; i < 128; i++)
    {
        if (node->children[i])
        {
            prefix[depth] = i;
            trie_collect(node->children[i], prefix, depth + 1, matches, nmatch, maxmatch);
        }
    }
}

// this function used ls.c like logic to open and parse the current directory in the OS' filesystem and build the command trie
static void build_cmd_trie()
{
    if(trie_built) return;
    trie_node_count = 0;
    trie_root = new_trie_node();
    int fd;
    struct dirent de;
    struct stat st;
    if ((fd = open(".", 0)) < 0)
        return;
    while (read(fd, &de, sizeof(de)) == sizeof(de))
    {
        // printf(2, "found entry: %s\n", de.name);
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
            // printf(2, "cmd: %s\n", de.name);
            int k = DIRSIZ;
            while (k > 0 && de.name[k - 1] == ' ')
                k--;
            char cmd[MAX_CMD_LEN];
            int j;
            for (j = 0; j < k && j < MAX_CMD_LEN - 1; j++)
                cmd[j] = de.name[j];
            cmd[j] = 0;
            trie_insert(trie_root, cmd);
        }
    }
    close(fd);
    trie_built = 1;
}

// recursively traverse the whole trie for visualising the same
void print_trie(struct TrieNode *node, int depth)
{
    if (!node)
        return;
    for (int i = 0; i < 128; i++)
    {
        if (node->children[i])
        {
            for (int j = 0; j < depth; j++)
                printf(2, " ");
            printf(2, "%c\n", i);
            print_trie(node->children[i], depth + 1);
        }
    }
}

void autocomplete(char *buf, int start, int *end)
{
    int wordlen = *end;
    char word[MAX_CMD_LEN];
    int i;
    for (i = 0; i < wordlen && i < MAX_CMD_LEN - 1; i++)
        word[i] = buf[i];
    word[i] = 0;

    // build trie if not already built
    build_cmd_trie();

    // traverse and print whole trie
    // printf(2, "\n");
    // print_trie(trie_root, 0);

    // Traverse trie for prefix
    struct TrieNode *node = trie_root;
    for (i = 0; word[i]; i++)
    {
        unsigned char c = word[i];
        if (!node->children[c])
        {
            node = 0;
            break;
        }
        node = node->children[c];
    }

    // Collect matches
    int nmatch = 0;
    // assuming only 20 commands can be matched at max
    char matches[20][MAX_CMD_LEN];
    char prefix[MAX_CMD_LEN];
    for (int k = 0; k < i; k++)
        prefix[k] = word[k];
    trie_collect(node, prefix, i, matches, &nmatch, 20);

    // if 1 exact match, autocomplete it
    if (nmatch == 1)
    {
        int cmdlen = strlen(matches[0]);
        int j;
        for (j = 0; j < cmdlen; j++)
            buf[j] = matches[0][j];
        buf[cmdlen] = 0;
        printf(2, "%s", &matches[0][*end]);
        *end = cmdlen;
    }
    // if more than 1 matches, print all of them and then re-print the buffer
    else if (nmatch > 1)
    {
        printf(2, "\n");
        for (i = 0; i < nmatch; i++)
            printf(2, "%s ", matches[i]);
        printf(2, "\n$ ");
        printf(2, "%s", buf);
    }
    // If no match, do nothing
}