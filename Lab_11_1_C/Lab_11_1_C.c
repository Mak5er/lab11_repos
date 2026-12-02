/* Lab_11_1_C.c
 * Reva Maksym, RI-13, Variant 23
 * Lab 11.1 (C version): Character search using FILE*, fopen, fgetc, fgets, fclose
 */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void FlushInputLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int ReadInt(const char *prompt, int minVal, int maxVal)
{
    char buf[128];
    while (1)
    {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin))
            return minVal;

        if (!strchr(buf, '\n'))
            FlushInputLine();

        const char *start = buf;
        while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n')
            start++;

        if (*start != '\0')
        {
            char *end = NULL;
            errno = 0;
            long val = strtol(start, &end, 10);
            while (end && (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n'))
                end++;
            if (errno == 0 && end && *end == '\0' && val >= minVal && val <= maxVal)
                return (int)val;
        }
        printf("Error! Enter integer [%d..%d].\n", minVal, maxVal);
    }
}

int ReadLine(const char *prompt, char *out, int outSize)
{
    char buf[512];
    while (1)
    {
        printf("%s", prompt);
        if (!fgets(buf, sizeof(buf), stdin))
        {
            if (outSize > 0)
                out[0] = '\0';
            return 0;
        }

        if (!strchr(buf, '\n'))
            FlushInputLine();

        size_t len = strlen(buf);
        size_t start = 0;
        while (start < len && (buf[start] == ' ' || buf[start] == '\t' || buf[start] == '\r' || buf[start] == '\n'))
            start++;
        while (len > start && (buf[len - 1] == ' ' || buf[len - 1] == '\t' || buf[len - 1] == '\r' || buf[len - 1] == '\n'))
            len--;

        if (len > start)
        {
            size_t copyLen = len - start;
            if ((int)copyLen >= outSize)
                copyLen = (size_t)(outSize - 1);
            memcpy(out, buf + start, copyLen);
            out[copyLen] = '\0';
            return 1;
        }
        printf("Error! String cannot be empty.\n");
    }
}

int AutoCreateFile(const char *filename)
{
    FILE *fout = fopen(filename, "w");
    if (!fout)
        return 0;

    const char *linesWithCommas[] = {
        "Pershyi riadok, de ye odna koma",
        "Tut, napryklad, ye vzhe dvi komy v teksti",
        "Student, yakyi vchyt C, pyshe kod shvydko, ale uvazhno",
        "Lvivska politekhnika, korpus 5, audytoriia 302",
        "Algorytmizatsiia, struktury danykh, faily ta testy"
    };
    const char *fillerLines[] = {
        "Zvychainyi riadok bez rozdilovykh znakiv",
        "Druhyi tekstovyi riadok dlia perevirky pozitsii",
        "Potochna obrobka failu bez zavantazhennia u masyv"
    };

    int nCom = (int)(sizeof(linesWithCommas) / sizeof(linesWithCommas[0]));
    int nFil = (int)(sizeof(fillerLines) / sizeof(fillerLines[0]));

    int totalLines = 4 + rand() % 3;
    int commaLine1 = rand() % totalLines;
    int commaLine2 = (commaLine1 + 1 + rand() % (totalLines - 1)) % totalLines;

    /* Гарантуємо щонайменше 3 коми у згенерованому файлі */
    for (int i = 0; i < totalLines; i++)
    {
        if (i == commaLine1 || i == commaLine2)
            fprintf(fout, "%s\n", linesWithCommas[1 + rand() % (nCom - 1)]);
        else if (rand() % 2 == 0)
            fprintf(fout, "%s\n", linesWithCommas[rand() % nCom]);
        else
            fprintf(fout, "%s\n", fillerLines[rand() % nFil]);
    }

    fclose(fout);
    return 1;
}

int CreateFileManual(const char *filename)
{
    FILE *fout = fopen(filename, "w");
    if (!fout)
        return 0;

    int count = ReadInt("Skilky riadkiv zapysaty u fail (1..20): ", 1, 20);
    char line[512];
    for (int i = 0; i < count; i++)
    {
        printf("  Riadok #%d: ", i + 1);
        if (!fgets(line, sizeof(line), stdin))
            line[0] = '\0';
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            line[--len] = '\0';
        fprintf(fout, "%s\n", line);
    }

    fclose(fout);
    return 1;
}

int PrintFile(const char *filename)
{
    FILE *fin = fopen(filename, "r");
    if (!fin)
        return 0;

    printf("Vmist failu \"%s\":\n", filename);
    printf("----------------------------------------\n");

    int ch;
    int lineNum = 0;
    int atLineStart = 1;
    while ((ch = fgetc(fin)) != EOF)
    {
        if (ch == '\r')
            continue;
        if (atLineStart)
        {
            lineNum++;
            printf("  %d: ", lineNum);
            atLineStart = 0;
        }
        putchar(ch);
        if (ch == '\n')
            atLineStart = 1;
    }
    if (!atLineStart)
        putchar('\n');
    if (lineNum == 0)
        printf("  (fail porozhnii)\n");

    printf("----------------------------------------\n");
    fclose(fin);
    return 1;
}

/* Потоково знаходить 1-based рядок *lineNum та позицію *posNum 3-ї коми */
int FindThirdComma(const char *filename, int *lineNum, int *posNum)
{
    *lineNum = -1;
    *posNum = -1;

    FILE *fin = fopen(filename, "r");
    if (!fin)
        return 0;

    int ch;
    int currentLine = 1;
    int currentPos = 0;
    int commaCount = 0;

    while ((ch = fgetc(fin)) != EOF)
    {
        if (ch == '\r')
            continue;
        if (ch == '\n')
        {
            currentLine++;
            currentPos = 0;
            continue;
        }
        currentPos++;
        if (ch == ',')
        {
            commaCount++;
            if (commaCount == 3)
            {
                *lineNum = currentLine;
                *posNum = currentPos;
                fclose(fin);
                return 1;
            }
        }
    }

    fclose(fin);
    return 0;
}

int main(void)
{
    srand((unsigned)time(NULL));

    printf("Vyberit rezhym roboty z failom t (mova C):\n");
    printf("  [1] - avtogeneruvaty fail i znaity 3-tiu komu\n");
    printf("  [2] - stvoryty fail vruchnu i znaity 3-tiu komu\n");
    printf("  [3] - vidkryty isnuiuchyi fail (vvesty imia failu)\n");

    int mode = ReadInt("Vvedit znachennia (1..3): ", 1, 3);
    char filename[256] = "t.txt";

    if (mode == 3)
    {
        ReadLine("Vvedit imia failu (napryklad t.txt): ", filename, sizeof(filename));
    }
    else if (mode == 1)
    {
        ReadLine("Imia failu dlia avtogeneratsii (napr. t.txt): ", filename, sizeof(filename));
        if (!AutoCreateFile(filename))
        {
            printf("Pomylka stvorennia failu \"%s\".\n", filename);
            return 1;
        }
    }
    else
    {
        ReadLine("Imia novoho failu (napr. t.txt): ", filename, sizeof(filename));
        if (!CreateFileManual(filename))
        {
            printf("Pomylka stvorennia failu \"%s\".\n", filename);
            return 1;
        }
    }

    printf("\n");
    if (!PrintFile(filename))
    {
        printf("Pomylka vidkryttia failu \"%s\".\n", filename);
        return 1;
    }

    int row = -1;
    int col = -1;
    if (FindThirdComma(filename, &row, &col))
    {
        printf("Tretia koma s(i, j) znaiidena:\n");
        printf("  i (nomer riadka) = %d\n", row);
        printf("  j (pozytsiia)    = %d\n", col);
    }
    else
    {
        printf("U faili menshe trokh kom abo fail ne vdalosia prochytaty.\n");
    }

    return 0;
}
