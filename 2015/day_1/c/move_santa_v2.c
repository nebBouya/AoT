#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int current_floor;
    int seen_first_floor;
    int first_seen_on;
} Santa;

typedef struct {
    char instructions[10];
    int expectedResult;
    /*
     * I couldn't think of other clean way to do it :-(
     * i will be using a flag if set to true we compare the position
     * santa was last seen in, if not compare the last position santa is currently in
     */
    int comparePosition;
    int expectedPosition;
} TestUnit;

/*
 * Move santa in the appartment using the provided instruction
 * and detect when santa visit the basement for the first time
 */
void moveSanta(char instruction, Santa* santa, int index)
{
    if (instruction == '(') {
        santa->current_floor++;
    } else if (instruction == ')') {
        santa->current_floor--;
        if (santa->current_floor == -1 && !santa->seen_first_floor) {
            santa->seen_first_floor++;
            santa->first_seen_on = index + 1;
        }
    } else if (instruction == '\n') {
        return;
    } else {
        printf("Error: character not allowed {%c}!\n Instructions are limited to '(' or ')'", instruction);
        exit(1);
    }
}

void setupTestUnit(TestUnit* unit)
{
    Santa santa = { 0, 0, 0 };
    for (int i = 0; unit->instructions[i] != '\0'; i++) {
        moveSanta(unit->instructions[i], &santa, i);
    }
    if (unit->comparePosition) {
        CU_ASSERT(santa.first_seen_on == unit->expectedPosition);
    } else {
        CU_ASSERT(santa.current_floor == unit->expectedResult);
    }
}

void test_moveSanta(void)
{
    TestUnit list[11] = {
        { "(())", 0, 0, 0 },
        { "()()", 0, 0, 0 },
        { "(((", 3, 0, 0 },
        { "(()(()(", 3, 0, 0 },
        { "))(((((", 3, 0, 0 },
        { "())", -1, 0, 0 },
        { "))(", -1, 0, 0 },
        { ")))", -3, 0, 0 },
        { ")())())", -3, 0, 0 },
        { ")", 0, 1, 1 },
        { "()())", 0, 1, 5 },
    };
    for (int i = 0; i < 11; i++) {
        setupTestUnit(&list[i]);
    }
}

/*
 * In this second version am reading the instructions from a file
 * instead of hardcoded variable like the previouse implementation, the logic is the same
 * just this time we are reading instructions from a stream file both fonctions have
 * O(n) time complexity, but one is more practicle then the other
 */
int main()
{
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("SantaMovementsTestSuite", 0, 0);
    CU_add_test(suite, "test of moveSanta()", test_moveSanta);
    CU_basic_run_tests();
    CU_cleanup_registry();
    printf("\n\nHello this Day-1 puzzel!\n");
    printf("---[ Not Quite Lisp ]---\n");
    FILE* fp = fopen("../input.txt", "r");
    if (fp == NULL) {
        printf("Error: Couldn't open the file!\nMake sure input.txt exist on the day_1 folder.\n\n");
        return 1;
    }
    Santa santa = { 0, 0, 0 };
    int instruction, count = 0;
    while ((instruction = fgetc(fp)) != EOF) {
        moveSanta(instruction, &santa, count);
        count++;
    }
    fclose(fp);
    printf("The instructions take Santa to the floor  %d\n", santa.current_floor);
    printf("The position of the character that causes Santa to first enter the basement  %d\n", santa.first_seen_on);
    return 0;
}
