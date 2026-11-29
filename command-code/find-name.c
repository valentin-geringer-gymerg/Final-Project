#include <dirent.h>
#include "../helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

error_message search_dir(char* directory, char* search, int case_sense, int sub, int absolute_path, char* path, int first_it, int recursive, int opc);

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
    int recursive = 0;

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

        if (!strcmp("-r", flags[i]))
        {
            recursive = 1;
        }
    }

    // Get the directory that should be opened
    char* directory = (opc >= 2) ? options[1] : "./";

    if (opc >= 2)
    {
        char* first_cat = concat(path, "/");
        char* new_path = concat(first_cat, options[1]);
        result = search_dir(directory, options[0], case_sense, sub, absolute_path, new_path, 1, recursive, opc);
        free(first_cat);
        free(new_path);
    }
    else 
    {
        result = search_dir(directory, options[0], case_sense, sub, absolute_path, path, 1, recursive, opc);

    }

    return result;
}


error_message search_dir(char* directory, char* search, int case_sense, int sub, int absolute_path, char* path, int first_it, int recursive, int opc){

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
            
            // If recursive go into the subfolders
            if (recursive && (strcmp(".", ent->d_name) && strcmp("..", ent->d_name)))
            {   
                char* new_dir = concat(directory, ent->d_name);
                char* second_cat = concat(path, "/");
                char* new_path = concat(second_cat, ent->d_name);
                free(second_cat);
                search_dir(new_dir, search, case_sense, sub, absolute_path, new_path, 0, recursive, opc);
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
                else if (opc >= 2)
                {
                    char* first_cat = concat(directory, "/");
                    text_to_print = concat(first_cat , ent->d_name);
                    free(first_cat);
                    printf("%s\n", text_to_print);
                }
                else 
                {
                    char* first_cat = concat(directory, "/");
                    text_to_print = concat(first_cat , ent->d_name);
                    free(first_cat);
                    printf("%s\n", &text_to_print[2]);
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