#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "lex_functions.h"

//Function to check whether the token is Keyword, integer, character, string literal,float or identifier.
void lexical(char *ptr, int size, error * err, lexMembers * symbols)
{
    int i, k, ret, count = 0;
    static char keywords[33][20] = {"auto", "break", "case", "char", "const", "continue", 
                            "default", "do", "double", "else", "enum", "extern", 
                            "float", "for", "goto", "if", "int", "long", 
                            "register", "return", "short", "signed", "sizeof", 
                            "static", "struct", "switch", "typedef", "union", 
                            "unsigned", "void", "volatile", "while"
                            };
    //Conditions for validating character constants
    if(ptr[0] == '\'')
    {
        if(ptr[1] != '\\' && ptr[1] >= 32 && ptr[1] <= 126)
        {
            if(ptr[2] == '\'')
            {
                printf("%-25s: %s\n", "Character constant ",ptr);
                return;
            }
            else
            {
                err[symbols->lc].line = symbols->line_count;
                sprintf(err[symbols->lc++].error_msg, "%s", "error : Missing Terminating \' Character");
                return;
            }
        }
        else if (ptr[1] == '\\')
        {
            if(IS_VALID_ESCAPE(ptr[2]))
            {
                if(ptr[3] == '\'')
                {
                    printf("%-25s: %s\n", "Character constant ",ptr);
                    return;
                }
                else
                {
                    err[symbols->lc].line = symbols->line_count;
                    sprintf(err[symbols->lc++].error_msg, "%s", "error : Missing Terminating \' Character");
                    return;
                }
            }
            else
            {
                err[symbols->lc].line = symbols->line_count;
                sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Character");
                return;
            }
        }
        else
        {
            err[symbols->lc].line = symbols->line_count;
            sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Character");
            return;
        }
    }

    //Conditions for validating string literals
    else if (ptr[0] == '\"')
    {
        if(ptr[size - 1] == '\"')
        {
            printf("%-25s: %s\n", "String Literal ",ptr);
            return;
        }
        else
        {
            err[symbols->lc].line = symbols->line_count;
            sprintf(err[symbols->lc++].error_msg, "%s", "error : Missing Terminating \" Character");
            return;
        }
    }
    else
    {
        //For validating different types of integer constants like Hexadecimal, Binary, Octal, Decimal.
        k = 0;
        if(ptr[0] == '0' && (ptr[1] == 'x' || ptr[1] == 'X'))
        {
            for(k = 2; ptr[k] != '\0'; k++)
            {
                if(IS_INVALID_HEXA(ptr[k]))
                {
                    err[symbols->lc].line = symbols->line_count;
                    sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Hexadecimal Number");
                    return;
                }
            }
        }

        //For Binary values
        else if(ptr[0] == '0' && ptr[1] == 'b' )
        {
            for(k = 2; ptr[k] != '\0'; k++)
            {
                if(!(ptr[k] == '0' || ptr[k] == '1'))
                {
                    err[symbols->lc].line = symbols->line_count;
                    sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Binary Number");
                    return;
                }
            }
        }

        //For Octal values
        else if(ptr[0] == '0')
        {
            for(k = 1; ptr[k] != '\0'; k++)
            {
                if(!(ptr[k] >= '0' && ptr[k] <= '7'))
                {
                    err[symbols->lc].line = symbols->line_count;
                    sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Octal Number");
                    return;
                }
            }
        }

        //For Decimal values
        else if(ptr[0] >= '1' && ptr[0] <= '9')
        {
            for(k = 0; ptr[k] != '\0'; k++)
            {
                if(!(ptr[k] >= '0' && ptr[k] <= '9'))
                {
                    if(ptr[k] >= 'a' && ptr[k] <= 'z' || ptr[k] >= 'A' && ptr[k] <= 'Z')
                    {
                        break;
                    }
                    else if(ptr[k] != '.')
                    {
                        err[symbols->lc].line = symbols->line_count;
                        sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Decimal Number ");
                        break;
                    }
                    else
                    {
                        break;
                    }
                }
            }
        }
        if(k != 0 && ptr[k] == '\0')
        {
            printf("%-25s: %s\n", "Integer Constant ",ptr);
            return;
        }

        //Validating Floating point values
        else if((ptr[0] >= '0' && ptr[0] <= '9') || ptr[0] == '.')
        {
            for(i = 0; ptr[i] != '\0'; i++)
            {
                if(IS_VALID_FLOAT(ptr[i]))
                {
                    if(ptr[i] == '.')
                    {
                        count++;
                    }
                    if(((ptr[i] == 'f' || ptr[i] == 'F' || ptr[i] == 'l' || ptr[i] == 'L') && i != (size - 1)) || count > 1)
                    {
                        err[symbols->lc].line = symbols->line_count;
                        sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Float Value ");
                        return;
                    }
                }
                else
                {
                    break;
                }
            }
            if(ptr[i] == '\0')
            {
                printf("%-25s: %s\n", "Floating Constant ",ptr);
                return;
            }
        }
    }
    
    //Checking for Keywords
    for(i = 0; i < 32; i++)
    {
        ret = strcmp(keywords[i], ptr);
        if(!(ret))
        {
            printf("%-25s: %s\n", "Keyword ",ptr);
            return;
        }
    }

    //Validating Correct Identifier name.
    for(i = 0; i < size; i++)
    {
        if(IS_INVALID_IDE_ZEROTH(ptr[0]))
        {
            err[symbols->lc].line = symbols->line_count;
            sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Identifier Name");
            break;
        }
        else if(IS_INVALID_IDE_ITH(ptr[i]))
        {
            err[symbols->lc].line = symbols->line_count;
            sprintf(err[symbols->lc++].error_msg, "%s", "error : Invalid Identifier Name");
            break;
        }
    }
    if(i == size)
    {
        printf("%-25s: %s\n", "Identifier ",ptr);
    }
}

//Functions to validate operators
void operators(FILE *fptr, char ch, error *err, lexMembers * symbols)
{
    char next;
    switch(ch)
    {
        case '+' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '+' :printf("%-25s: %c%c\n", "Increment Operator ", ch, next); break;
                case '=' :printf("%-25s: %c%c\n", "Add and Assign Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Arithmetic operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '-' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '>' :printf("%-25s: %c%c\n", "Pointer Access Operator ", ch, next); break;
                case '-' :printf("%-25s: %c%c\n", "Decrement Operator ", ch, next); break;
                case '=' :printf("%-25s: %c%c\n", "Subtract and Assign Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Arithmetic operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '*' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '=' :printf("%-25s: %c%c\n", "Multiply and Assign Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Arithmetic operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '/' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '=' :printf("%-25s: %c%c\n", "Devide and Assign Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Arithmetic operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '%' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '=' :printf("%-25s: %c%c\n", "Modulus and Assign Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Arithmetic operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '>' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '>' :printf("%-25s: %c%c\n", "Bitwise Operator ", ch, next); break;
                case '=' :printf("%-25s: %c%c\n", "Relational Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Relational Operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '<' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '<' :printf("%-25s: %c%c\n", "Bitwise Operator ", ch, next); break;
                case '=' :printf("%-25s: %c%c\n", "Relational Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Relational Operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '=' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '=' :printf("%-25s: %c%c\n", "Relational Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Assignment operator ", ch);fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '!' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '=' :printf("%-25s: %c%c\n", "Relational Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Relational Operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '&' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '&' :printf("%-25s: %c%c\n", "Logical Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Bitwise operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '|' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case '|' :printf("%-25s: %c%c\n", "Logical Operator ", ch, next); break;
                default : printf("%-25s: %c\n", "Bitwise operator ", ch); fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '?' :
        {
            next = fgetc(fptr);
            switch(next)
            {
                case ':' :printf("%-25s: %c%c\n", "Ternary Operator ", ch, next); break;
                default : fseek(fptr, -1, SEEK_CUR);
            }
            break;
        }
        case '^' : case '~' : printf("%-25s: %c\n", "Bitwise operator ", ch); break;
        case '.' : printf("%-25s: %c\n", "Dot operator ", ch); break;
        case ',' : printf("%-25s: %c\n", "Comma operator ", ch); break;
        
        case '(' : case ')' : case '{' : case '}' : case '[' : case ']' : case ';' : case ':' :
        {
            switch(ch)
            {
                case '{' : symbols->curely_b++; break;
                case '}' : symbols->curely_b--; break;
                case '(' : symbols->para_b++; symbols->para_err++;break;
                case ')' : symbols->para_b--; symbols->para_err--;break;
                case '[' : symbols->square_b++; symbols->square_err++;break;
                case ']' :symbols->square_b--; symbols->square_err--;
            }
            printf("%-25s: %c\n", "Symbol ",ch);
            break;
        }
    }
}

//Function for printing the errors
void print_errors(error * err, lexMembers * symbols, char* str)
{
    printf("\n");
    for(int i = 0; i < symbols->lc; i++)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_WHITE"%d : "RESET BOLD_RED"%s\n"RESET, err[i].line, err[i].error_msg);
    }

    if(symbols->curely_b < 0)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_RED"error : Unwanted Curely brace!\n"RESET);
    }
    else if(symbols->curely_b > 0)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_RED"error : Curely brace Not closed!\n"RESET);
    }
    if(symbols->para_b < 0)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_RED"error : Unwanted paranthesis brace!\n"RESET);
    }
    else if(symbols->para_b > 0)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_RED"error : paranthesis Not closed!\n"RESET);
    }
    if(symbols->square_b < 0)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_RED"error : Unwanted square brackets brace!\n"RESET);
    }
    else if(symbols->square_b > 0)
    {
        printf(BOLD_WHITE"%s : "RESET, str);
        printf(BOLD_RED"error : square brackets Not closed!\n"RESET);
    }
}

//Function to skip the comments and preprocessor lines.
int comment_skip(char ch, FILE *fptr, lexMembers *symbols, error *err, char *str)
{
    char next;
    if(ch == '#')
    {
        while((ch = fgetc(fptr)) != '\n' && ch != EOF);
        if(ch == '\n')
        {
            symbols->line_count++;
            return 2;
        }
    }
    else if(ch == '/')
    {
        next = fgetc(fptr);
        if(next == ch)
        {
            while((ch = fgetc(fptr)) != '\n' && ch != EOF);
            if(ch == '\n')
            {
                if(symbols->para_err > 0 || symbols->square_err > 0)
                {
                    err[symbols->lc].line = symbols->line_count;
                    sprintf(err[symbols->lc++].error_msg, "%s", "error : [ or ( Braces Opened but Braces Not closed!");
                }
                if(symbols->para_err < 0 || symbols->square_err < 0)
                {
                    err[symbols->lc].line = symbols->line_count;
                    sprintf(err[symbols->lc++].error_msg, "%s", "error : ] or ) Braces closed without opening!");
                }
                symbols->para_err = symbols->square_err = 0;
                symbols->line_count++;
                return 2;
            }   
        }
        else if(next == '*')
        {
            next = 0;
            while((ch = fgetc(fptr)) != EOF)
            {
                if(ch == '\n')
                {
                    symbols->line_count++;
                }
                if(ch == '*' && ((next = fgetc(fptr)) == '/'))
                {
                    break;
                }
                else if(next == '*')
                {
                    fseek(fptr, -1, SEEK_CUR);
                }
            }
            if(next == '/')
            {
                return 2;
            }
            else
            {
                print_errors(err, symbols, str);
                printf(BOLD_WHITE"%s :"RESET BOLD_RED"error : Unterminated Comment Block!\n" RESET, str);
                return 1;
            }
        }
        else
        {
            fseek(fptr, -1, SEEK_CUR);
        }
    }
    return 0;
}