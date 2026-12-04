#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdint.h>

#define PROGRESSBAR_WIDTH 20 // Amount of characters printed in a progressbar
#define BLOCK_PRINTING 1
#define LINE_PRINTING 0


struct sudoku_struct {
    int* sudoku_puzzle;
    uint16_t bitfield_checks[27];
};

int solve_sudoku(int sudoku[81], int square_index);

int solve_sudoku_randomly(struct sudoku_struct* sudoku, int square_index);

int count_solutions(int sudoku[81], int square_index);

int validate(struct sudoku_struct sudoku, int square_index);

void print_sudoku(int sudoku[81], FILE* fp);

void print_sudoku_oneline(int sudoku[81]);

struct sudoku_struct create_sudoku(struct sudoku_struct* sudoku,int difficulty);

int failed_hole_numbers[81] = {0}; //TODO Make nicer
int holes_created = 0;




int main(int argc, char *argv[]) {

    FILE* fp;
    fp = fopen("sudokus.txt","r");
    unsigned int sudokus_amount = 50;
    unsigned int difficulty = 81;
    int numbering = 1; // determines whether #XX follows sudokus
    int print_mode = LINE_PRINTING;

    if (argc > 1) {
        enum conflicts {APPEND, REPLACE, MAX_DIFF, AMOUNT, NO_NUMBERING, ONELINE, BLOCK};
        int conflicts[7] = {}; // Keep track of conflicting arguments

        for (int arguments = 1; arguments < argc; arguments++) {
            // Reading argv[]

            if (!strcmp( argv[arguments], "--append" ) ) {
                fp = fopen("sudokus.txt","a");
                conflicts[APPEND]++;
            }

            else if (!strcmp( argv[arguments], "--replace")) {
                fp = fopen("sudokus.txt","w");
                conflicts[REPLACE]++;
            }

            else if (!strcmp( argv[arguments], "--help") || !strcmp( argv[arguments], "-h")) {
                printf("\nSyntax: ./sudoku_creator [Flags,...]\n"
                       "If no flags are given, the program will ask the user for the desired parameters (like difficulty and amount) using terminal inputs.\n"
                       "\nFlags:\n"
                       "if sudokus.txt already exists, specify ONE of:\n"
                       "--append : append sudokus.txt.\n"
                       "--replace : delete contents of sudokus.txt.\n"
                       "\n"
                       "--set-max-diff [VALUE] : sets how many numbers the creator tries to remove. Accepts nonnegative integers and truncates them to 81 if too big. (Default: 81)\n"
                       "--set-amount [VALUE] : sets how many sudokus should be created. Accepts nonnegative integers. (Default: 50)\n"
                       "\n"
                       "--no-numbering : Disables the #XX after the sudokus in sudokus.txt, which stores the difficulty of a sudoku.\n"
                       "--oneline : prints sudokus in one line\n"
                       "--block : prints sudokus in a 9x9 grid\n"
                       "\n"
                       "--help or -h : lists all Flags\n"
                       "");
                return 0;
            }

            else if (!strcmp( argv[arguments], "--set-max-diff") ) {
                if (++arguments > argc) {
                    printf("ERROR: \"--set-max-diff didnt get a parameter\"\n");
                    return 3;
                }

                conflicts[MAX_DIFF]++;

                difficulty = atoi(argv[arguments]);
                if ( (int) difficulty < 0) {
                    printf("ERROR: got invalid value for \"--set-max-diff\"\n");
                    return 3;
                }
                if (difficulty > 81) {
                    printf("WARNING: got difficulty > 81, truncating it down to 81\n");
                    difficulty = 81;
                }
                if (difficulty == 0)
                    printf("WARNING: got difficulty == 0 (creating solved sudokus), if this is not wanted, specify a parameter!\n");
            }

            else if (!strcmp( argv[arguments], "--set-amount") ) {
                if (++arguments > argc) {
                    printf("ERROR: \"--set-amount didnt get a parameter\"\n");
                    return 3;
                }
                conflicts[AMOUNT]++;

                sudokus_amount = atoi(argv[arguments]);
                if ((int) sudokus_amount <= 0) {
                    printf("ERROR: got invalid value for \"--set-amount\"\n");
                    return 3;
                }
            }

            else if (!strcmp( argv[arguments], "--no-numbering")) {
                numbering = 0;
            }

            else if (!strcmp( argv[arguments], "--oneline")) {
                conflicts[ONELINE]++;
                print_mode = LINE_PRINTING;
            }

            else if (!strcmp (argv[arguments], "--block")) {
                conflicts[BLOCK]++;
                print_mode = BLOCK_PRINTING;
            }

            else {
                printf("ERROR: unknown argument: %s\n", argv[arguments]);
                return 3;
            }
        }

        // Check if conflict

        if (conflicts[APPEND] > 0 && conflicts[REPLACE] > 0) {
            printf("ERROR: got contradicting arguments \"--replace\" and \"--append\"\n");
            return 3;
        }
        if (conflicts[MAX_DIFF] > 1) {
            printf("ERROR: got contradicting parameters for \"--set-max-diff\"\n");
            return 3;
        }
        if (conflicts[AMOUNT] > 1) {
            printf("ERROR: got contradicting parameters for \"-set-amount\"\n");
            return 3;
        }

        if (fp != NULL && conflicts[APPEND] == 0 && conflicts[REPLACE == 0]) {
            printf("\nERROR: sudokus.txt already exists. use \"--append\" or \"--replace\" to specify what to do!\n");
            return 3;
        }

        if (conflicts[BLOCK] > 0 && conflicts[ONELINE] > 0) {
            printf("\nERROR: got contradicting parameters \"--block\" and \"--oneline\". Please use only ONE of these.\n");
            return 3;
        }

        // Conflict check ends here

        if (fp == NULL && conflicts[REPLACE] == 0) {
            fp = fopen("sudokus.txt","w"); // Create sudokus.txt if it doesn't exist
        }

    }

    else { // User prompting in terminal for parameters
        if (fp != NULL) {
            char ch;
            printf("sudokus.txt already exists in this directory. The creator will write content into this file. Is this ok? [y/n]? ");
            do
                ch = getchar();
            while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

            if (ch == 'n' || ch == 'N') {
                printf("File access denied, terminating program.\n");
                return 1;
            }
        }

        fclose(fp);
        fp = fopen("sudokus.txt","a");

        if (fp == NULL) {
            printf("Error opening sudokus.txt\n");
            return 1;
        }

        printf("\nHow many Sudokus should be created?: ");
        while (scanf("%d",&sudokus_amount) == 0) {
            printf("Invalid input! Please Enter a valid Number: ");
            while (getchar() != '\n');  //Flushing buffer
        }

        printf("\nHow should the sudokus be printed? In a 9x9 Block or in one Line? [b/o]? ");
        char ch;
        do
            ch = getchar();
        while (ch != 'b' && ch != 'B' && ch != 'l' && ch != 'L');

        if (ch == 'b' || ch == 'B') {
            print_mode = BLOCK_PRINTING;
        }
        else if (ch == 'l' || ch == 'L') {
            print_mode = LINE_PRINTING;
        }

    }

    // Startup code ends here

    srand(time(NULL));

    int sudokus_per_holes[81]= {0};

        failed_hole_numbers[55] = 0;
        clock_t start = clock();

        for (int i = 1; i <= sudokus_amount; i++) {
            printf("\r[");
            int progress_bar_elements = (float) i / sudokus_amount * PROGRESSBAR_WIDTH;
            int k;
            for (k = 0; k < progress_bar_elements; k++) {

                printf("=");
            }
            for (; k < PROGRESSBAR_WIDTH; k++) {
                printf(" ");
            }
            printf("]");
            printf(" [ %.2f%% ]",  i * 100.0f / sudokus_amount  );
            fflush(stdout);

            struct sudoku_struct sudoku  = {malloc(81 * sizeof(int)), {0} };

            if (sudoku.sudoku_puzzle == NULL) {
                printf("\nERROR: Could not allocate memory for sudoku, terminating\n");
                return 1;
            }

            //struct sudoku_struct sudoku_and_bitfield = create_sudoku(&sudoku, difficulty);
            int status = solve_sudoku_randomly(&sudoku,0);

            printf("%d\n",status);
            print_sudoku(sudoku.sudoku_puzzle,fp);
            for (int i = 0; i < 27; i++) {
                printf("\n%x",sudoku.bitfield_checks[i]);
            }
            printf("\n");

            return 0;

            /*
            if (sudoku_and_bitfield.sudoku_puzzle == NULL) {
                printf("\nError allocating memory for a sudoku\n");
                return 2;
            }

            if (print_mode == LINE_PRINTING) {
                for (int j = 0; j < 81; j++) {
                    fprintf(fp,"%d",sudoku_and_bitfield.sudoku_puzzle[j]);
                }
                if (numbering == 1) {
                    fprintf(fp," #%d",holes_created);
                }
                fprintf(fp,"\n");
            }

            else if (print_mode == BLOCK_PRINTING) {
                if (numbering == 1) {
                    fprintf(fp,"\n");
                    fprintf(fp," #%d",holes_created);
                }
                print_sudoku(sudoku_and_bitfield.sudoku_puzzle,fp);
                fprintf(fp,"_____________________________________");
            }
            free(sudoku_and_bitfield.sudoku_puzzle);

            sudokus_per_holes[holes_created]++;
            holes_created = 0;
        }

        printf("\n\nGenerated %d sudokus, Results:\n\n",sudokus_amount);
        for (int i = 0; i < 81; i++) {

            if (sudokus_per_holes[i] != 0) {
                printf("#Holes: %d   %-5d Sudokus\n",i,sudokus_per_holes[i]);
            }
        }

        printf("\nAnd took %lf seconds", ((double)clock() - start) / CLOCKS_PER_SEC);
        printf("\n= %lf seconds per created sudoku\n", ((double)clock() - start) / (sudokus_amount * CLOCKS_PER_SEC));

*/
        }    fclose(fp);
    return 0;
}

/*
int solve_sudoku(int sudoku[81], int square_index) {

    if (square_index == 81) {
        printf("  SOLVED!\n");
        return 0;
    }

    int x = square_index % 9;
    int y = square_index / 9;

    if (sudoku[y * 9 + x] == 0) {

        for (int i = 1; i <= 9; i++) {

            sudoku[y * 9 + x] = i;

            if (!validate( sudoku, square_index) ) {
                if (!solve_sudoku(sudoku, square_index + 1))
                    return 0;
            }
        }
        sudoku[y * 9 + x] = 0;
    }
    else {
        if (!solve_sudoku(sudoku, square_index + 1))
            return 0;
    }

    return 1;
}


int count_solutions(int sudoku[81], int square_index) { //TODO: find better order for holes to be checked

    int solutions_count = 0;

    if (square_index == 81) {
        return 1;
    }

    int x = square_index % 9;
    int y = square_index / 9;

    if (sudoku[ y * 9 + x ] == 0) {

        for (int i = 1; i <= 9; i++) {

            sudoku[y * 9 + x] = i;
            if (!validate( sudoku, square_index) ) {
                solutions_count += count_solutions(sudoku, square_index + 1);

                if (solutions_count >= 2)
                    break;
            }
        }
        sudoku[y * 9 + x] = 0;
    }

    else {
        solutions_count += count_solutions(sudoku, square_index + 1);
    }

    return solutions_count;
}

*/

int solve_sudoku_randomly(struct sudoku_struct* sudoku, int square_index) {

    if (square_index == 81) {
        //printf("  SOLVED!\n");
        return 0;
    }

    int x = square_index % 9;
    int y = square_index / 9;

    if (sudoku->sudoku_puzzle[y * 9 + x] == 0) {

        int order[9];
        for (int i = 0; i < 9; i++) {
            order[i] = i + 1;
        }

        for (int i = 8; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = order[i];
            order[i] = order[j];
            order[j] = temp;
        }

        int number_to_write_in;
        for (int i = 0; i < 9; i++) {

            number_to_write_in = order[i];

            sudoku->sudoku_puzzle[y * 9 + x] = number_to_write_in;

            if (!validate( *sudoku, square_index) ) {
                sudoku->bitfield_checks[x] |= (0x0001 << (number_to_write_in - 1));
                sudoku->bitfield_checks[9 + y] |= (0x0001 << (number_to_write_in - 1));
                sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] |= (0x0001 << (number_to_write_in - 1));

                if (!solve_sudoku_randomly(sudoku, square_index + 1))
                    return 0;
                else {
                    sudoku->bitfield_checks[x] &=  ~(0x0001 << (number_to_write_in - 1));
                    sudoku->bitfield_checks[9 + y] &=  ~(0x0001 << (number_to_write_in - 1));
                    sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] &= ~(0x0001 << (number_to_write_in - 1));
                }
            }
        }
        sudoku->sudoku_puzzle[y * 9 + x] = 0;

    }
    else {
        if (!solve_sudoku_randomly(sudoku, square_index + 1))
            return 0;
    }
    return 1;
}


int validate(struct sudoku_struct sudoku, int square_index) {

    int x = square_index % 9;
    int y = square_index / 9;

    int compare_value = sudoku.sudoku_puzzle[square_index];

    if ( ( (sudoku.bitfield_checks[x] >> (compare_value - 1 ) ) & 0x0001 ) == 1)
        return 1;

    if ( ( (sudoku.bitfield_checks[9 + y] >> (compare_value - 1 ) ) & 0x0001 ) == 1)
        return 1;

    if ( ( (sudoku.bitfield_checks[18 + x / 3 + y / 3 * 3] >> (compare_value - 1 ) ) & 0x0001 ) == 1)
        return 1;

    return 0;
}


void print_sudoku(int sudoku[81], FILE* fp) {

    fprintf(fp,"\n");
    for (int i = 0; i <9; i++) {
        if (i % 3 == 0) {
            fprintf(fp,"\n");
        }
        for (int j = 0; j <9; j++) {
            if (j % 3 == 0)
                fprintf(fp,"  ");
            fprintf(fp," %d ", sudoku[i * 9 + j]);

        }
        fprintf(fp,"\n");
    }
}


void print_sudoku_oneline(int sudoku[81] ) {

    for (int i = 0; i < 81; i++) {
        printf("%d",sudoku[i]);
    }
}

/*
struct sudoku_struct create_sudoku(struct sudoku_struct* sudoku, int difficulty){

    int order[81];
    for (int i = 0; i < 81; i++) {
        order[i] = i;
    }

    for (int i = 80; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }

    int failed_holes = 0;
    int hole_index;

    for (int i = 0; i < 81; i++) {
        sudoku->sudoku_puzzle[i] = 0;
    }

    solve_sudoku_randomly(sudoku,0);

    for (int i = 0; i < difficulty; i++) {
        hole_index = order[i];


        int removed_value = sudoku->sudoku_puzzle[hole_index];
        sudoku->sudoku_puzzle[hole_index] = 0;

        if (count_solutions(sudoku->sudoku_puzzle,0) > 1) {
            failed_holes++;
            sudoku->sudoku_puzzle[hole_index] = removed_value;
            if (difficulty < 80)
                difficulty++;
        }
    }
    holes_created = difficulty - failed_holes;
    return *sudoku;
}
*/

