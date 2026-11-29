#include <dirent.h>
#include "../helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int check_file(char* file_path, char* search, int case_sense, int sub);
error_message search_dir_content(char* directory, char* search, int case_sense, int sub, int absolute_path, char* path, int first_it, int recursive);

error_message find_content(char* options[], int opc, char* flags[], int flc, char* path)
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
    
    // Make sure the amount of given options is correct

    if (opc < 1)
    {
        result.error = 13;
        result.message = "find-name: Too few options given";
        return result;
    }
    
    // Adjust variables according to flags

    int case_sense = 1;
    int sub = 1;
    int absolute_path = 0;
    int recursive = 0;

    for (int i = 0; i < flc; i++)
    {
        if (!strcmp("-c", flags[i]))
        {
            case_sense = 0;
        }

        if (!strcmp("-e", flags[i]))
        {
            sub = 0;
        }

        if (!strcmp("-a", flags[i]))
        {
            absolute_path = 1;
        }

        if (!strcmp("-r", flags[i]))
        {
            recursive = 1;
        }
    }

    // Get the directory that should be opened
    char* directory = (opc >= 2) ? options[1] : "./";

    result = search_dir_content(directory, options[0], case_sense, sub, absolute_path, path, 1, recursive);

    return result;
}

error_message search_dir_content(char* directory, char* search, int case_sense, int sub, int absolute_path, char* path, int first_it, int recursive){

    error_message result;

    // Open directory and make sure it succeeded
    DIR *dir = opendir(directory);
    if (dir == NULL)
    {
        if (!first_it)
        {
            result.error = 0;
            result.message = "";
            return result;
        }
        result.error = 12;
        result.message = "find-name: Error 12: Could not open directory";
        return result;
    }

    struct dirent *ent = readdir(dir);

        // Loop trough the directories entries
        while (ent != NULL)
        {   
            char* first_cat = concat(directory, "/");
            char* entry_location = concat(first_cat, ent->d_name);
            free(first_cat);
            int is_equal = check_file(entry_location, search, case_sense, sub);
            free(entry_location);
            
            // If recursive go into the subfolders
            if (recursive && (strcmp(".", ent->d_name) && strcmp("..", ent->d_name)))
            {   
                char* new_dir = concat(directory, ent->d_name);
                char* second_cat = concat(path, "/");
                char* new_path = concat(second_cat, ent->d_name);
                free(second_cat);
                search_dir_content(new_dir, search, case_sense, sub, absolute_path, new_path, 0, recursive);
                free(new_path);
                free(new_dir);
            }

            // print the object if it matches the criteria
            if (is_equal){
                char* text_to_print;
                if (absolute_path){
                    char* first_cat = concat(path, "/");
                    text_to_print = concat(first_cat , ent->d_name);
                    free(first_cat);
                    printf("%s\n", text_to_print);
                }
                else 
                {
                    char* first_cat = concat(directory, "/");
                    text_to_print = concat(first_cat , ent->d_name);
                    free(first_cat);
                    printf("%s\n", text_to_print);
                }
                
                free(text_to_print);
            }
            ent = readdir(dir);
        }

        closedir(dir);

        result.error = 0;
        result.message = "";
        return result;
    }

int check_file(char* file_path, char* search, int case_sense, int sub)
    {
        int is_equal = 0;

        int data_size = strlen(search);

        char test_string[data_size + 1];
        char string_one[data_size + 1];
        char string_two[data_size + 1];

        FILE* file = fopen(file_path, "r");

        if (file == NULL)
        {
            print("Could not open file");
            return 0;
        }

        while (fread(&test_string, sizeof(char), data_size, file) != 0)
        {
            test_string[data_size] = '\0';
            
            for (int i = 0; i < (data_size + 1); i++)
            {
                string_two[i] = test_string[i];
            }

            char* temp_string = concat(string_one, string_two);

            switch (case_sense)
            {
                case 0:
                    switch (sub)
                    {
                    case 0:
                        // If capitalization should be ignored
                        is_equal = !(strcasecmp(search, temp_string));
                        break;
                
                    default:
                        // If capitalization should be ignored and the string should be a substring
                        is_equal = (strcasestr(temp_string, search) != NULL);
                        if (is_equal)
                        {
                            free(temp_string);
                            return is_equal;
                        }
                        break;
                    }
                    break;
                default:
                    switch (sub)
                    {
                    case 0:
                        // If string should match exactly
                        is_equal = !(strcmp(search, temp_string));
                        break;
                
                    default:
                        // if string should be a substring
                        is_equal = (strstr(temp_string, search) != NULL);
                        if (is_equal)
                        {
                            free(temp_string);
                            return is_equal;
                        }
                        break;
                    }
                    break;
            }

            free(temp_string);

            for (int i = 0; i < (data_size + 1); i++)
            {
                string_one[i] = test_string[i];
            }
        }

        return is_equal;
    }