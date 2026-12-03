/* ENCODING: KOI8-R */
#include <stdio.h>
#include "stringfunc.h"
int main(int argc, char *argv[]){
    
    if(argc == 1){
        fputs("Ошибка, неверное значение\n", stderr);
        return ERR_ARGS;
    }

    else if(argc > 2){
        fputs("Ошибка, неверное значение\n", stderr);
        return ERR_ARGS;
    }

    if(sravnenie_dvuh_strok(argv[1], "1") == 0){
        return f1();
    }

    else if(sravnenie_dvuh_strok(argv[1], "2/8") == 0){
        return f2();
    }

    else if(sravnenie_dvuh_strok(argv[1], "3/10") == 0){
        return f3();
    }
    
    else if(sravnenie_dvuh_strok(argv[1], "4/6") == 0){
        return f4();
    }
    else{
        fputs("Ошибка: неизвестный маршрут\n", stderr);
        return ERR_ROUTE;
    }

}