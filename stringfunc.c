#include <stdio.h>
#include "stringfunc.h"

int sravnenie_dvuh_strok(const char *s1, const char *s2){
    int i = 0;
    while (s1[i] != '\0' && s1[i] == s2[i]){
        i++;
    }
    return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

static void kopirovanie_stroki(char *dest, const char *src){
    int i = 0;
    while (src[i] != '\0'){
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

static int eto_bukva(int ch){
    if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')){
        return 1;
    }
    if ((ch >= 192 && ch <= 255) || ch == 163 || ch == 179){
        return 1;
    }
    return 0;
}

static int eto_cifra(int ch){
    return (ch >= '0' && ch <= '9');
}

/* Задача блока 1 посчитать сколько раз встречается 
   каждый символ во входном тексте. Порядок вывода: по возрастанию кода символа */
int f1(void){
    int chet[256] = {0};
    int ch, i;

    while ((ch = getchar()) != EOF){
        chet[ch]++;
    }

    for (i = 0; i < 256; i++){
        if (chet[i] > 0){
            if (i == '\n'){
                printf("\\n\t%d\n", chet[i]);
            } else if (i == '\t'){
                printf("\\t\t%d\n", chet[i]);
            } else if (i == '\r'){
                printf("\\r\t%d\n", chet[i]);
            } else {
                printf("%c\t%d\n", i, chet[i]);
            }
        }
    }

    return OK;
}

/* Задача блока 2 проверка заканчивается ли каждая
   непустая строка точкой, в случае отсутствия добавить ее */
int f2(void){
    int ch;
    int last = 0;
    char spaces[1024];
    int sp_len = 0;
    int dobavleno = 0;
    int i;

    while ((ch = getchar()) != EOF){
        if (ch == '\n'){
            if (last != 0 && last != '.'){
                putchar('.');
                dobavleno++;
            }
            for (i = 0; i < sp_len; i++){
                putchar(spaces[i]);
            }
            putchar('\n');
            last = 0;
            sp_len = 0;
        } else if (ch == ' ' || ch == '\t' || ch == '\r'){
            if (last == 0){
                putchar(ch);
            } else if (sp_len < 1024){
                spaces[sp_len++] = (char)ch;
            }
        } else {
            for (i = 0; i < sp_len; i++){
                putchar(spaces[i]);
            }
            sp_len = 0;
            putchar(ch);
            last = ch;
        }
    }

    if (last != 0){
        if (last != '.'){
            putchar('.');
            dobavleno++;
        }
        for (i = 0; i < sp_len; i++){
            putchar(spaces[i]);
        }
        putchar('\n');
    }

    printf("%d\n", dobavleno);
    return OK;
}

/* Задача блока 3 заменить в каждом базовом
   слове повторяющиеся буквы на дефис */
int f3(void){
    char vstrechennye[256];
    int count = 0;
    int ch, i, nayden;

    vstrechennye[0] = '\0';

    while ((ch = getchar()) != EOF){
        if (eto_bukva(ch)){
            nayden = 0;
            for (i = 0; i < count; i++){
                if ((unsigned char)vstrechennye[i] == ch){
                    nayden = 1;
                    break;
                }
            }
            if (nayden){
                putchar('-');
            } else {
                if (count < 255){
                    vstrechennye[count] = (char)ch;
                    count++;
                    vstrechennye[count] = '\0';
                }
                putchar(ch);
            }
        } else if (eto_cifra(ch)){
            putchar(ch);
        } else {
            char pusto[1] = {'\0'};
            kopirovanie_stroki(vstrechennye, pusto);
            count = 0;
            putchar(ch);
        }
    }
    return OK;
}

/* Задача блока 4 заменить буквы на двоичное представление (побайтово делением на степени 2) */
int f4(void){
    int ch, mask;

    while ((ch = getchar()) != EOF){
        if (eto_bukva(ch)){
            mask = 128;
            while (mask > 0){
                if ((ch / mask) % 2 == 1){
                    putchar('1');
                } else {
                    putchar('0');
                }
                mask = mask / 2;
            }
        } else {
            putchar(ch);
        }
    }

    return OK;
}
