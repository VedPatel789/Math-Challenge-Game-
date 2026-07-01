
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    int score;
    int correct;
    int wrong;
    int total;
} Player;

Player p;

int lives = 3;
int streak = 0;

int getRandom(int level) {
    if (level == 1) return rand() % 10 + 1;
    if (level == 2) return rand() % 50 + 1;
    if (level == 3) return rand() % 100 + 1;
    return rand() % 500 + 1;
}

char randomOp() {
    int r = rand() % 3;
    if (r == 0) return '+';
    if (r == 1) return '-';
    return '*';
}

int calculate(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    return a * b;
}

void saveScore() {
    FILE *fp = fopen("scores.txt", "a");
    if (fp == NULL) return;

    fprintf(fp, "%s %d %d\n", p.name, p.score, p.correct);
    fclose(fp);
}

void showLeaderboard() {
    FILE *fp = fopen("scores.txt", "r");

    printf("\nLEADERBOARD\n");
    printf("----------------------\n");

    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    char name[MAX_NAME];
    int score, correct;

    while (fscanf(fp, "%s %d %d", name, &score, &correct) != EOF) {
        printf("%s  Score:%d  Correct:%d\n", name, score, correct);
    }

    fclose(fp);
}

void showRank() {
    printf("\nFINAL RANK: ");

    if (p.score >= 200) printf("GENIUS\n");
    else if (p.score >= 120) printf("EXPERT\n");
    else if (p.score >= 70) printf("SKILLED\n");
    else printf("BEGINNER\n");
}

int askQuestion(int level, int mode, int qno) {
    int a = getRandom(level);
    int b = getRandom(level);
    char op;

    if (mode == 4) op = randomOp();
    else if (mode == 1) op = '+';
    else if (mode == 2) op = '-';
    else op = '*';

    int correct = calculate(a, b, op);
    int answer;

    printf("\nQuestion %d\n", qno);
    printf("Solve: %d %c %d\n", a, op, b);
    printf("Enter answer (-1 to exit): ");
    scanf("%d", &answer);

    // EXIT AFTER EVERY QUESTION
    if (answer == -1) {
        printf("Exiting current game session...\n");
        return -1;
    }

    p.total++;

    if (answer == correct) {
        printf("Correct\n");

        int points = 10;

        streak++;
        if (streak % 3 == 0) points += 10;

        p.score += points;
        p.correct++;

    } else {
        printf("Wrong. Correct answer: %d\n", correct);
        p.wrong++;
        lives--;
        streak = 0;
    }

    printf("Score: %d | Lives: %d | Streak: %d\n",
           p.score, lives, streak);

    return 0;
}

void playGame(int level) {
    int mode, q;

    printf("\nSelect Mode\n");
    printf("1 Add  2 Sub  3 Mul  4 Mixed  0 Exit\n");
    printf("Choice: ");
    scanf("%d", &mode);

    if (mode == 0) return;

    printf("Enter number of questions (0 to exit): ");
    scanf("%d", &q);

    if (q == 0) return;

    for (int i = 1; i <= q && lives > 0; i++) {

        int status = askQuestion(level, mode, i);

        if (status == -1) {
            printf("Game stopped by user.\n");
            break;
        }

        if (lives <= 0) {
            printf("No lives left.\n");
            break;
        }
    }

    float acc = (p.total > 0) ?
        ((float)p.correct / p.total) * 100 : 0;

    printf("\nGAME SUMMARY\n");
    printf("Score: %d\n", p.score);
    printf("Correct: %d\n", p.correct);
    printf("Wrong: %d\n", p.wrong);
    printf("Accuracy: %.2f%%\n", acc);

    showRank();
    saveScore();
}

void menu() {
    printf("\nMAIN MENU\n");
    printf("1 Play Game\n");
    printf("2 Leaderboard\n");
    printf("3 Exit\n");
    printf("Choice: ");
}

int main() {
    srand(time(NULL));

    printf("Enter Player Name: ");
    scanf("%s", p.name);

    int choice;

    while (1) {
        menu();
        scanf("%d", &choice);

        if (choice == 3) {
            printf("Exiting game...\n");
            break;
        }

        if (choice == 2) {
            showLeaderboard();
            continue;
        }

        if (choice == 1) {
            int level;

            printf("\nSelect Difficulty\n");
            printf("1 Easy\n2 Medium\n3 Hard\n4 Extreme\n0 Back\n");
            printf("Choice: ");
            scanf("%d", &level);

            if (level == 0) continue;

            playGame(level);
        }
    }

    printf("Thank you for playing\n");
    return 0;
}