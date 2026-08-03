#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <windows.h>

typedef struct Exchange{
    double holding;
    double exchangeRate;
} exchange;

void getData(exchange* resource, int i);
void delete(exchange* resource, int i);
exchange calculate(exchange* resource, int I);

int main(void) {
    exchange resource[100];
    exchange result;
    char inp;
    int i;
INIT :
    i = 0;
    memset(resource, 0, sizeof(resource));

    puts("A : 추가 | D : 삭제 | C : 계산 | R : 다시 | ENTER : 넘기기 | ESC : 끝내기\n");
    printf("통화 보유량 : ");
    scanf("%lf", &resource[i].holding);
    printf("내 환율 : ");
    scanf("%lf", &resource[i].exchangeRate);
    puts("");

    getData(resource, ++i);

    while(1) {
        fflush(stdin);
        inp = _getch();
        switch(inp) {
            case 'C':
            case 'c':
                result = calculate(resource, i);
                printf("총 통화 보유량 : %f\n", result.holding);
                printf("최종 환율 : %f\n", result.exchangeRate);
                puts("아무키나 누르면 다시 시작");
                _getch();
            case 'R':
            case 'r':
                system("cls");
                goto INIT;
                break;
            case 'A':
            case 'a':
                getData(resource, ++i);
                break;
            case 'D':
            case 'd':
                delete(resource, i--);
                printf("%d 번째 데이터는 삭제되었습니다.\n", i+1);
                break;
            case 27:
                return 0;
        }
    } 
}

void getData(exchange* resource, int i) {
    printf("%d번째 데이터\n", i);
    printf("환전량 : ");
    scanf("%lf", &resource[i].holding);
    printf("환율 : ");
    scanf("%lf", &resource[i].exchangeRate);
    puts("");
}

void delete(exchange* resource, int i) {
    resource[i].holding = '\0';
    resource[i].exchangeRate = '\0';
}

exchange calculate(exchange* resource, int I) {
    int i = 0;
    exchange result;
    
    result.holding = 0;
    result.exchangeRate = 0;

    while(i <= I){
        result.holding += resource[i].holding;
        result.exchangeRate += resource[i].holding * resource[i].exchangeRate;
        i++;
    }
    result.exchangeRate /= result.holding;

    return result;
}