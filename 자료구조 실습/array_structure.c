/*#define _CRT_SECURE_NO_WARNINGS

//아이스크림 진열대 칸 수
#define ROW 2
#define COL 3
//컵 사이즈
#define MAX_CUP_SIZE 5

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>


//아이스크림 구조체 (2_array_structure)
typedef struct icecream {
	int number; //아이스크림 번호
	char name[15]; //아이스크림 이름
	int stock; //아이스크림 재고
}Icecream;

// icecreamtable
Icecream*** icecream_tb;
int reverse;

//아이스크림 진열대 동적 할당
Icecream*** create_icecream_tb(int row, int col)
{
    int i;
    Icecream*** table;
    table = (Icecream***)malloc(sizeof(Icecream**) * row);

    for (i = 0; i < row; i++)
    {
        table[i] = (Icecream**)malloc(sizeof(Icecream*) * col);
    }
    return table;
}

//아이스크림 구조체 동적 할당하기
Icecream* create_icecream() {
    Icecream* ice = NULL; //아이스크림 구조체 포인터 선언
    ice = (Icecream*)malloc(sizeof(Icecream)); //아이스크림 구조체 동적 할당
    memset(ice, 0, sizeof(Icecream)); //구조체 초기화
}

//아이스크림 진열대 생성 함수
void table_init()
{
    int i, j;
	int ice_num = 0;
    icecream_tb = create_icecream_tb(ROW, COL);
    reverse = 0;
	srand(time(NULL)); //랜덤 시드 설정
    for (i = 0; i < ROW; i++)
    {
        for (j = 0; j < COL; j++)
        {
			Icecream* ice = create_icecream(); //아이스크림 구조체 생성
            char name[15];
			ice->number = ice_num++; //아이스크림 번호 설정
			ice->stock = rand() % 5; //아이스크림 재고 랜덤 설정
            printf("Enter the icecream name: ");
			scanf("%s", name); //아이스크림 이름 입력
			strcpy(ice->name, name); //아이스크림 이름 복사
			icecream_tb[i][j] = ice; //아이스크림 진열대에 아이스크림 구조체 포인터 저장
        }
    }
}

//아이스크림 진열대 출력 함수
void table_print() {
    int i, j;

	for (int i = 0; i < ROW; i++) 
    {
        for(int j = 0; j < COL; j++) 
        {
            printf("[%d: %15s(%d)] ", icecream_tb[i][j]->number, icecream_tb[i][j]->name, icecream_tb[i][j]->stock);
        }
        printf("\n");
    }
}

void transposed_icecream_tb() 
{
    int row = ROW;
    int col = COL;
    int i, j;
    
    if (reverse == 1)
    {
        row = COL;
        col = ROW;
    }
    Icecream*** table = create_icecream_tb(row, col);
    for (i = 0; i < row; i++)
    {
        for (j = 0; j < col; j++)
        {
            table[j][i] = icecream_tb[i][j];
        }
    }
    free(icecream_tb);
    icecream_tb = table;

    for (i = 0; i < col; i++)
    {
        for (j = 0; j < row; j++)
        {
            printf("[%d: %15s] ", icecream_tb[i][j]->number, icecream_tb[i][j]->name);
            printf("\n");
        }
    }
    reverse = (reverse + 1) % 2;
}

/*아이스크림 종류 설정 (1_array_structure)
void table_init() {
    icecream_tb[0][0] = "0:strawberry";
    icecream_tb[0][1] = "1:chocolate";
    icecream_tb[1][0] = "2:blueberry";
    icecream_tb[1][1] = "3:coffee";
}

//아이스크림 종류 출력
void table_print() {
    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            printf("[%15s]", icecream_tb[i][j]);
        }
        printf("\n");
    }
}

//손님 구조체
typedef struct customer {
	int cup_size; //컵 사이즈
	int order[5]; //주문한 아이스크림 종류
}Customer;

//손님 구조체 동적 할당하기
Customer* create_customer() {
    Customer* cus = (Customer*)malloc(sizeof(Customer)); //손님 구조체 동적 할당
    memset(cus, 0, sizeof(Customer)); //구조체 초기화
	return cus; //손님 구조체 포인터 반환
}

//주문 받는 함수
void get_order()
{
	Customer* cus = create_customer(); //손님 구조체 생성
    int i;
    int row, col;
	Sleep(1000); //주문 받는 시간
	srand(time(NULL)); //랜덤 시드 설정
	printf("Owner: order please.\n");
	cus->cup_size = (rand() % MAX_CUP_SIZE) + 1; //컵 사이즈 랜덤 설정
    printf("Customer: I want cupsize %d: ", cus->cup_size);
	for (i = 0; i < cus->cup_size; i++) {
		int ice_num = rand() % (ROW * COL); //주문한 아이스크림 번호 랜덤 설정
        if(reverse == 0)
        {
            row = ice_num / COL; //행 계산
            col = ice_num % COL; //열 계산
        }
        else
        {
            row = ice_num % COL; //행 계산
            col = ice_num / COL; //열 계산
        }
		cus->order[i] = ice_num; //주문한 아이스크림 번호 저장
		printf("No. %d: %s, ", icecream_tb[row][col]->number, icecream_tb[row][col]->name); //주문한 아이스크림 번호와 이름 출력
    }
    printf("please\n");
	
}

//주인 구조체
typedef struct owner {
	int total_income; //총 수입
	int price_of_cupsize[5]; //컵 사이즈별 가격
}Owner;

//주인 초기화 함수
void owner_init(Owner* ice_owner) {
    int i;
    for (i = 0; i < 5; i++) {
		ice_owner->price_of_cupsize[i] = i * 100; //컵 사이즈별 가격 설정
    }
	ice_owner->total_income = 0; //총 수입 초기화
}

//판매 수입 계산 함수
void cal_sales(Owner* ice_owner, int cupsize) {
	int income = ice_owner->price_of_cupsize[cupsize]; //컵 사이즈에 따른 가격 계산
	ice_owner -> total_income = ice_owner->total_income + income; //총 수입에 더하기
}

int main() {
    int i, j;

    table_init();
    table_print();
	Owner ice_owner;
	owner_init(&ice_owner);

    get_order();

    printf("단속원 떴다!!\n");
    transposed_icecream_tb();

    get_order();

    printf("단속원 갔다!!\n");
    transposed_icecream_tb();

    get_order();

	//printf("Total income: %d\n", ice_owner.total_income);

	return 0;
}*/