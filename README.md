# File utils
#### Video Demo:  https://youtu.be/Z_Y7XnYHoak
#### Description:

In general, the format for all commands is `file-utils [command] [options] [flags]`.\
While the commands attempt to differentiate between flags and options, thus allowing you to insert flags between options and vice versa, the code expects you to use the commands the intended way and therefore also works best if you do so.\
Additionally, the options have to be in the correct order as stated in the command template.

To see all available commands, use the `-h` flag and don't specify a command:

Example:

```console
file-utils -h
```
If you want to see a command's functionality and template, specify a command and use the `-h` flag (`file-utils [command] -h`):

Example:

```console
file-utils find-name -h
```
The options first state each option's name, followed by a colon, then whether the option is necessary and then the meaning in brackets. If you want to specify an option where specification is not necessary, preceded by an option you don't want to specify, use the according flags.

File utils offers the following commands:

All files:\
`cp-it`\
`find-name`

Text:\
`find-content`



Since the functionality of this program as whole is split into multiple programs, each has to be explained itself.

The most important part of the program is `file-utils.c` which handles the execution of certain commands. At the beginning of the program you have to enter each commands name, minimum amount of options, maximum amount of options and minimum amount of flags. While this program could have been implemented in a way such that it gets this information automatically, I decided not to since it would have added limitations on how you can write your description and would have caused errors if someone did not follow these limitations.

First, the command makes sure that enough options are given (Since there might be commands that don't need any options or flags, the minimum of args in general is 2). The code then checks whether the user wants to see the command list and shows it if that is the case. Else it checks whether the given command exists, gets the directory the command is being ran in and sorts the args into flags and options. If the help flag is among the flag, the individual command's help page gets displayed. Else the script runs the command with the given options.

New commands can be easily added by adding them to the command list at the top and adding the command to the if statements neae the end of the main function, thus making the program easy to expand.

`file-utils.c` also has two functions other than main. The first one (`get_help`) is responsible for printing a given commands help page. This is achieved by getting the text file in the command-templates folder that has a name that matches the command's (except for the .txt of course). The file then gets opened and every character in it gets printed. The seconds function (`print_list`) prints all the available commands' names.

Up next is `helpers.c` which adds helper functions for the commands but is not a command per se. The programm also has a file called `helpers.h` that is responsible for the helper functions header and the header commands' respective functions. There are a total of 7 helper functions whose functionality is as follows:

`concat` - Concatenates two string in a way that is easier than always having to use strcat\
`clear_stdin` - Clears stdin\
`get_digits` - gets the amount of digits a given number has\
`itoa` - converts an int to a string\
`print` - prints the given text, adding a line break afterwards automatically\
`tenToThe` - returns ten to the power of the given number\
`todigit` - convert a digit into a char

The currently available commands are defined in the following files:

`cp-it.c` :

First makes sure that the input by the user is correct (The amount of options and files to be copied to be specific) and then adjust the variables according to the flags. It then gets the position of the file extension's dot and the part where the number start if findable in the given name. It then splits the file name into a prefix, number and suffix, copies the original file's data into the according file and increases the number. After this it checks whether some of the files that would be a result of running the command already exists and ask the user if they should be replaced or not. It then copies the data into each file that should be copied. The code then copies the data into each file respectively.

The code also utilizes two functions. `get_dot_position` on the one hand which gets the position of the dot in the file extension and `get_num_start` which gets the position where the number starts

`find-name.c` :

First makes sure that the users input is correct, then adjust the variables according to the flags and searches through the fitting files.

This code utilizes one fuction (`search_dir`). This function opens a directory and reacts fitingly in case of failure, then goes through this directory's contents and checks whether it fits the criteria given by the flags and the text to search for. It then tries to use each element as a subfolder through recursion, regardless of whether the element fits the criteria or not. If the element does fit the criteria, the element's path (or absolute path depending on the flags) get printed.

`find-content.c` :

Works similarily to `find-name.c` with the difference being the check whether the element matches. Instead of looking at the elements name like `find-name`, `find-content` look at its content. Otherwise the code is pretty much exactly the same

While doing so, find content utilizes two functions. `seach_dir_content` which works like `find-name`'s `search_dir` and `check_file` which reads the file's content in chunks twice the size of the text the user is looking for. Two chunks that are next to each other are overlapping. The size of these overlaps is the size of the term that is being searched. That way, you're guranteed to find the data you're looking for in one of these chunks if it is somewhere in the file.
