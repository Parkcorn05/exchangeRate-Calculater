#include <stdio.h>
#include <conio.h>

typedef struct Exchange{
    double holding;
    double exchangeRate;
} exchange;

void getData(exchange* resource, int i);
void delete(exchange* resource, int i);
exchange calculate(exchange* resource);

int main(void) {
do{
    exchange resource[100];
    exchange result;
    char inp;
    int i = 0;

    puts("A : 추가 | D : 삭제 | C : 계산 | R : 다시 | ENTER : 넘기기 | ESC : 끝내기\n\n");
    puts("통화 보유량 : ");
    scanf("%f", &resource[i].holding);
    puts("내 환율 : ");
    scanf("%f", &resource[i].exchangeRate);
    puts("\n");

    getData(&resource, ++i);

    while(1) {
        inp = _getch(stdin);
        switch(inp) {
            case 'C':
            case 'c':
                result = calculate(&resource);
                printf("총 통화 보유량 : %f\n", result.holding);
                printf("최종 환율 : \f\n", result.exchangeRate);
                puts("아무키나 누르면 다시 시작");
                getc(stdin);
            case 'R':
            case 'r':
                continue;
                break;
            case 'A':
            case 'a':
                getData(&resource, ++i);
                break;
            case 'D':
            case 'd':
                delete(&resource, i--);
                printf("%d 번째 데이터는 삭제되었습니다.\n", i+1);
                break;
            case 27:
                return 0;
        }
    } 
} while(1);
}

void getData(exchange* resource, int i) {
    printf("%d번째 데이터\n", i);
    puts("환전량 : ");
    scanf("%f", resource[i].holding);
    puts("환율 : ");
    scanf("%f", resource[i].exchangeRate);
    puts("\n");
}

void delete(exchange* resource, int i) {
    resource[i].holding = '\0';
    resource[i].exchangeRate = '\0';
}

exchange calculate(exchange* resource) {
    int i = 0;
    exchange result;
    
    result.holding = 0;
    result.exchangeRate = 0;

    while(resource[i].holding != '\0' || resource[i].exchangeRate != '\0'){
        result.holding += resource[i].holding;
        result.exchangeRate += resource[i].holding * resource[i].exchangeRate;
    }
    result.exchangeRate /= result.holding;

    return result;
}