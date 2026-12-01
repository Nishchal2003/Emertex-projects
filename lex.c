#include "lex.h"
#include <ctype.h>
#include <string.h>

#define MAX 256

const char *keywords[] = {
    "auto", "break", "case", "char", "const",
    "continue", "default", "do", "double", "else",
    "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return",
    "short", "signed", "sizeof", "static", "struct",
    "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while"
};

int is_keyword(char *word)
{
    int size = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < size; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

int is_operator(char ch)
{
    return strchr("+-*/%=<>!&|^~", ch) != NULL;
}

int is_special(char ch)
{
    return strchr("(){}[];,.:#", ch) != NULL;
}

void analyze(FILE *fp)
{
    char ch, next;
    char buffer[MAX];
    int i;

    while ((ch = fgetc(fp)) != EOF)
    {
        /* Ignore whitespace */
        if (isspace(ch))
            continue;

        /* Skip comments */
        if (ch == '/')
        {
            next = fgetc(fp);

            if (next == '/')
            {
                while ((ch = fgetc(fp)) != EOF && ch != '\n');
                continue;
            }

            if (next == '*')
            {
                while ((ch = fgetc(fp)) != EOF)
                {
                    if (ch == '*')
                    {
                        next = fgetc(fp);
                        if (next == '/')
                            break;
                        if (next != EOF)
                            ungetc(next, fp);
                    }
                }
                continue;
            }

            if (next != EOF)
                ungetc(next, fp);

            printf("Operator : /\n");
            continue;
        }

        /* Identify identifiers and keywords */
        if (isalpha(ch) || ch == '_')
        {
            i = 0;
            buffer[i++] = ch;

            while ((ch = fgetc(fp)) != EOF &&
                   (isalnum(ch) || ch == '_'))
            {
                if (i < MAX - 1)
                    buffer[i++] = ch;
            }

            buffer[i] = '\0';

            if (ch != EOF)
                ungetc(ch, fp);

            if (is_keyword(buffer))
                printf("Keyword : %s\n", buffer);
            else
                printf("Identifier : %s\n", buffer);

            continue;
        }

        /* Identify numbers */
        if (isdigit(ch))
        {
            i = 0;
            buffer[i++] = ch;

            while ((ch = fgetc(fp)) != EOF &&
                   (isdigit(ch) || ch == '.'))
            {
                if (i < MAX - 1)
                    buffer[i++] = ch;
            }

            buffer[i] = '\0';

            if (ch != EOF)
                ungetc(ch, fp);

            printf("Constant : %s\n", buffer);
            continue;
        }

        /* Identify strings */
        if (ch == '"')
        {
            i = 0;

            while ((ch = fgetc(fp)) != EOF && ch != '"')
            {
                if (ch == '\\')
                {
                    if (i < MAX - 1)
                        buffer[i++] = ch;

                    ch = fgetc(fp);
                    if (ch == EOF)
                        break;
                }

                if (i < MAX - 1)
                    buffer[i++] = ch;
            }

            buffer[i] = '\0';
            printf("String : \"%s\"\n", buffer);
            continue;
        }

        /* Identify character constants */
        if (ch == '\'')
        {
            char c = fgetc(fp);
            next = fgetc(fp);

            if (next == '\'')
                printf("Character : '%c'\n", c);
            else
                printf("Invalid character constant\n");

            continue;
        }

        /* Identify operators */
        if (is_operator(ch))
        {
            next = fgetc(fp);

            if (next != EOF &&
                ((ch == '+' && next == '+') ||
                 (ch == '-' && next == '-') ||
                 (ch == '=' && next == '=') ||
                 (ch == '!' && next == '=') ||
                 (ch == '<' && (next == '=' || next == '<')) ||
                 (ch == '>' && (next == '=' || next == '>')) ||
                 (ch == '&' && next == '&') ||
                 (ch == '|' && next == '|') ||
                 (ch == '+' && next == '=') ||
                 (ch == '-' && next == '=') ||
                 (ch == '*' && next == '=') ||
                 (ch == '%' && next == '=')))
            {
                printf("Operator : %c%c\n", ch, next);
            }
            else
            {
                if (next != EOF)
                    ungetc(next, fp);

                printf("Operator : %c\n", ch);
            }

            continue;
        }

        /* Identify special symbols */
        if (is_special(ch))
        {
            printf("Special Symbol : %c\n", ch);
            continue;
        }

        printf("Unknown character : %c\n", ch);
    }
}