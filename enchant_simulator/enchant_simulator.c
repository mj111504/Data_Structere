#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define MAX_QUEUE_SIZE   21
#define STONES_PER_DRAW  20
#define MAX_ENHANCE       7
#define STACK_MAX         3
#define STAGES_PER_PART   3

/* 강화 기본 확률(%) — 인덱스 = 현재 단계 (0→1 ~ 6→7) */
static const int BASE_PROB[MAX_ENHANCE] = {
    70, /* +0 → +1 */
    60, /* +1 → +2 */
    50, /* +2 → +3 */
    40, /* +3 → +4 */
    30, /* +4 → +5 */
    20, /* +5 → +6 */
    10  /* +6 → +7 */
};

static const int STAGE_GOAL[STAGES_PER_PART] = { 3, 5, 7 };

/* ──────────────────────────────────────────
   강화석 등급
────────────────────────────────────────── */
typedef enum { GRADE_S = 0, GRADE_A, GRADE_B, GRADE_C, GRADE_COUNT } Grade;

static const char GRADE_NAMES[GRADE_COUNT] = { 'S','A','B','C' };
static const int  DRAW_CHANCE[GRADE_COUNT] = { 5, 10, 25, 60 };
static const int  BONUS_PROB[GRADE_COUNT] = { 30, 20, 10,  5 };

/* ================================================================
   화면 / 입력 유틸리티
   ================================================================ */
void cls(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void wait_enter(void) {
    printf("\n  [ Enter 키를 눌러 계속... ]\n");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    while ((c = getchar()) != '\n' && c != EOF);
}

void flush_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ================================================================
   이진 트리 — 전체 게임 시스템
   ================================================================ */
typedef struct StageNode {
    char              name[32];
    int               goal;
    struct StageNode* left;
    struct StageNode* right;
} StageNode;

typedef struct PartNode {
    char             part_name[16];
    StageNode* stage_root;
    struct PartNode* left;
    struct PartNode* right;
} PartNode;

typedef struct {
    PartNode* sword_part;
    PartNode* shield_part;
} GameRoot;

StageNode* make_stage(const char* name, int goal_idx) {
    StageNode* n = (StageNode*)malloc(sizeof(StageNode));
    if (!n) { fprintf(stderr, "메모리 할당 실패\n"); exit(1); }
    strncpy(n->name, name, sizeof(n->name) - 1);
    n->name[sizeof(n->name) - 1] = '\0';
    n->goal = STAGE_GOAL[goal_idx];
    n->left = n->right = NULL;
    return n;
}

/*  예시 서브트리 구조 (LVR → 낡은검 → 날카로운 검 → 용의 검)
 *      날카로운
 *      /     \
 *    낡은      용
 */
StageNode* build_stage_tree(const char* old_n, const char* sharp_n, const char* dragon_n) {
    StageNode* root = make_stage(sharp_n, 1);
    root->left = make_stage(old_n, 0);
    root->right = make_stage(dragon_n, 2);
    return root;
}

void stage_inorder(StageNode* node, StageNode** arr, int* idx) {
    if (!node) return;
    stage_inorder(node->left, arr, idx);
    arr[(*idx)++] = node;
    stage_inorder(node->right, arr, idx);
}

void free_stage_tree(StageNode* node) {
    if (!node) return;
    free_stage_tree(node->left);
    free_stage_tree(node->right);
    free(node);
}

PartNode* build_part(const char* pname, const char* o, const char* s, const char* d) {
    PartNode* p = (PartNode*)malloc(sizeof(PartNode));
    if (!p) { fprintf(stderr, "메모리 할당 실패\n"); exit(1); }
    strncpy(p->part_name, pname, sizeof(p->part_name) - 1);
    p->part_name[sizeof(p->part_name) - 1] = '\0';
    p->stage_root = build_stage_tree(o, s, d);
    p->left = p->right = NULL;
    return p;
}

void free_part(PartNode* p) {
    if (!p) return;
    free_stage_tree(p->stage_root);
    free(p);
}

GameRoot* build_game(void) {
    GameRoot* g = (GameRoot*)malloc(sizeof(GameRoot));
    if (!g) { fprintf(stderr, "메모리 할당 실패\n"); exit(1); }
    g->sword_part = build_part("검", "낡은 검", "날카로운 검", "용의 검");
    g->shield_part = build_part("방패", "낡은 방패", "단단한 방패", "용의 방패");
    return g;
}

void free_game(GameRoot* g) {
    if (!g) return;
    free_part(g->sword_part);
    free_part(g->shield_part);
    free(g);
}

/* ================================================================
   연결 리스트 — 강화석 인벤토리
   C(idx 0) → B(idx 1) → A(idx 2) → S(idx 3)
   ================================================================ */
typedef struct StoneNode {
    Grade             grade;
    int               bonus;
    int               count;
    struct StoneNode* next;
} StoneNode;

typedef struct {
    StoneNode* head;
    int        unique;
    int        total;
} Inventory;

void inv_init(Inventory* inv) {
    inv->head = NULL;
    inv->unique = 0;
    inv->total = 0;
}

void inv_add(Inventory* inv, Grade g) {
    if (g < GRADE_S || g >= GRADE_COUNT) return;

    StoneNode* cur = inv->head;
    while (cur) {
        if (cur->grade == g) { cur->count++; inv->total++; return; }
        cur = cur->next;
    }
    StoneNode* node = (StoneNode*)malloc(sizeof(StoneNode));
    if (!node) { fprintf(stderr, "메모리 할당 실패\n"); exit(1); }
    node->grade = g;
    node->bonus = BONUS_PROB[g];
    node->count = 1;
    node->next = NULL;

    if (!inv->head || g > inv->head->grade) {
        node->next = inv->head;
        inv->head = node;
    }
    else {
        StoneNode* prev = inv->head;
        while (prev->next && prev->next->grade >= g) prev = prev->next;
        node->next = prev->next;
        prev->next = node;
    }
    inv->unique++;
    inv->total++;
}

int inv_use(Inventory* inv, Grade g) {
    if (g < GRADE_S || g >= GRADE_COUNT) return 0;

    StoneNode* prev = NULL, * cur = inv->head;
    while (cur) {
        if (cur->grade == g) {
            cur->count--;
            inv->total--;
            if (cur->count == 0) {
                if (prev) prev->next = cur->next;
                else      inv->head = cur->next;
                free(cur);
                inv->unique--;
            }
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    return 0;
}

/* idx가 범위를 벗어나면 NULL 반환 보장 */
StoneNode* inv_get(Inventory* inv, int idx) {
    if (idx < 0 || idx >= inv->unique) return NULL;
    StoneNode* cur = inv->head;
    for (int i = 0; i < idx && cur; i++) cur = cur->next;
    return cur;
}

void inv_print(Inventory* inv) {
    if (!inv->unique) { printf("  (인벤토리 비어 있음)\n"); return; }
    StoneNode* cur = inv->head;
    int i = 0;
    while (cur) {
        printf("  [%d] %c등급  x%2d개  보너스 +%d%%\n",
            i, GRADE_NAMES[cur->grade], cur->count, cur->bonus);
        cur = cur->next;
        i++;
    }
    printf("  총 보유: %d개\n", inv->total);
}

void inv_free(Inventory* inv) {
    StoneNode* cur = inv->head;
    while (cur) { StoneNode* t = cur->next; free(cur); cur = t; }
    inv->head = NULL;
    inv->unique = 0;
    inv->total = 0;
}

/* ================================================================
   원형 큐 — 뽑기 슬롯
   ================================================================ */
typedef struct {
    int slots[MAX_QUEUE_SIZE];
    int front, rear, count;
} CircularQueue;

void cq_init(CircularQueue* q) {
    q->front = 0; q->rear = 0; q->count = 0;
    memset(q->slots, 0, sizeof(q->slots));
}
int  cq_empty(CircularQueue* q) { return q->count == 0; }
int  cq_full(CircularQueue* q) { return q->count == MAX_QUEUE_SIZE - 1; }
void cq_enqueue(CircularQueue* q, int v) {
    if (cq_full(q)) return;
    q->slots[q->rear] = v;
    q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    q->count++;
}
int cq_dequeue(CircularQueue* q) {
    if (cq_empty(q)) return -1;
    int v = q->slots[q->front];
    q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    q->count--;
    return v;
}
void cq_fill(CircularQueue* q) {
    cq_init(q);
    for (int i = 1; i <= STONES_PER_DRAW; i++) cq_enqueue(q, i);
}

/* ================================================================
   스택 — 강화석 최대 3개
   ================================================================ */
typedef struct {
    Grade items[STACK_MAX];
    int   top;
} StoneStack;

void  stk_init(StoneStack* s) { s->top = -1; }
int   stk_empty(StoneStack* s) { return s->top == -1; }
int   stk_full(StoneStack* s) { return s->top == STACK_MAX - 1; }
int   stk_push(StoneStack* s, Grade g) {
    if (stk_full(s) || g < GRADE_S || g >= GRADE_COUNT) return 0;
    s->items[++s->top] = g;
    return 1;
}
Grade stk_pop(StoneStack* s) {
    if (stk_empty(s)) return (Grade)-1;
    return s->items[s->top--];
}
int stk_size(StoneStack* s) { return s->top + 1; }

int stk_bonus(StoneStack* s) {
    int sum = 0;
    for (int i = 0; i <= s->top; i++) {
        if (s->items[i] >= GRADE_S && s->items[i] < GRADE_COUNT)
            sum += BONUS_PROB[s->items[i]];
    }
    return sum;
}
/* ================================================================
   유틸리티
   ================================================================ */
Grade random_grade(void) {
    int r = rand() % 100, cum = 0;
    for (int i = 0; i < GRADE_COUNT; i++) {
        cum += DRAW_CHANCE[i];
        if (r < cum) return (Grade)i;
    }
    return GRADE_C;
}

int try_enhance(int level, int bonus) {
    if (level < 0 || level >= MAX_ENHANCE) return 0;
    int prob = BASE_PROB[level] + bonus;
    if (prob > 100) prob = 100;
    return (rand() % 100) < prob;
}

void print_line(void) { printf("------------------------------------------------------------\n"); }
void print_dline(void) { printf("============================================================\n"); }
void print_star(void) { printf("************************************************************\n"); }

void print_prob(int level, int bonus) {
    if (level < 0 || level >= MAX_ENHANCE) return;
    int base = BASE_PROB[level];
    int total = base + bonus;
    int cap = (total > 100);
    if (cap) total = 100;
    printf("  ┌─ 강화 확률 ──────────────────────────────────────────\n");
    if (bonus > 0) {
        printf("  │  기본 %d%%  +  강화석 보너스 %d%%  =  %d%%", base, bonus, total);
        if (cap) printf("  (100%% 초과→100%% 적용)");
    }
    else {
        printf("  │  기본 %d%%  (강화석 미선택)", base);
    }
    printf("\n  └────────────────────────────────────────────────────\n");
}

void print_status(const char* part, StageNode* st, int level, Inventory* inv) {
    print_dline();
    printf("  [%s 스테이지]  %s  |  현재 +%d강  →  목표 +%d강\n",
        part, st->name, level, st->goal);
    print_line();
    if (level <= 3) printf("  실패 규칙: 단계 유지 (0~3단계)\n");
    else if (level < 6) printf("  실패 규칙: 1 단계 하락 (4~6단계)\n");
    else                 printf("  실패 규칙: 장비 파괴 → 게임오버! (6→7단계)\n");
    print_line();
    printf("  [인벤토리]\n");
    inv_print(inv);
    print_line();
    print_prob(level, 0);
    print_dline();
}

void print_result_success(const char* name, int level) {
    cls(); print_star();
    printf("\n       ★  강화 성공!  ★\n\n    %s  →  +%d강\n\n", name, level);
    print_star();
}

void print_result_fail(const char* name, int level, int down) {
    cls(); print_line();
    printf("\n         강화 실패   \n\n");
    if (down) printf("    %s  →  +%d강  (단계 하락)\n\n", name, level);
    else      printf("    %s  →  +%d강  (단계 유지)\n\n", name, level);
    print_line();
}

void print_result_destroy(const char* name) {
    cls(); print_star();
    printf("\n         장비 파괴  \n\n    [%s] 이(가) 파괴되었습니다.\n\n", name);
    print_star();
}

void print_gameover(const char* reason) {
    cls(); print_star();
    printf("\n         GAME OVER  ㅠㅠ\n\n    사유: %s\n\n", reason);
    print_star();
}

void print_clear(const char* name, int goal) {
    cls(); print_star();
    printf("\n         스테이지 클리어!\n\n    %s  +%d강 달성!\n\n", name, goal);
    print_star();
}

void print_evolution(const char* from, const char* to) {
    cls(); print_star();
    printf("\n         진화!\n\n    [%s]  ━━━━▶  [%s]\n\n", from, to);
    printf("    같은 무기가 더욱 강해졌습니다!\n    남은 강화석은 이월됩니다.\n\n");
    print_star();
}

/* ================================================================
   뽑기 — 원형 큐 전체 소모 → 강화석 20개 추가
   ================================================================ */
void do_draw(CircularQueue* q, Inventory* inv) {
    if (cq_empty(q)) { printf("  이미 뽑기를 완료했습니다.\n"); return; }
    cls();
    print_line();
    printf("  ★ 강화석 뽑기 결과 (%d개)\n", STONES_PER_DRAW);
    print_line();
    int drawn[GRADE_COUNT] = { 0 };
    while (!cq_empty(q)) {
        cq_dequeue(q);
        Grade g = random_grade();
        inv_add(inv, g);
        drawn[g]++;
        printf("   %c등급 강화석  (보너스 +%d%%)\n", GRADE_NAMES[g], BONUS_PROB[g]);
    }
    print_line();
    printf("  [등급별 합계]  ");
    for (int i = 0; i < GRADE_COUNT; i++)
        if (drawn[i] > 0) printf("%c: %d개  ", GRADE_NAMES[i], drawn[i]);
    printf("\n");
    print_line();
    wait_enter();
}

/* ================================================================
   강화 시도 — 스택으로 강화석 최대 3개 선택
   반환: 1=성공, 0=실패, -1=장비파괴, 2=취소
   ================================================================ */
int do_enhance(int level, Inventory* inv, const char* weapon_name) {
    StoneStack stk;
    stk_init(&stk);

    while (1) {
        cls();
        int bonus = stk_bonus(&stk);
        print_line();
        printf("  강화 준비  —  [%s]  +%d → +%d\n", weapon_name, level, level + 1);
        print_line();

        printf("  선택된 강화석 [%d/%d]: ", stk_size(&stk), STACK_MAX);
        if (stk_empty(&stk)) {
            printf("없음\n");
        }
        else {
            for (int i = 0; i <= stk.top; i++) {
                printf("[%c +%d%%]", GRADE_NAMES[stk.items[i]], BONUS_PROB[stk.items[i]]);
                if (i < stk.top) printf(" + ");
            }
            printf("  →  합계 +%d%%\n", bonus);
        }

        print_prob(level, bonus);
        printf("  [인벤토리]\n");
        inv_print(inv);
        print_line();
        printf("  강화석 추가 [번호]  |  강화 실행 [9]  |  취소 [8]\n");
        printf("  선택 > ");

        int sel;
        if (scanf("%d", &sel) != 1) { flush_input(); continue; }
        flush_input();

        /* 취소 */
        if (sel == 8) {
            while (!stk_empty(&stk)) {
                Grade g = stk_pop(&stk);
                if (g >= GRADE_S && g < GRADE_COUNT)
                    inv_add(inv, g);
            }
            return 2;
        }

        /* 강화 실행 */
        if (sel == 9) {
            if (stk_empty(&stk)) {
                printf("  강화석을 최소 1개 선택해야 합니다!\n");
                wait_enter();
                continue;
            }

            if (try_enhance(level, stk_bonus(&stk))) {
                return 1; /* 성공 */
            }
            else {
                if (level == 6) return -1; /* 장비 파괴 */
                return 0;                  /* 실패 */
            }
        }

        /* 강화석 번호 선택 */
        if (sel < 0 || sel >= inv->unique) {
            printf("  잘못된 번호입니다. (0 ~ %d 사이로 입력)\n",
                inv->unique > 0 ? inv->unique - 1 : 0);
            wait_enter();
            continue;
        }

        if (stk_full(&stk)) {
            printf("  스택 가득 참! 최대 %d개\n", STACK_MAX);
            wait_enter();
            continue;
        }

        /* 잘못된 번호 접근시 */
        StoneNode* sn = inv_get(inv, sel);
        if (!sn) {
            printf("  잘못된 번호입니다.\n");
            wait_enter();
            continue;
        }
        if (sn->count == 0) {
            printf("  해당 강화석이 없습니다.\n");
            wait_enter();
            continue;
        }

        if (sn->grade < GRADE_S || sn->grade >= GRADE_COUNT) {
            printf("  오류: 강화석 등급이 잘못되었습니다.\n");
            wait_enter();
            continue;
        }


        Grade selected_grade = sn->grade;  // free 전에 미리 복사
        inv_use(inv, selected_grade);
        stk_push(&stk, selected_grade);    // 복사해둔 값 사용
    }
}

/* ================================================================
   스테이지 실행
   반환: 1=클리어, -1=게임오버
   ================================================================ */
int run_stage(const char* part_name, StageNode* st, Inventory* inv) {
    CircularQueue queue;
    cq_fill(&queue);
    int level = 0, drew = 0;

    while (1) {
        cls();
        print_status(part_name, st, level, inv);

        if (!drew) printf("  메뉴  [1] 강화석 뽑기  [10] 종료\n");
        else        printf("  메뉴  [2] 강화 시도  [10] 종료\n");
        printf("  선택 > ");

        int choice;
        if (scanf("%d", &choice) != 1) { flush_input(); continue; }
        flush_input();

        /* 1. 뽑기 */
        if (choice == 1) {
            if (drew) { printf("  이미 뽑기를 완료했습니다.\n"); wait_enter(); continue; }
            do_draw(&queue, inv);
            drew = 1;
        }

        /* 2. 강화 시도 */
        else if (choice == 2) {
            if (!drew) { printf("  먼저 뽑기를 진행해 주세요!\n"); wait_enter(); continue; }
            if (inv->total == 0) {
                print_gameover("강화석 소진 — 목표 단계 미달성");
                wait_enter();
                return -1;
            }

            int res = do_enhance(level, inv, st->name);
            if (res == 2) continue; /* 취소 */

            if (res == 1) {
                level++;
                if (level >= st->goal) {
                    print_clear(st->name, st->goal);
                    wait_enter();
                    return 1;
                }
                else {
                    print_result_success(st->name, level);
                    wait_enter();
                }
            }
            else if (res == -1) {
                print_result_destroy(st->name);
                wait_enter();
                print_gameover("6→7단계 강화 실패 — 장비 파괴");
                wait_enter();
                return -1;
            }
            else {
                int down = (level >= 4);
                if (down) level--;
                print_result_fail(st->name, level, down);
                wait_enter();
            }

            /* 강화석 소진 체크 */
            if (inv->total == 0 && level < st->goal) {
                print_gameover("강화석 소진 — 목표 단계 미달성");
                wait_enter();
                return -1;
            }
        }

        /* 10. 종료 */
        else if (choice == 10) {
            cls();
            printf("  게임을 종료합니다.\n");
            inv_free(inv);
            exit(0);
        }
    }
}

/* ================================================================
   파트 실행 — LVR 중위순회
   ================================================================ */
int run_part(PartNode* part, Inventory* inv) {
    StageNode* order[STAGES_PER_PART];
    int idx = 0;
    stage_inorder(part->stage_root, order, &idx);

    for (int i = 0; i < STAGES_PER_PART; i++) {
        int res = run_stage(part->part_name, order[i], inv);
        if (res == -1) return -1;
        if (i + 1 < STAGES_PER_PART) {
            print_evolution(order[i]->name, order[i + 1]->name);
            wait_enter();
        }
    }
    return 1;
}

/* ================================================================
   메인
   ================================================================ */
int main(void) {
    srand((unsigned int)time(NULL));

    GameRoot* game = build_game();
    Inventory inv;
    inv_init(&inv);

    /* 타이틀 */
    cls();
    print_star();
    printf("  _____ _   _ _   _   _   _   _  ____ _____ \n");
    printf(" | ____| \\ | | | | | / \\ | \\ | |/ ___| ____|\n");
    printf(" |  _| |  \\| | |_| |/ _ \\|  \\| | |   |  _|  \n");
    printf(" | |___| |\\  |  _  / ___ \\ |\\  | |___| |___ \n");
    printf(" |_____|_| \\_|_| |_/_/   \\_\\_| \\_|\\____|_____|\n");
    printf("\n");
    printf("          [ 강 화 시 뮬 레 이 터 ]\n");
    printf("\n");
    printf("\n");
    printf("\n");
    printf("\n");
    printf("       /\\            \\                / \n");
    printf("      /  \\            \\______________/  \n");
    printf("     |    |           /   _   ||   _  \\ \n");
    printf("     |    |          /   (_)  ||  (_)  \\ \n");
    printf("     |    |         |_________||________| \n");
    printf("     |    |         |____   __||__   ___| \n");
    printf("     |    |         |    | |  ||  | |    | \n");
    printf("     |    |         |    | |  ||  | |    | \n");
    printf("     |    |          \\   |_|  ||  |_|   / \n");
    printf("     |    |           \\   (_) || (_)   /  \n");
    printf("  ___|____|___         \\      ||      /   \n");
    printf(" [____________]         \\     ||     /    \n");
    printf("     |    |              \\    ||    /     \n");
    printf("     |    |               \\        /      \n");
    printf("     |____|                \\______/       \n");
    printf("    (______)                              \n");
    print_star();



    wait_enter();

    /* 검 파트 */
    int res = run_part(game->sword_part, &inv);
    if (res == -1) { free_game(game); inv_free(&inv); return 0; }

    cls();
    print_star();
    printf("\n       ★★  검 파트 완전 클리어!  ★★\n\n");
    printf("    이제 방패 파트가 시작됩니다!\n    남은 강화석은 이월됩니다.\n\n");
    print_star();
    wait_enter();

    /* 방패 파트 */
    res = run_part(game->shield_part, &inv);
    if (res == -1) { free_game(game); inv_free(&inv); return 0; }

    /* ALL CLEAR */
    cls();
    print_star();
    printf("\n       ★★★   ALL CLEAR!   ★★★\n\n");
    printf("    용의 검 +7강  &  용의 방패 +7강 달성!\n    검 파트 & 방패 파트 전 스테이지 클리어!\n\n");
    print_star();

    free_game(game);
    inv_free(&inv);
    return 0;
}