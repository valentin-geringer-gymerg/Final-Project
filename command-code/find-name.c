#include <dirent.h>
#include "../helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void search_dir(DIR* dir, char* search, int case_sense, int sub, int absolute_path, char* path);

error_message find_name(char* options[], int opc, char* flags[], int flc, char* path)
{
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
    int sub = 0;
    int absolute_path = 0;

    for (int i = 0; i < flc; i++)
    {
        if (!strcmp("-c", flags[i]))
        {
            case_sense = 0;
        }

        if (!strcmp("-s", flags[i]))
        {
            sub = 1;
        }

        if (!strcmp("-a", flags[i]))
        {
            absolute_path = 1;
        }
    }

    // Get the directory that should be opened
    char* directory = (opc >= 2) ? options[1] : "./";

    // Open directory and make sure it succeeded
    DIR *dir = opendir(directory);
    if (dir == NULL)
    {
        result.error = 12;
        result.message = "find-name: Error 12: Could not open directory";
        return result;
    }

    search_dir(dir, options[0], case_sense, sub, absolute_path, path);

    closedir(dir);

    result.error = 0;
    result.message = "";
    return result;
}


void search_dir(DIR* dir, char* search, int case_sense, int sub, int absolute_path, char* path){

    struct dirent *ent = readdir(dir);

        // Loop trough the directories entries
        while (ent != NULL)
        {
            int is_equal = 0;
            switch (case_sense)
            {
                case 0:
                    switch (sub)
                    {
                    case 0:
                        // If capitalization should be ignored
                        is_equal = !(strcasecmp(search, ent->d_name));
                        break;
                
                    default:
                        // If capitalization should be ignored and the string should be a substring
                        is_equal = (strcasestr(ent-> d_name, search) != NULL);
                        break;
                    }
                    break;
                default:
                    switch (sub)
                    {
                    case 0:
                        // If string should match exactly
                        is_equal = !(strcmp(search, ent->d_name));
                        break;
                
                    default:
                        // if string should be a substring
                        is_equal = (strstr(ent->d_name, search) != NULL);
                        break;
                    }
                    break;
            }

            // print the object if it matches the criteria
            if (is_equal){
                char* text_to_print;
                if (absolute_path){
                    char* first_cat = concat(path, "/");
                    text_to_print = concat(first_cat , ent->d_name);
                    free(first_cat);
                }
                else 
                {
                text_to_print = ent->d_name;
                }
                printf("%s\n", text_to_print);
                if (absolute_path)
                {
                    free(text_to_print);
                }
            }
            ent = readdir(dir);
        }
    }