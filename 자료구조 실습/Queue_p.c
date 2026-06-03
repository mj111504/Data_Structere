//#define _CRT_SECURE_NO_WARNINGS
//
////아이스크림 진열대 칸 수
//#define ROW 2
//#define COL 3
////컵 사이즈
//#define MAX_CUP_SIZE 5
////손님의 수
//#define MAX_CUSTOMER 5
//#define QUEUE_SIZE (MAX_CUSTOMER + 1)
//
//#include <stdio.h>
//#include <string.h>
//#include <stdlib.h>
//#include <time.h>
//#include <windows.h>
//
//
//typedef struct stack {
//    int* icecream_number;
//    int capacity;
//    int top;
//}Stack;
//
//void init_cup(Stack* icecream_cup)
//{
//    icecream_cup->capacity = MAX_CUP_SIZE;
//    icecream_cup->top = -1;
//    icecream_cup->icecream_number = (int*)malloc(icecream_cup->capacity * sizeof(int));
//}
//
//int is_full(Stack* icecream_cup)
//{
//    return(icecream_cup->top == (icecream_cup->capacity - 1));
//}
//
//void push(int choice, Stack* icecream_cup)
//{
//    if (is_full(icecream_cup))
//    {
//        icecream_cup->capacity *= 2;
//        icecream_cup->icecream_number = (int*)realloc(icecream_cup->icecream_number, icecream_cup->capacity * sizeof(int));
//    }
//
//    icecream_cup->icecream_number[++icecream_cup->top] = choice;
//}
//
//int is_empty(Stack* icecream_cup)
//{
//    return (icecream_cup->top == -1);
//}
//
//int pop(Stack* icecream_cup)
//{
//    if (is_empty(icecream_cup))
//    {
//        return -1;
//    }
//    else
//    {
//        return icecream_cup->icecream_number[icecream_cup->top--];
//    }
//}
//
////아이스크림 구조체
//typedef struct icecream {
//    int number; //아이스크림 번호
//    char name[15]; //아이스크림 이름
//    int stock; //아이스크림 재고
//}Icecream;
//
//// icecreamtable
//Icecream*** icecream_tb;
//int reverse; //행렬 전치의 상태
//
////아이스크림 진열대 동적 할당
//Icecream*** create_icecream_tb(int row, int col)
//{
//    int i;
//    Icecream*** table;
//    table = (Icecream***)malloc(sizeof(Icecream**) * row);
//
//    for (i = 0; i < row; i++)
//    {
//        table[i] = (Icecream**)malloc(sizeof(Icecream*) * col);
//    }
//    return table;
//}
//
////아이스크림 구조체 동적 할당하기
//Icecream* create_icecream() {
//    Icecream* ice = NULL; //아이스크림 구조체 포인터 선언
//    ice = (Icecream*)malloc(sizeof(Icecream)); //아이스크림 구조체 동적 할당
//    memset(ice, 0, sizeof(Icecream)); //구조체 초기화
//
//	return ice; //아이스크림 구조체 포인터 반환
//}
//
////아이스크림 진열대 생성 함수
//void table_init()
//{
//    int i, j;
//    int ice_num = 0;
//    icecream_tb = create_icecream_tb(ROW, COL);
//    reverse = 0;
//    srand(time(NULL)); //랜덤 시드 설정
//    for (i = 0; i < ROW; i++)
//    {
//        for (j = 0; j < COL; j++)
//        {
//            Icecream* ice = create_icecream(); //아이스크림 구조체 생성
//            char name[15];
//            ice->number = ice_num++; //아이스크림 번호 설정
//            ice->stock = rand() % 10; //아이스크림 재고 랜덤 설정
//            printf("Enter the icecream name: ");
//            scanf("%s", name); //아이스크림 이름 입력
//            strcpy(ice->name, name); //아이스크림 이름 복사
//            icecream_tb[i][j] = ice; //아이스크림 진열대에 아이스크림 구조체 포인터 저장
//        }
//    }
//}
//
////아이스크림 진열대 출력 함수
//void table_print() {
//    int i, j;
//
//    for (int i = 0; i < ROW; i++)
//    {
//        for (int j = 0; j < COL; j++)
//        {
//            printf("[%d: %15s(%d)] ", icecream_tb[i][j]->number, icecream_tb[i][j]->name, icecream_tb[i][j]->stock);
//        }
//        printf("\n");
//    }
//}
//
//void transposed_icecream_tb()
//{
//    int row = ROW;
//    int col = COL;
//    int i, j;
//
//    if (reverse == 1)
//    {
//        row = COL;
//        col = ROW;
//    }
//    Icecream*** table = create_icecream_tb(col, row);
//    for (i = 0; i < row; i++)
//    {
//        for (j = 0; j < col; j++)
//        {
//            table[j][i] = icecream_tb[i][j];
//        }
//    }
//    free(icecream_tb);
//    icecream_tb = table;
//
//    for (i = 0; i < col; i++)
//    {
//        for (j = 0; j < row; j++)
//        {
//            printf("[%d: %15s] ", icecream_tb[i][j]->number, icecream_tb[i][j]->name);
//        }
//        printf("\n");
//    }
//    reverse = (reverse + 1) % 2;
//}
//
////손님 구조체
//typedef struct customer {
//    int cup_size; //컵 사이즈
//    int order[MAX_CUP_SIZE]; //주문한 아이스크림 종류
//    Stack* icecream_cup;
//}Customer;
//
////손님 구조체 동적 할당하기
//Customer* create_customer() {
//    Customer* cus = (Customer*)malloc(sizeof(Customer)); //손님 구조체 동적 할당
//    memset(cus, 0, sizeof(Customer)); //구조체 초기화
//    cus->icecream_cup = (Stack*)malloc(sizeof(Stack));
//
//    return cus; //손님 구조체 포인터 반환
//}
//
//typedef struct queue {
//    int front, rear;
//    Customer* cus[QUEUE_SIZE];
//}Queue;
//
//void init_queue(Queue* q)
//{
//    q->front = q->rear = 0;
//}
//
//int is_empty_queue(Queue* q)
//{
//    return(q->front == q->rear);
//}
//
//int is_full_queue(Queue* q)
//{
//    return((q->rear + 1) % QUEUE_SIZE == q->front);
//}
//
//int enqueue(Queue* q, Customer* cus)
//{
//    if (is_full_queue(q))
//    {
//        return -1;
//    }
//    q->rear = (q->rear + 1) % QUEUE_SIZE;
//    q->cus[q->rear] = cus;
//    return 0;
//}
//
//Customer* dequeue(Queue* q)
//{
//    if (is_empty_queue(q))
//    {
//        return NULL;
//    }
//    q->front = (q->front + 1) % QUEUE_SIZE;
//    return q->cus[q->front];
//}
//
//
////주인 구조체
//typedef struct owner {
//    int total_income; //총 수입
//    int price_of_cupsize[MAX_CUP_SIZE]; //컵 사이즈별 가격
//	Queue* q; //손님 대기열
//}Owner;
//
////주인 초기화 함수
//void owner_init(Owner* ice_owner) {
//    int i;
//    for (i = 0; i < MAX_CUP_SIZE; i++) {
//        ice_owner->price_of_cupsize[i] = (i + 1) * 1000; //컵 사이즈별 가격 설정
//    }
//    ice_owner->total_income = 0; //총 수입 초기화
//	Queue* q = (Queue*)malloc(sizeof(Queue)); //손님 대기열 동적 할당
//	memset(q, 0, sizeof(Queue)); //대기열 초기화
//	init_queue(q); //대기열 초기화 함수 호출
//	ice_owner->q = q; //주인 구조체에 대기열 포인터 저장
//}
//
////판매 수입 계산 함수
//void cal_sales(Owner* ice_owner, int cupsize, int penalty) {
//    int income = ice_owner->price_of_cupsize[cupsize - 1]; //컵 사이즈에 따른 가격 계산
//    income -= penalty * 100;
//    ice_owner->total_income = ice_owner->total_income + income; //총 수입에 더하기
//
//    printf("Owner: This income is %dWON, Total %dWON!\n", income, ice_owner->total_income);
//}
//
//
//
//int prepare_order(Owner* ice_owner, int index)
//{
//	Customer* cus = dequeue(ice_owner->q); //손님 대기열에서 손님 꺼내기
//	if (cus == NULL)
//    {
//        return -1;
//    }
//
//	Stack* icecream_cup = cus->icecream_cup; //손님이 주문한 아이스크림 컵 포인터 가져오기
//    init_cup(icecream_cup);
//
//    int cupsize = -1;
//    printf("What is customer's cupsize?\n");
//    scanf("%d", &cupsize);
//
//    int i, choice;
//
//    for (i = 0; i < cupsize; i++)
//    {
//        printf("What kind of icecream?\n");
//        scanf("%d", &choice);
//        push(choice, icecream_cup);
//    }
//
//    //아이스크림 값 계산
//    int penalty = delivery_order(cus);
//    cal_sales(ice_owner, cus->cup_size, penalty);
//
//	return 0;
//}
//
//int delivery_order(Customer* cus)
//{
//    int i, ice_num;
//    int penalty = 0;
//
//    for (i = cus->cup_size - 1; i >= 0; i--)
//    {
//        //가장 위에 있는 아이스크림 번호 먹기
//        ice_num = pop(cus->icecream_cup);
//        if (ice_num == -1)
//        {
//            printf("Cus: Where is my icecream??!!\n");
//            penalty++;
//        }
//        else
//        {
//            if (ice_num == cus->order[i])
//            {
//                printf("Cus: Good~~\n");
//            }
//            else
//            {
//                printf("Cus: It's not my order\n");
//                penalty++;
//            }
//        }
//    }
//
//    if ((cus->icecream_cup->top) > -1)
//    {
//        penalty += ((cus->icecream_cup->top) + 1);
//        printf("Cus: It's so many\n");
//    }
//    return penalty;
//}
//
////주문 받는 함수
//int get_order(Owner* ice_owner, int index)
//{
//    Customer* cus = create_customer(); //손님 구조체 생성
//    int i;
//    int row, col;
//    Sleep(1000); //주문 받는 시간
//    srand(time(NULL)); //랜덤 시드 설정
//
//    int ret = enqueue(ice_owner->q, cus); //손님 대기열에 손님 추가
//
//    if (ret == -1)
//    {
//        free(cus);
//        return -1;
//    }
//
//    printf("Owner%d: Order Please~\n", index);
//    cus->cup_size = (rand() % MAX_CUP_SIZE) + 1; //컵 사이즈 랜덤 설정
//    printf("Cus: I want cupsize %d ", cus->cup_size);
//    for (i = 0; i < cus->cup_size; i++) {
//        int ice_num = rand() % (ROW * COL); //주문한 아이스크림 번호 랜덤 설정
//        if (reverse == 0)
//        {
//            row = ice_num / COL; //행 계산
//            col = ice_num % COL; //열 계산
//        }
//        else
//        {
//            row = ice_num % COL; //행 계산
//            col = ice_num / COL; //열 계산
//        }
//        cus->order[i] = ice_num; //주문한 아이스크림 번호 저장
//        printf("No.%d: %s, ", icecream_tb[row][col]->number, icecream_tb[row][col]->name); //주문한 아이스크림 번호와 이름 출력
//    }
//    printf("Please~\n\n");
//
//	
//	return 0;
//
//}
//
//
//
//int main() {
//    int i, j;
//    table_init();
//    Owner ice_owner[3];
//    table_print();
//
//    for(j = 1; j <= 3; j++)
//    {
//        owner_init(&ice_owner[j-1]);
//        printf("\n\nSTAGE%d\n\n", j);
//        for (i = 0; i < MAX_CUSTOMER + 1; i++)
//        {
//            int index_num = rand() % j;
//            Sleep(1000); //손님이 주문하는 시간
//            if (get_order(&ice_owner[index_num], index_num) == -1)
//            {
//                printf("Owner%d: No more customers can be served.\n\n", index_num);
//                break;
//            }
//        }
//
//        for (i = 0; i < j; i++)
//        {
//            printf("Owner%d: Start prepare order\n\n", i);
//            while (prepare_order(&ice_owner[i], i) != -1) {}
//            printf("Owner%d: No more order!\n\n", i);
//        }
//    }
//
//    printf("!!!!Warning!!!!\n");
//    transposed_icecream_tb();
//
//    return 0;
//}