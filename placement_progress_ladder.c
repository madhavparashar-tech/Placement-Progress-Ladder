#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Question {
    int id, ans, topic;
    char q[70];
    char opt[4][26];
};

char topics[9][12] = {
    "Basics", "Decisions", "Loops", "Functions", "Recursion",
    "Arrays", "Strings", "Structures", "Memory"
};

int stats[9][2];

struct Question bank[18] = {
    {1, 2, 0, "Which data type stores a single character?", {"int", "float", "char", "string"}},
    {2, 1, 0, "In C, the value of 7 / 2 (both int) is:", {"3.5", "3", "4", "2"}},
    {3, 0, 1, "Which statement picks one case from fixed choices?", {"switch", "for", "while", "break"}},
    {4, 1, 1, "Which operator is true only if BOTH conditions are true?", {"||", "&&", "!", "=="}},
    {5, 2, 2, "Which loop always runs its body at least once?", {"for", "while", "do...while", "none"}},
    {6, 1, 2, "What does 'continue' do inside a loop?", {"exits the loop", "skips to next round", "ends the program", "restarts the loop"}},
    {7, 0, 3, "In pass by value, the function receives:", {"a copy", "the address", "the original", "nothing"}},
    {8, 1, 3, "To change the caller's variable, pass its:", {"value", "address", "name", "type"}},
    {9, 1, 4, "Every recursive function needs a:", {"loop", "base case", "array", "pointer"}},
    {10, 1, 4, "The value of factorial(4) is:", {"12", "24", "10", "16"}},
    {11, 1, 5, "For int a[5], the last valid index is:", {"5", "4", "6", "3"}},
    {12, 1, 5, "How many elements does int a[2][3] hold?", {"5", "6", "8", "9"}},
    {13, 0, 6, "Which function gives the length of a string?", {"strlen", "strcmp", "strcpy", "strcat"}},
    {14, 1, 6, "A C string always ends with:", {"'\\n'", "'\\0'", "a space", "a dot"}},
    {15, 1, 7, "Operator to access a member through a struct pointer:", {".", "->", "&", "*"}},
    {16, 1, 7, "A structure can group members of:", {"one type only", "different types", "only int", "only char"}},
    {17, 0, 8, "Which function allocates memory at runtime?", {"malloc", "fopen", "strlen", "scanf"}},
    {18, 1, 8, "Which function releases dynamic memory?", {"delete", "free", "remove", "fclose"}}
};

int selected(int i, int topic) {
    if (topic == -1) return bank[i].id % 2 == 1;
    return bank[i].topic == topic;
}

int findTopic(char name[]) {
    for (int i = 0; i < 9; i++)
        if (strcmp(topics[i], name) == 0) return i;
    return -1;
}

int findQuestion(int lo, int hi, int id) {
    if (lo > hi) return -1;
    int mid = (lo + hi) / 2;
    if (bank[mid].id == id) return mid;
    if (bank[mid].id < id) return findQuestion(mid + 1, hi, id);
    return findQuestion(lo, mid - 1, id);
}

void drawBar(int n) {
    if (n <= 0) return;
    printf("#");
    drawBar(n - 1);
}

void showQuestion(struct Question q) {
    printf("\n[%s] Q%d. %s\n", topics[q.topic], q.id, q.q);
    for (int i = 0; i < 4; i++)
        printf(" %c) %s\n", 'A' + i, q.opt[i]);
}

int askQuestion(struct Question *q) {
    char ch;
    showQuestion(*q);
    printf("Your answer (A-D): ");

    while (1) {
        scanf(" %c", &ch);
        if (ch >= 'a' && ch <= 'd') ch = ch - 'a' + 'A';
        if (ch >= 'A' && ch <= 'D') break;
        printf("Please choose A, B, C or D: ");
    }

    stats[q->topic][0]++;
    if (ch - 'A' == q->ans) {
        stats[q->topic][1]++;
        return 1;
    }

    printf("Wrong! Correct answer: %c) %s\n", 'A' + q->ans, q->opt[q->ans]);
    return 0;
}

void report(int pos) {
    int order[9], used = 0;

    for (int i = 0; i < 9; i++) {
        if (stats[i][0] == 0) continue;
        order[used] = i;
        used++;
    }

    for (int i = 0; i < used - 1; i++)
        for (int j = 0; j < used - i - 1; j++) {
            int a = order[j], b = order[j + 1];
            if (stats[a][1] * stats[b][0] > stats[b][1] * stats[a][0]) {
                order[j] = b;
                order[j + 1] = a;
            }
        }

    printf("\n===== PLACEMENT REPORT =====\n");
    for (int i = 0; i < used; i++) {
        int t = order[i], pct = stats[t][1] * 100 / stats[t][0];
        printf("%-11s %d/%d %3d%% ", topics[t], stats[t][1], stats[t][0], pct);
        drawBar(pct / 10);
        printf("\n");
    }

    printf("Ladder position: %d/100 - ", pos);
    if (pos >= 60) printf("PLACED! Offer letter in hand.\n");
    else if (pos >= 30) printf("Interview round. Keep practicing.\n");
    else printf("Back to basics. Revise and retry.\n");

    printf("Revise first: %s\n", topics[order[0]]);
}

void play(int topic) {
    int n = 0, asked = 0, pos = 0, missed = 0, step;
    int *wrong = (int *)calloc(18, sizeof(int)); /* zero-filled flags */

    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 2; j++)
            stats[i][j] = 0;

    for (int i = 0; i < 18; i++)
        if (selected(i, topic)) n++;

    step = 100 / n;

    for (int i = 0; i < 18; i++) {
        if (!selected(i, topic)) continue;

        asked++;
        printf("\n--- Question %d of %d | Ladder position: %d/100 ---", asked, n, pos);

        if (askQuestion(&bank[i])) {
            pos = pos + step;
            printf("Correct! You climb up.\n");
        } else {
            wrong[i] = 1;
            missed++;
            pos = pos - 5;
            if (pos < 0) pos = 0;
        }
    }

    report(pos);

    if (missed > 0) {
        printf("\nQuestions to revise:\n");
        for (int i = 0; i < 18; i++)
            if (wrong[i])
                printf("Q%d. %s -> %s\n", bank[i].id, bank[i].q,
                       bank[i].opt[bank[i].ans]);
    }

    free(wrong);
}

void practice(void) {
    char name[12];
    int t;

    printf("Topics: ");
    for (int i = 0; i < 9; i++)
        printf("%s ", topics[i]);

    printf("\nType a topic name: ");
    scanf("%11s", name);

    t = findTopic(name);
    if (t == -1) printf("Topic not found (names are case-sensitive).\n");
    else play(t);
}

void lookup(void) {
    int id = 0, i;

    printf("Question number (1-18): ");
    scanf("%d", &id);

    i = findQuestion(0, 17, id);
    if (i == -1) printf("No such question.\n");
    else printf("\n%s\nAnswer: %s\n", bank[i].q, bank[i].opt[bank[i].ans]);
}

int main(void) {
    char choice;

    do {
        printf("\n=== PLACEMENT LADDER ===\n1. Quick ladder (9 questions, one per topic)\n");
        printf("2. Practice one topic\n3. Look up a question's answer\n4. Exit\nEnter your choice: ");

        scanf(" %c", &choice);

        switch (choice) {
            case '1': play(-1); break;
            case '2': practice(); break;
            case '3': lookup(); break;
            case '4': printf("Keep practicing. All the best for your placements!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != '4');

    return 0;
}
