#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include <stdio.h>
#include <stdlib.h>

// Right rectangular prism
typedef struct {
    int length;
    int width;
    int height;
} Cuboid;

/*
 * Get max value
 */
int max(int a, int b)
{
    return a > b ? a : b;
}

/*
 * Calculate the total needed ribbon
 *
 * Input:
 *  Cuboid* c: the cubiod dimensions
 *
 * Output: the total feet of ribbon
 */
int calcRibbon(Cuboid* c)
{
    // Max dimension on the cuboid
    int max_dim = max(c->length, max(c->width, c->height));
    /*
     * Calculate the total ribbon needed for the present
     * by using using 2(p1 + p2 + p3 - MAX(p1, p2, p3))
     * the max will cancel the biggest perimeter leaving
     * us with two small perimeter 2(p1 + p2)
     */
    int wrap_ribbon = 2 * (c->length + c->width + c->height - max_dim);
    /*
     * Calculate the ribbon needed for the bow
     * using (length * width * height)
     */
    int bow_ribbon = c->length * c->width * c->height;
    return wrap_ribbon + bow_ribbon;
}

/*
 * Calculate the surface area of the rectangular prism using `2(length * width + width * height + height * length)`
 *
 * Input:
 *  Cuboi* c: dimensions of the rectangular prism
 *
 * Output: the surface area of the cuboid + area of the smallest side
 */
int calcSurfaceArea(Cuboid* c)
{
    int sides[3] = {
        c->length * c->width,
        c->width * c->height,
        c->height * c->length
    };
    int small_side = sides[0], sum = 0;
    for (int i = 0; i < 3; i++) {
        sum += sides[i];
        if (small_side > sides[i]) {
            small_side = sides[i];
        }
    }
    return (2 * sum) + small_side;
}

/*
 * Parse the dimensions of a cubiod from a string in the expected format 'length x width x height'
 *
 * Input:
 *  char line[]: string to be parsed
 *  Cubiod* c: pointer to the cubiod object to be updated
 *
 * Ouput: nothing :)
 */
void parseDimensions(char line[], Cuboid* c)
{
    int pos = 1, temp = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        // if the char is x then skip and assign the parsed number to the appropriate member in the object cuboid
        if (line[i] == 'x') {
            if (pos == 1) {
                c->length = temp;
            } else {
                c->width = temp;
            }
            pos++;
            temp = 0;
            continue;
        }
        // Check if the character is between 0 and 9
        if (line[i] >= '0' && line[i] <= '9') {
            /*
             * To solve the issue with greater numbers then 9 we will be using a simple trick :-)
             *
             * For example if line is "28x2x10" we start at character 2,our formula says temp * 10 + the current
             * character we are at which is 2 since temp is 0, we the result is 2 moving to the next character
             * since its not x then we do the calculation agin but this temp is 2, let use the formula 2 * 10 + 8
             * its 28 and we move to the next character ooh its an x then we reset the temp and apply the same logic for the rest
             */
            temp = temp * 10 + (line[i] - '0');
        }
    }
    c->height = temp;
}

void test_calcSurfaceArea(void)
{
    /*
     * Compound literal
     * Intialize an unnamed object whose value is given by the initializer list
     *
     * Refrence: https://stackoverflow.com/a/54585986
     */
    CU_ASSERT(calcSurfaceArea(&(Cuboid) { 2, 3, 4 }) == 58);
    CU_ASSERT(calcSurfaceArea(&(Cuboid) { 1, 1, 10 }) == 43);
}

void test_parseDimensions(void)
{
    Cuboid c = { 0, 0, 0 };
    parseDimensions("2x3x4", &c);
    CU_ASSERT(calcSurfaceArea(&c) == 58);
    parseDimensions("1x1x10", &c);
    CU_ASSERT(calcSurfaceArea(&c) == 43);
}

void test_calcRibbon(void)
{
    CU_ASSERT(calcRibbon(&(Cuboid) { 2, 3, 4 }) == 34);
    CU_ASSERT(calcRibbon(&(Cuboid) { 1, 1, 10 }) == 14);
}

int main()
{
    // Testing part
    CU_initialize_registry();
    CU_pSuite suite = CU_add_suite("WrappingPaperTestSuite", 0, 0);
    CU_add_test(suite, "test of calcSurfaceArea()", test_calcSurfaceArea);
    CU_add_test(suite, "test of parseDimensions()", test_parseDimensions);
    CU_add_test(suite, "test of calcRibbon()", test_calcRibbon);
    CU_basic_run_tests();
    CU_cleanup_registry();
    // Challange part
    printf("\n\nHello this Day-2 puzzel!\n");
    printf("---[ I Was Told There Would Be No Math ]---\n");
    // The input file exist in the parent folder for the other languages to use
    FILE* fp = fopen("../input.txt", "r");
    if (fp == NULL) {
        printf("Error: Couldn't open the file!\nMake sure input.txt exist on the day_2 folder.\n\n");
        return 1;
    }
    /*
     * Here am using only one object as creating many ones is redundant,
     * also i get to use the same cache line :-) so better performance
     */
    Cuboid c = { 0, 0, 0 };
    int sum_wrapper = 0, sum_ribbon = 0;
    // Refrence: https://linux.die.net/man/3/getline
    char* line = NULL;
    size_t len = 0;
    // read line by line from the file and sum the calculated surface area + ribbon length of each cubiod
    while (getline(&line, &len, fp) != -1) {
        parseDimensions(line, &c);
        sum_wrapper += calcSurfaceArea(&c);
        sum_ribbon += calcRibbon(&c);
    }
    /*
     * - free the allocated buffer for the line
     * - close the file stream
     */
    free(line);
    fclose(fp);
    printf("The total square feet of wrapping paper they should order: %d\n", sum_wrapper);
    printf("The total feet of ribbon they should order: %d\n", sum_ribbon);
    return 0;
}
