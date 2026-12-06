#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdint.h>

#define PROGRESSBAR_WIDTH 20 // Amount of characters printed in a progressbar
#define BLOCK_PRINTING 1
#define LINE_PRINTING 0


struct sudoku_struct {
    int sudoku_puzzle[81];
    uint16_t bitfield_checks[27];
};

int solve_sudoku(struct sudoku_struct* sudoku, int square_index);

int count_solutions_help(struct sudoku_struct* sudoku);

int solve_sudoku_randomly(struct sudoku_struct* sudoku, int square_index);

int count_solutions(struct sudoku_struct sudoku, int square_index);

int validate(struct sudoku_struct* sudoku, int square_index);

void print_sudoku(int sudoku[81], FILE* fp);

void print_sudoku_oneline(int sudoku[81]);

void create_sudoku(struct sudoku_struct* sudoku,int difficulty);

int edit_sudoku(struct sudoku_struct* sudoku, int square_index, int value);

int count_set_bits(uint16_t num);

int read_parameters(int argc, char* argv[]);

int failed_hole_numbers[81] = {0}; //TODO Make nicer
int holes_created = 0;

FILE* fp;
unsigned int sudokus_amount = 50;
int difficulty = 81;
int print_time_stamps = 0;

int numbering = 1; // determines whether #XX follows sudokus
int print_mode = LINE_PRINTING;

int main(int argc, char *argv[]) {

    fp = fopen("sudokus.txt","r");

    int init_status = read_parameters(argc, argv);
    if (init_status == 1) // -h flag
        return 0;
    if (init_status)
        return init_status;

    srand(time(NULL));

    int sudokus_per_holes[81]= {0};

    //failed_hole_numbers[55] = 0;
    clock_t start = clock();

    int time_groups[41] = {};

    for (int i = 1; i <= sudokus_amount; i++) {

        // Progressbar Code starts here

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


        // Progressbar Code ends here

        struct sudoku_struct sudoku  = {.bitfield_checks = {0} };

        if (print_time_stamps) {
            time_t sudoku_timee = clock();
            create_sudoku(&sudoku, difficulty);
            sudoku_timee = clock() - sudoku_timee;
            double sudoku_time = (double) sudoku_timee / CLOCKS_PER_SEC;

            for (int time_interval = 1; time_interval <= 9; time_interval++) {
                if (  sudoku_time < 0.001 * time_interval)
                    time_groups[time_interval]++;
            }
            for (int time_interval = 1; time_interval <= 9; time_interval++) {
                if ( sudoku_time < 0.01 * time_interval)
                    time_groups[time_interval + 9]++;
            }
            for (int time_interval = 1; time_interval <= 9; time_interval++) {
                if ( sudoku_time < 0.1 * time_interval)
                    time_groups[time_interval + 18]++;
            }
            for (int time_interval = 1; time_interval <= 9; time_interval++) {
                if ( sudoku_time < 1.0 * time_interval)
                    time_groups[time_interval + 27]++;
            }
        }

        else
            create_sudoku(&sudoku, difficulty);

        if (print_mode == LINE_PRINTING) {
            for (int j = 0; j < 81; j++) {
                fprintf(fp,"%d",sudoku.sudoku_puzzle[j]);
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
            print_sudoku(sudoku.sudoku_puzzle,fp);
            fprintf(fp,"_____________________________________");
        }
        sudokus_per_holes[holes_created]++;
        holes_created = 0;


    }


    printf("\n\nGenerated %d sudokus, Results:\n\n",sudokus_amount);
    for (int i = 0; i < 81; i++) {

        if (sudokus_per_holes[i] != 0) {
            printf("#Holes: %d   %-5d Sudokus\n",i,sudokus_per_holes[i]);
        }
    }

    time_t end = clock();
    printf("\nAnd took %lf seconds", ((double)end - start) / CLOCKS_PER_SEC);
    printf("\n= %lf seconds per created sudoku\n", ((double)end - start) / (sudokus_amount * CLOCKS_PER_SEC));


    if (print_time_stamps) {
        for (int time_interval = 1; time_interval <= 9; time_interval++) {
            printf("\n... %5.3f seconds: %11g%%   ", 0.001 * time_interval, (time_groups[time_interval] - time_groups[time_interval - 1] )/ (double)sudokus_amount * 100);
           // printf("Time consumed: %8.5g%%", (time_groups[time_interval] - time_groups[time_interval - 1]) * 0.001 * (time_interval) / ((double)end / CLOCKS_PER_SEC) * 100);
            if (time_groups[time_interval] == sudokus_amount)
                break;
        }
        for (int time_interval = 10; time_interval <= 18; time_interval++) {
            printf("\n... %5.3f seconds: %11g%%   ", 0.01 * (time_interval - 9), (time_groups[time_interval] - time_groups[time_interval - 1] )/ (double)sudokus_amount * 100);
           // printf("Time consumed: %8.5g%%", (time_groups[time_interval] - time_groups[time_interval - 1]) * 0.01 * (time_interval - 9) / ((double)end / CLOCKS_PER_SEC) * 100);
            if (time_groups[time_interval] == sudokus_amount)
                break;
        }
        for (int time_interval = 19; time_interval <= 27; time_interval++) {
            printf("\n... %5.3f seconds: %11g%%   ", 0.1 * (time_interval - 18), (time_groups[time_interval] - time_groups[time_interval - 1] )/ (double)sudokus_amount * 100);
           // printf("Time consumed: %8.5g%%", (time_groups[time_interval] - time_groups[time_interval - 1]) * 0.1 * (time_interval - 18) / ((double)end / CLOCKS_PER_SEC) * 100);
            if (time_groups[time_interval] == sudokus_amount)
                break;
        }
        for (int time_interval = 28; time_interval <= 36; time_interval++) {
            printf("\n... %5.3f seconds: %11g%%   ", 1.0 * (time_interval - 27), (time_groups[time_interval] - time_groups[time_interval - 1] )/ (double)sudokus_amount * 100);
           // printf("Time consumed: %8.5g%%", (time_groups[time_interval] - time_groups[time_interval - 1]) * 1.0 * (time_interval - 27) / ((double)end / CLOCKS_PER_SEC) * 100);
            if (time_groups[time_interval] == sudokus_amount)
                break;
        }
        printf("\n");
    }

    fclose(fp);
    return 0;
}


int solve_sudoku(struct sudoku_struct* sudoku, int square_index) {

    if (square_index == 81) {
        printf("  SOLVED!\n");
        return 0;
    }

    int x = square_index % 9;
    int y = square_index / 9;

    if (sudoku->sudoku_puzzle[y * 9 + x] == 0) {

        for (int i = 1; i <= 9; i++) {

            sudoku->sudoku_puzzle[y * 9 + x] = i;

            if (!validate( sudoku, square_index) ) {
                if (!solve_sudoku(sudoku, square_index + 1))
                    return 0;
            }
        }
        sudoku->sudoku_puzzle[y * 9 + x] = 0;
    }
    else {
        if (!solve_sudoku(sudoku, square_index + 1))
            return 0;
    }

    return 1;
}

int count_solutions_help(struct sudoku_struct* sudoku) {

    int solutions_count = 0;

    int least_candidates = 10;
    int least_candidates_index = -1;

    for (int sudoku_index = 0; sudoku_index < 81; sudoku_index++) {

        if (sudoku->sudoku_puzzle[sudoku_index] != 0)
            continue;

        int x = sudoku_index % 9;
        int y = sudoku_index / 9;

        uint16_t allowed_number = ( sudoku->bitfield_checks[x] |
                                    sudoku->bitfield_checks[9 + y] |
                                    sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] );

        if ( 9 - count_set_bits(allowed_number) < least_candidates ) {
            least_candidates = 9 - count_set_bits(allowed_number);
            least_candidates_index = sudoku_index;
        }
    }

    if (least_candidates_index == -1) // sudoku solved
        return 1;


    if (sudoku->sudoku_puzzle[ least_candidates_index ] == 0) {

        for (int i = 1; i <= 9; i++) {

            if (!edit_sudoku(sudoku, least_candidates_index, i)) {

                solutions_count += count_solutions_help(sudoku);

                if ( solutions_count > 1)
                    return 2;

                edit_sudoku(sudoku,least_candidates_index,0);

            }
        }
    }

    else {
        solutions_count += count_solutions_help(sudoku);
        if (solutions_count > 1)
            return 2;
    }

    return solutions_count;
}


int count_solutions(struct sudoku_struct sudoku, int square_index) {

    return count_solutions_help(&sudoku);
}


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

        for (int i = 0; i < 9; i++) {

            if (!edit_sudoku(sudoku,square_index,order[i])) {

                if (!solve_sudoku_randomly(sudoku, square_index + 1))
                    return 0;
                else {
                    edit_sudoku(sudoku, square_index,0);
                }
            }
        }
    }
    else {
        if (!solve_sudoku_randomly(sudoku, square_index + 1))
            return 0;
    }
    return 1;
}


int validate(struct sudoku_struct* sudoku, int square_index) {

    int x = square_index % 9;
    int y = square_index / 9;

    int compare_value = sudoku->sudoku_puzzle[square_index];

    if ( ( (sudoku->bitfield_checks[x] >> (compare_value - 1 ) ) & 0x0001 ) == 1)
        return 1;

    if ( ( (sudoku->bitfield_checks[9 + y] >> (compare_value - 1 ) ) & 0x0001 ) == 1)
        return 1;

    if ( ( (sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] >> (compare_value - 1 ) ) & 0x0001 ) == 1)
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

void create_sudoku(struct sudoku_struct* sudoku, int difficulty){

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
        edit_sudoku(sudoku,hole_index,0);

        if (count_solutions(*sudoku,0) > 1) {
            failed_holes++;
            edit_sudoku(sudoku,hole_index,removed_value);

            if (difficulty < 80)
                difficulty++;
        }

    }
    holes_created = difficulty - failed_holes;
}

int edit_sudoku(struct sudoku_struct* sudoku, int square_index, int value) {

    int x = square_index % 9;
    int y = square_index / 9;

    if (value != 0) {

       uint16_t temp = sudoku->bitfield_checks[x] |
                        sudoku->bitfield_checks[9 + y] |
                        sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3];

        if (temp >> (value - 1) & 0x0001)
            return 1;

       /* if ( ( (sudoku->bitfield_checks[x] >> (value - 1 ) ) & 0x0001 ) == 1)
            return 1;

        if ( ( (sudoku->bitfield_checks[9 + y] >> (value - 1 ) ) & 0x0001 ) == 1)
            return 1;

        if ( ( (sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] >> (value - 1 ) ) & 0x0001 ) == 1)
            return 1;*/

        sudoku->sudoku_puzzle[square_index] = value;
        sudoku->bitfield_checks[x] |= (0x0001 << (value - 1));
        sudoku->bitfield_checks[9 + y] |= (0x0001 << (value - 1));
        sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] |= (0x0001 << (value - 1));
    }

    else {
        int temp = sudoku->sudoku_puzzle[square_index];
        sudoku->sudoku_puzzle[square_index] = 0;
        sudoku->bitfield_checks[x] &=  ~(0x0001 << (temp - 1));
        sudoku->bitfield_checks[9 + y] &=  ~(0x0001 << (temp - 1));
        sudoku->bitfield_checks[18 + x / 3 + y / 3 * 3] &= ~(0x0001 << (temp - 1));
    }
    return 0;
}

int count_set_bits(uint16_t num)
{
    int count = 0;
    while (num) {
        num &= (num - 1);
        count++;
    }
    return count;
}

int read_parameters(int argc, char* argv[]) {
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
                printf("\nUsage:\n ./sudoku_creator [Flags,...]\n"
                       "If no flags are given, the program will ask the user for the desired parameters (like difficulty and amount) using terminal inputs.\n"
                       "\nFlags\n"
                       "\n"
                       "if sudokus.txt already exists, specify ONE of:\n"
                       "--append : append sudokus.txt.\n"
                       "--replace : delete contents of sudokus.txt.\n"
                       "\n"
                       "\nConfigure Sudokus\n"
                       "--set-max-diff [VALUE] : sets how many numbers the creator tries to remove. Accepts nonnegative integers and truncates them to 81 if too big. (Default: 81)\n"
                       "--set-amount [VALUE] : sets how many sudokus should be created. Accepts nonnegative integers. (Default: 50)\n"
                       "\n"
                       "\n"
                       "Configure Output\n"
                       "--no-numbering : Disables the #XX after the sudokus in sudokus.txt, which stores the difficulty of a sudoku.\n"
                       "--oneline : prints sudokus in one line\n"
                       "--block : prints sudokus in a 9x9 grid\n"
                       "--print-times : prints more detailed information about sudoku creating times\n"
                       "\n"
                       "--help or -h : lists all Flags\n"
                       "");
                return 1;
            }

            else if (!strcmp( argv[arguments], "--set-max-diff") ) {
                if (++arguments >= argc) {
                    printf("ERROR: \"--set-max-diff didnt get a parameter\"\n");
                    return 3;
                }

                conflicts[MAX_DIFF]++;

                difficulty = atoi(argv[arguments]);
                if ( difficulty < 0) {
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
                if (++arguments >= argc) {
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

            else if (!strcmp (argv[arguments], "--print-times")) {
                print_time_stamps = 1;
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

        printf("\nHow should the sudokus be printed? In a 9x9 Block or in one Line? [b/l]? ");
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

    return 0;

}
