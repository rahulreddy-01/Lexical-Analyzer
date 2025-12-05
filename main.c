#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "lex_functions.h"

int main(int argc, char *argv[])
{
    //Validating Number of CLA passed is matching to required numbers or not.
    if(argc != 2)
    {
        printf(BOLD_RED"Error: Please provide exactly one C source file.\n"RESET BOLD_YELLOW"Usage: ./a.out <source_file.c>\n"RESET);
        return 0;
    }

    //Declaring required variables and structures
    char ch, *ptr, next;
    int size = 0, allocate = 30, count = 0, strct_size = 15, len, ret;
    lexMembers symbols;
    symbols.curely_b = symbols.para_b = symbols.square_b = symbols.lc = symbols.square_err = symbols.para_err = 0;
    symbols.line_count = 1;

    //Validating the File name whether its .c file or not
    len = strlen(argv[1]);
    if(!(argv[1][len - 2] == '.' && argv[1][len - 1] == 'c'))
    {
        printf(BOLD_RED"Error: Unsupported file type.\n"RESET BOLD_YELLOW"Usage: ./a.out <source_file.c>\n"RESET);
        return 0;
    }

    //Allocating dynamic memory for error printing array
    error *err = (error *) malloc(strct_size * sizeof(error));
    if(err == NULL)
    {
        printf("error : array not allocated!\n");
        return 0;
    }

    //Opening the .c file
    FILE * fptr;
    fptr = fopen(argv[1], "r");
    if(fptr == NULL)
    {
        printf("File Not exists!\n");
        free(err);
        return 0;
    }

    //Allocating memory dynamically for Buffer string
    ptr = (char *) malloc(allocate);
    if(ptr == NULL)
    {
        printf("Memory Not Allocated!\n");
        free(err);
        fclose(fptr);
        return 0;
    }
    
    //Loop for tokenizing the file
    while((ch = fgetc(fptr)) != EOF)
    {
        if((ptr[0] != '\"' || size == 0) && ch == '\n')
        {
            if(symbols.para_err > 0 || symbols.square_err > 0)
            {
                err[symbols.lc].line = symbols.line_count;
                sprintf(err[symbols.lc++].error_msg, "%s", "error : [ or ( Braces Opened but Braces Not closed!");
            }
            if(symbols.para_err < 0 || symbols.square_err < 0)
            {
                err[symbols.lc].line = symbols.line_count;
                sprintf(err[symbols.lc++].error_msg, "%s", "error : ] or ) Braces closed without opening!");
            }
            symbols.para_err = symbols.square_err = 0;
            symbols.line_count++;
        }
        if(symbols.lc >= strct_size - 1)
        {
            strct_size += 10;
            err = (error *) realloc(err, strct_size * sizeof(error));
            if(err == NULL)
            {
                printf("Error array reallocation failed!\n");
                free(ptr);
                fclose(fptr);
                return 0;
            }
        }
        if(size >= allocate - 1)
        {
            allocate *= 2;
            ptr = realloc(ptr, allocate);
            if(ptr == NULL)
            {
                printf("Buffer array reallocation failed!\n");
                free(err);
                fclose(fptr);
                return 0;
            }
        }

        //Function to skip the comments and pre-processors and macros.
        if((ch == '#' && size == 0) || ch == '/')
        {
            ret = comment_skip(ch, fptr, &symbols, err, argv[1]);
            if(ret == 1)
            {
                return 0;
            }
            else if(ret == 2)
            {
                continue;
            }
        }
        
        //Conditional constructs for tokenizing
        if((ch == '\'') || ( ((size <= 2) || (ptr[1] == '\\' && size <= 3) ) &&(ptr[0] == '\'') && (ch >= 32 && ch <= 126) && size != 0))
        {
            ptr[size++] = ch;
        }
        else if((ch == '\"' && size == 0) || ((ptr[0] == '\"') && (ch >= 32 && ch <= 126) && size != 0))
        {
            if((ptr[0] == '\"' && ch == '\"' && ptr[size - 1] != '\\') && size != 0)
            {
                ptr[size++] = ch;
                ptr[size] = '\0';
                lexical(ptr, size, err, &symbols);
                size = 0;
            }
            else
            {
                ptr[size++] = ch;
            }
        }
        else if(IS_VALID_TOKEN(ch))
        {
            next = 0;
            if(ch == '.' && ((ptr[0] >= '0' && ptr[0] <= '9') || ((next = fgetc(fptr)) >= '0' && next <= '9')))
            {
                ptr[size++] = ch;
            }
            else if(ch != '.')
            {
                ptr[size++] = ch;
            }
            else
            {
                ptr[size] = '\0';
                lexical(ptr, size, err, &symbols);
                size = 0;
            }
            if(next != 0)
            {
                fseek(fptr, -1, SEEK_CUR);
            }
        }
        else if(size != 0)
        {
            if(ch == '\"')
            {
                fseek(fptr, -1, SEEK_CUR);
            }
            ptr[size] = '\0';
            lexical(ptr, size, err, &symbols);
            size = 0;
        }
        if(size == 0)
        {
            operators(fptr, ch, err, &symbols);
        }
    }
    printf("\n");

    //Function for printing errors
    print_errors(err, &symbols, argv[1]);

    //Deallocating Dynamic memory and closing the file
    free(ptr);
    fclose(fptr);
    free(err);
    return 0;
}