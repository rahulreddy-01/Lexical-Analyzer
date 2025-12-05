//Header file to store macro's and structures defination and function prototypes

#ifndef LEX_FUNCTIONS_H
#define LEX_FUNCTIONS_H

//Macro's for verifying the tokens and for readability
#define IS_VALID_ESCAPE(c) (c == 'a' || c == 'b' || c == 't' || c == 'n' || c == 'v' || c == 'f' || c == 'r' || c == '0' || c == '\\' || c == '\'' || c == '\"')

#define IS_VALID_FLOAT(c) ((ptr[i] >= '0' && ptr[i] <= '9') || ptr[i] == '.' || ptr[i] == 'f' || ptr[i] == 'F' || ptr[i] == 'l' || ptr[i] == 'L')

#define IS_INVALID_HEXA(c) (!((ptr[k] >= '0' && ptr[k] <= '9') || (ptr[k] >= 'A' && ptr[k] <= 'F') || (ptr[k] >= 'a' && ptr[k] <= 'f')))

#define IS_VALID_TOKEN(C) ((ch >= 'a' && ch <= 'z' || ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '.' || ch == '_' || ch == '@' || ch == '$')

#define IS_INVALID_IDE_ZEROTH(c) (!(ptr[0] >= 'a' && ptr[0] <= 'z' || ptr[0] >= 'A' && ptr[0] <= 'Z' || ptr[0] == '_'))

#define IS_INVALID_IDE_ITH(c) (!(ptr[i] >= 'a' && ptr[i] <= 'z' || ptr[i] >= 'A' && ptr[i] <= 'Z' || ptr[i] >= '0' && ptr[i] <= '9' || ptr[i] == '_'))

//Macro's used to print terminal output in coloured manner
#define BOLD_RED    "\033[1;31m"
#define RED    "\033[;31m"
#define YELLOW  "\033[0;33m"
#define BOLD_YELLOW  "\033[1;33m"
#define BOLD_WHITE  "\033[1;37m"
#define RESET  "\033[0m"

//error structure defination used to strore the errors accured to print at last
typedef struct 
{
    int line;
    char error_msg[100];
} error;

//Structure defination of lexMembers those are used to maintain some flags
typedef struct
{
    int line_count;
    int para_b;
    int square_b;
    int curely_b;
    int lc;
    char square_err;
    char para_err;
    
} lexMembers;

//All used function prototypes
void operators(FILE *fptr, char ch, error *, lexMembers *);
void lexical(char *ptr, int size, error *, lexMembers *);
void print_errors(error *, lexMembers *, char* str);
int comment_skip(char ch, FILE *fptr, lexMembers *symbols, error *err, char *str);


#endif