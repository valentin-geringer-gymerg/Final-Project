#include "../helpers.h"

error_message find_content(char* options[], int opc, char* flags[], int flc)
{
    // Idea: Basically same functionality as find-name except that the content matters, not the name. Therefore you can just take most of the functionality and adjust the checks

    // Problem: The data to look for could be split across multiple chunks of data

    // Solution 1: Make the chunks twice the size of the data. That way, the data could at most be split among two chunks

    // New problem: Each chunk (except for the first and last one) has to be read twice (Once in case the data's first half is in the chunk and once in case the data's second half is in the chunk)

    // Current solution: Since the data you're looking for is a string, you can make two strings:
        // String 1: Combination of the current and previous chunk
        // String 2: Combination of the current and next chunk

    // These strings can be compared against the data you're looking for
    // There might be a better solution though

    error_message result;
    result.error = 0;
    result.message = "njknj";
    return result;
}