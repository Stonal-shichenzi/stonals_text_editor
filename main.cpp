#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cmath>
#include <vector>
#include <string>
#include <fstream>
#include "cpp_fix.hpp"
using namespace std;
void sleep(float seconds);
void clean();
void set_cursor_position(short row, short column);
bool set_console_text_colour(WORD colour);
bool set_console_text_default_colour();
string getcwd();
bool chdir(const string &path);
vector<string> listdir(const string &path);
bool isfile(const string &path);
bool isdir(const string &path);
int byte_of_number(int number);
string multiple_characters(char character, int number);
string number_with_space_back(int number, int length);
string boolean_to_string(bool value);
vector<string> split(const string &str, const string &delimiter = "");
string join(vector<string> tokens, const string &delimiter);
string replace_substring(const string &str, const string &sub, const string &new_string);
string display_row_number(const vector<string> &text);
string deal_command(string command, const vector<string> &file_lines = {});

// Constant
const int TEXT_EDITOR_STATUS_COMMAND = 0;
const int TEXT_EDITOR_STATUS_FILE = 1;
const int TEXT_EDITOR_STATUS_PATH = 2;
const int TEXT_EDITOR_STATUS_EDITING_FILE = 3;
const int TEXT_EDITOR_STATUS_EDITING_FILE_ROW = 4;
const int TEXT_EDITOR_STATUS_EDITING_FILE_ROW_REMOVE = 5;

// Global Variables
bool opening_file = false, is_unicode_utf8 = true, with_row_number = false, saved_file = true;
int status = TEXT_EDITOR_STATUS_COMMAND;
string warning_value = "";
string error_value = "";
string opening_file_name, switching_directory;

// Main function
int main()
{
    string command = "", console, dir_pos, file_content = "", line_of_file = "";
    int row;
    vector<string> file_lines = {};
    system("title Stonal's Text Editor");
    set_console_text_default_colour();
    while(true)
    {
        clean();
        dir_pos = getcwd();
        set_console_text_colour(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        switch(status)
        {
            case TEXT_EDITOR_STATUS_COMMAND:
                cout << "COMMAND:  ";
                break;
            case TEXT_EDITOR_STATUS_FILE:
                cout << "FILE:     ";
                break;
            case TEXT_EDITOR_STATUS_PATH:
                cout << "FOLDER:   ";
                break;
            case TEXT_EDITOR_STATUS_EDITING_FILE:
                cout << "CONTENT:  ";
                break;
            case TEXT_EDITOR_STATUS_EDITING_FILE_ROW:
                cout << "ROW:      ";
                break;
            case TEXT_EDITOR_STATUS_EDITING_FILE_ROW_REMOVE:
                cout << "ROW:      ";
                break;
            default:
                cout << "COMMAND:  ";
                break;
        }
        set_console_text_default_colour();
        cout << command << endl;
        set_console_text_colour(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << "LOCATION: ";
        set_console_text_default_colour();
        cout << dir_pos;
        if(opening_file)
        {
            if(dir_pos.back() != '\\')
                cout << '\\';
            cout << opening_file_name;
            if(not saved_file)
            {
                set_console_text_colour(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
                cout << '*';
            }
        }
        set_console_text_colour(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << "\nMODE:     ";
        set_console_text_colour(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        if(opening_file)
            cout << "FILE OPERATION";
        else
            cout << "DIRECTORY";
        if(error_value != "")
        {
            set_console_text_colour(FOREGROUND_RED | FOREGROUND_INTENSITY);
            cout << "\nERROR:    " << error_value;
        }
        else if(warning_value != "")
        {
            set_console_text_colour(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            cout << "\nWARNING:  " << warning_value;
        }
        else
            cout << endl;
        set_console_text_default_colour();
        if(opening_file)
        {
            if(with_row_number)
                console = "\n" + display_row_number(file_lines);
            else
                console = "\n" + join(file_lines, "\n");
            set_console_text_colour(FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        }
        cout << console;
        set_cursor_position(0, command.size() + 10);
        unsigned char character_input = _getch();
        if(character_input >= ' ')
            command.push_back(character_input);
        else if(character_input == 27)
        {
            command.clear();
        }
        else if(character_input == 8)
        {
            if(command.size() > 0)
                command.pop_back();
        }
        else if(character_input == 13)
        {
            if(status == TEXT_EDITOR_STATUS_COMMAND)
            {
                if(command == "exit")
                {
                    if(opening_file)
                    {
                        opening_file = false;
                        file_content.clear();
                        warning_value.clear();
                        error_value.clear();
                        command.clear();
                        console.clear();
                        continue;
                    }
                    else
                        break;
                }
                warning_value.clear();
                error_value.clear();
                if(opening_file)
                    console = string(deal_command(command, file_lines));
                else
                    console = string(deal_command(command));
                command.clear();
            }
            else if(status == TEXT_EDITOR_STATUS_FILE)
            {
                if(command.front() == '*')
                {
                    vector<string> directories = listdir(getcwd());
                    switching_directory = directories.at(stoi(command.substr(1)) - 1);
                }
                else
                    switching_directory = command;
                opening_file = true;
                opening_file_name = switching_directory;
                console.clear();
                if(not isfile(opening_file_name))
                {
                    ofstream file_class;
                    file_class.open(opening_file_name);
                    file_class.close();
                }
                ifstream file_class;
                file_lines.clear();
                file_class.open(opening_file_name);
                while(getline(file_class, line_of_file))
                {
                    file_lines.push_back(line_of_file);
                    file_content += line_of_file + "\n";
                }
                file_class.close();
                command.clear();
                console.clear();
                if(file_content.empty())
                    file_lines.push_back("");
                status = TEXT_EDITOR_STATUS_COMMAND;
            }
            else if(status == TEXT_EDITOR_STATUS_PATH)
            {
                if(command.find(':') != string::npos)
                {
                    switching_directory = replace_substring(command, string("/"), string("\\"));
                    unsigned int last_devider = switching_directory.rfind("\\");
                    dir_pos = switching_directory.substr(0, last_devider);
                    switching_directory = switching_directory.substr(last_devider + 1);
                }
                else if(command.front() == '*')
                {
                    vector<string> directories = listdir(getcwd());
                    if(stoi(command.substr(1)) <= directories.size())
                        directories.at(stoi(command.substr(1)) - 1);
                    else
                        error_value = "Index out of range: " + command.substr(1);
                }
                else
                    switching_directory = command;
                if(not chdir(switching_directory))
                    error_value = "Directory does not exist: " + switching_directory;
                command.clear();
                console.clear();
                status = TEXT_EDITOR_STATUS_COMMAND;
            }
            else if(status == TEXT_EDITOR_STATUS_EDITING_FILE)
            {
                if(row > file_lines.size())
                    file_lines.push_back(command);
                else if(row == 0)
                    file_lines.insert(file_lines.begin(), command);
                else
                    file_lines[row - 1] = command;
                command.clear();
                status = TEXT_EDITOR_STATUS_COMMAND;
            }
            else if(status == TEXT_EDITOR_STATUS_EDITING_FILE_ROW)
            {
                if(command == "exit")
                    continue;
                else
                {
                    row = stoi(command);
                    command.clear();
                    status = TEXT_EDITOR_STATUS_EDITING_FILE;
                }
            }
            else if(status == TEXT_EDITOR_STATUS_EDITING_FILE_ROW_REMOVE)
            {
                if(command == "exit")
                    status = TEXT_EDITOR_STATUS_COMMAND;
                else
                {
                    row = stoi(command);
                    command.clear();
                    file_lines.erase(file_lines.begin() + row - 1);
                    status = TEXT_EDITOR_STATUS_COMMAND;
                }
            }
        }
        sleep(0.001);
        clean();
    }
    return 0;
}

// Windows API Functions
void sleep(float seconds)
{
    Sleep(seconds * 1000);
}
void clean()
{
    system("cls");
}
void set_cursor_position(short row, short column)
{
    HANDLE handle_console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position = {column, row};
    SetConsoleCursorPosition(handle_console, position);
}
bool set_console_text_colour(WORD colour)
{
    HANDLE handle_console = GetStdHandle(STD_OUTPUT_HANDLE);
    return SetConsoleTextAttribute(handle_console, colour);
}
bool set_console_text_default_colour()
{
    return set_console_text_colour(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}
string getcwd()
{
    char buffer[MAX_PATH];
    if(GetCurrentDirectoryA(MAX_PATH, buffer) != 0)
        return string(buffer);
    else
        return "";
}
bool chdir(const string &path)
{
    return SetCurrentDirectoryA(path.c_str()) != 0;
}
vector<string> listdir(const string &path)
{
    vector<string> entries;
    string searching_path = path + "\\*";
    WIN32_FIND_DATAA find_data;
    HANDLE handle_find = FindFirstFileA(searching_path.c_str(), &find_data);
    if(handle_find == INVALID_HANDLE_VALUE)
        return entries;
    do
    {
        string name = find_data.cFileName;
        if(name != "." and name != "..")
            entries.push_back(name);
    }
    while(FindNextFileA(handle_find, &find_data));
    FindClose(handle_find);
    return entries;
}
bool isfile(const string &path)
{
    DWORD attribute = GetFileAttributesA(path.c_str());
    return attribute != INVALID_FILE_ATTRIBUTES and not (attribute & FILE_ATTRIBUTE_DIRECTORY);
}
bool isdir(const string &path)
{
    DWORD attribute = GetFileAttributesA(path.c_str());
    return attribute != INVALID_FILE_ATTRIBUTES and (attribute & FILE_ATTRIBUTE_DIRECTORY);
}

// String Functions
int byte_of_number(int number)
{
    if(number == 0)
        return 1;
    if(number < 0)
        return byte_of_number(-number) + 1;
    return int(floor(log10(double(number)))) + 1;
}
string multiple_characters(char character, int number)
{
    vector<char> string_array(number, character);
    char *array_begin = &string_array.front();
    string result = string(array_begin);
    result.resize(number);
    return result;
}
string number_with_space_back(int number, int length)
{
    string result = to_string(number);
    result.resize(length, ' ');
    return result;
}
string boolean_to_string(bool value)
{
    return value ? "true" : "false";
}
vector<string> split(const string &str, const string &delimiter)
{
    vector<string> tokens;
    unsigned int start = 0, ending = str.find(delimiter);
    while(ending = string::npos)
    {
        tokens.push_back(str.substr(start, ending - start));
        start = ending + delimiter.size();
        ending = str.find(delimiter, start);
    }
    tokens.push_back(str.substr(start));
    return tokens;
}
string join(vector<string> tokens, const string &delimiter)
{
    string value = tokens.front();
    for(unsigned int i = 1; i < tokens.size(); ++ i)
        value += delimiter + tokens.at(i);
    return value;
}
string replace_substring(const string &str, const string &sub, const string &new_string)
{
    string result = str;
    while(result.find(sub) != string::npos)
    {
        result.replace(result.find(sub), sub.size(), new_string);
    }
    return result;
}
string display_row_number(const vector<string> &text)
{
    vector<string> rows = text;
    unsigned int length = rows.size();
    for(unsigned int i = 0; i < length; ++ i)
        rows[i] = number_with_space_back(i + 1, byte_of_number(length) + 1) + (is_unicode_utf8 ? encoding::UTF8ToGBK(rows.at(i)) : rows.at(i));
    return join(rows, "\n");
}

// Deal Command
string deal_command(string command, const vector<string> &file_lines)
{
    string result = "";
    if(opening_file)
    {
        string file_content;
        ifstream file_class;
        file_class.open(opening_file_name);
        file_class >> file_content;
        file_class.close();
        if(command.empty())
        {
            return "";
        }
        else if(command == "enc")
        {
            is_unicode_utf8 = not is_unicode_utf8;
            return string("$VARIABLE encoding -> ") + (is_unicode_utf8 ? "UTF-8" : "default");
        }
        else if(command == "var")
        {
            warning_value = "Cannot display programme variables when opening a file";
            return string("encoding -> ") + (is_unicode_utf8 ? "UTF-8" : "default");
        }
        else if(command == "row")
        {
            with_row_number = not with_row_number;
        }
        else if(command == "del")
        {
            status = TEXT_EDITOR_STATUS_EDITING_FILE_ROW_REMOVE;
        }
        else if(command == "save")
        {
            ofstream file_override;
            file_override.open(opening_file_name);
            file_override << file_lines.front();
            for(int i = 1; i < file_lines.size(); ++ i)
            {
                file_override << '\n' << file_lines.at(i);
            }
        }
        else if(command == "edit")
        {
            status = TEXT_EDITOR_STATUS_EDITING_FILE_ROW;
        }
        else if(command == "cd" or command == "dir" or command == "open")
        {
            error_value = "Invalid command in file operation: " + command;
            return "";
        }
        else
        {
            error_value = "Invalid command: " + command;
            return "";
        }
        return file_content;
    }
    else
    {
        if(command.empty())
        {
            return "";
        }
        else if(command == "dir")
        {
            vector<string> local_dir_sub = listdir(getcwd());
            for(unsigned int i = 1; i <= local_dir_sub.size(); ++ i)
                result += "\n" + number_with_space_back(i, byte_of_number(local_dir_sub.size()) + 1) + local_dir_sub.at(i - 1);
            return result;
        }
        else if(command == "cd")
        {
            status = TEXT_EDITOR_STATUS_PATH;
            vector<string> local_dir_sub = listdir(getcwd());
            for(unsigned int i = 1; i <= local_dir_sub.size(); ++ i)
                result += "\n*" + number_with_space_back(i, byte_of_number(local_dir_sub.size()) + 1) + local_dir_sub.at(i - 1);
            return result;
        }
        else if(command == "open")
        {
            status = TEXT_EDITOR_STATUS_FILE;
            vector<string> local_dir_sub = listdir(getcwd());
            for(unsigned int i = 1; i <= local_dir_sub.size(); ++ i)
                result += "\n*" + number_with_space_back(i, byte_of_number(local_dir_sub.size()) + 1) + local_dir_sub.at(i - 1);
            return result;
        }
        else if(command == "enc")
        {
            is_unicode_utf8 = not is_unicode_utf8;
            return string("$VARIABLE encoding -> ") + (is_unicode_utf8 ? "UTF-8" : "default");
        }
        else if(command == "var")
        {
            return string("encoding -> ") + (is_unicode_utf8 ? "UTF-8" : "default");
        }
        else if(command == "row" or command == "edit")
        {
            error_value = "Invalid command out of file operation: " + command;
            return "";
        }
        else if(command == "help")
        {
            string help_information = "";
            help_information += "\nenc  Switch the encoding between UTF-8 and default";
            help_information += "\nhelp Show these text";
            help_information += "\nvar  Show programme variables";
            help_information += "\n< DIRECTORY >";
            help_information += "\ncd   Switch to a directory";
            help_information += "\ndir  List the files or folders of the path";
            help_information += "\nexit Close the programme";
            help_information += "\nopen Open a file";
            help_information += "\n< FILE OPERATION >";
            help_information += "\ndel  Remove a line";
            help_information += "\nedit Edit the file";
            help_information += "\nexit Close the file";
            help_information += "\nrow  Display row numbers";
            help_information += "\nsave Save the file";
            help_information += "\n< HINT >";
            help_information += "\n*1   Switch to the first folder";
            return help_information;
        }
        else
        {
            error_value = "Invalid command: " + command;
            return "";
        }
    }
}
