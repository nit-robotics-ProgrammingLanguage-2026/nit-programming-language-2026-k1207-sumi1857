#include <stdio.h>
#include <string.h>

#define SIZE 10
#define EMPTY -1
#define DELETED -2

int main(void)
{
    int table[SIZE];
    for (int i = 0; i < SIZE; i++) table[i] = EMPTY;

    int q;
    if (scanf("%d", &q) != 1) return 0;

    /* TODO: insert / delete / find をオープンアドレス法(削除フラグ -2)で処理する */
    for (int i = 0; i < q; i++)
    {
        char command[20];
        int key;

        if (scanf("%19s %d", command, &key) != 2) return 0;
        int h = key % SIZE;

        if (strcmp(command, "insert") == 0)
        {
            int first_deleted = -1;

            for (int step = 0; step < SIZE; step++)
            {
                int pos = (h + step) % SIZE;
                if (table[pos] == key) {
                    break;
                }
                if (table[pos] == DELETED && first_deleted == -1) {
                    first_deleted = pos;
                }

                if (table[pos] == EMPTY)
                {
                    if (first_deleted != -1) {
                        table[first_deleted] = key;
                    } else {
                        table[pos] = key;
                    }
                    first_deleted = -1;
                    break;
                }
            }

            if (first_deleted != -1) {
                table[first_deleted] = key;
            }
        }

        else if (strcmp(command, "delete") == 0)
        {
            for (int step = 0; step < SIZE; step++)
            {
                int pos = (h + step) % SIZE;

                if (table[pos] == EMPTY) {
                    break;
                }

                if (table[pos] == key)
                {
                    table[pos] = DELETED;
                    break;
                }
            }
        }

        else if (strcmp(command, "find") == 0)
        {
            int found = 0;

            for (int step = 0; step < SIZE; step++)
            {
                int pos = (h + step) % SIZE;

                if (table[pos] == EMPTY) {
                    break;
                }

                if (table[pos] == key)
                {
                    found = 1;
                    break;
                }
            }

            if (found) {
                printf("FOUND\n");
            } else {
                printf("NOT_FOUND\n");
            }
        }
    }

    return 0;
}
