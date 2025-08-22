#ifndef AUTOCOMPLETE_H
#define AUTOCOMPLETE_H

// Autocomplete function for shell
// buf: input buffer
// start: start pointer of the current line in the buffer
// end: end pointer of the current line in the buffer
void autocomplete(char *buf, int start, uint *end);

#endif // AUTOCOMPLETE_H
