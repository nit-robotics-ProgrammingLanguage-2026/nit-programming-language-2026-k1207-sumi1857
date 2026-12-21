/* TODO: 仕様を AI に渡して生成したプログラムをここに保存してください */
#include <stdio.h>
#include <string.h>

#define SIZE 10
#define EMPTY -1
#define DELETED -2

int table[SIZE];

int search(int key)
{
    int h = key % SIZE;

    for (int i = 0; i < SIZE; i++)
    {
        int pos = (h + i) % SIZE;

        if (table[pos] == key) return pos;
        if (table[pos] == EMPTY) return -1;
    }

    return -1;
}

void insert(int key)
{
    if (search(key) != -1) return;

    int h = key % SIZE;

    for (int i = 0; i < SIZE; i++)
    {
        int pos = (h + i) % SIZE;

        if (table[pos] == EMPTY || table[pos] == DELETED)
        {
            table[pos] = key;
            return;
        }
    }
}

void delete_key(int key)
{
    int pos = search(key);

    if (pos != -1) {
        table[pos] = DELETED;
    }
}

int main(void)
{
    for (int i = 0; i < SIZE; i++) {
        table[i] = EMPTY;
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;

    for (int i = 0; i < q; i++)
    {
        char command[20];
        int key;

        if (scanf("%19s %d", command, &key) != 2) return 0;

        if (strcmp(command, "insert") == 0) {
            insert(key);
        }
        else if (strcmp(command, "delete") == 0) {
            delete_key(key);
        }
        else if (strcmp(command, "find") == 0)
        {
            if (search(key) != -1) {
                printf("FOUND\n");
            } else {
                printf("NOT_FOUND\n");
            }
        }
    }

    return 0;
}
