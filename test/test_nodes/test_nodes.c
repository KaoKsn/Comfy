/*
    * Test if the map contains the correct
    * frequency value for every character present in the test_nodes_file.txt
    *
    * test_nodes_file.txt =>
    *                       1. Has every alphabet once(in lower case).
    *                       2. Has some special characters. (!, ", #, (, ), *, +, ' ')
    *                       3. Has no non-printable characters.
    *                       4. Has A, E, I, O, U twice.
*/

#include <assert.h>
#include <ctype.h>
#include <stdio.h>

#include "../../include/util.h"
#include "../../include/bt.h"

int main(int argc, char **argv)
{
    int passed = 0, n = 5;
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file\n", argv[0]);
        return 1;
    }
    node_t **freqmap = setup(argv[1]);

    // Test all the english alphabets.
    for (int i = 97; i < 26; i++)
        assert(freqmap[i]->freq == 1 && freqmap[i]->ch == (char)i);
    printf("Passed [%d/%d]: All lower case english alphabet is present only once.\n", ++passed, n);

    char cap[5] = {'A', 'E', 'I', 'O', 'U'};
    for (int i = 0; i < 5; i++) {
        int c = (int)cap[i];
        assert(freqmap[c]->freq == 2 && freqmap[c]->ch == cap[i]);
    }
    printf("Passed [%d/%d]: All upper case vowels present twice.\n", ++passed, n);

    // Test if the frequency of all the non-printable ascii characters is 0.
    for (int i = 0; i < 32; i++) {
        // Test if the characters are non-printable.
        assert(isprint(freqmap[i]->ch) == 0);
        if (i == 10)
            // Line feed.
            assert(freqmap[i]->freq == 3);
        else
            assert(freqmap[i]->freq == 0);
    }
    printf("Passed [%d/%d]: Line feed is the only non-printable ascii char and is present thrice.\n", ++passed, n);

    // Test the special characters.
    for (int i = 33; i <= 35; i++)
        assert(freqmap[i]->freq == 1 && freqmap[i]->ch == (char)i);
    for (int i = 40; i <= 43; i++)
        assert(freqmap[i]->freq == 1 && freqmap[i]->ch == (char)i);

    assert(freqmap[(int)'.']->freq == 1 && freqmap[(int)'.']->ch == '.');
    printf("Passed [%d/%d]: Special characters have right frequencies.\n", ++passed, n);

    // Whitespace count.
    assert(freqmap[(int)' ']->freq == 10 && freqmap[(int)' ']->ch == ' ');
    printf("Passed [%d/%d]: Whitespace present 10 times.\n", ++passed, n);
}
