
#include <stdio.h>
#include <stdbool.h>

#define SIZE 101

typedef struct {
    int data[SIZE];
    bool occupied[SIZE];
    bool deleted[SIZE];
    int count;
} HashSet;

void init(HashSet *set)
{
    set->count = 0;

    for (int i = 0; i < SIZE; i++) {
        set->occupied[i] = false;
        set->deleted[i] = false;
    }
}

int hash(int value)
{
    unsigned int x = (unsigned int)value;
    return (int)(x % SIZE);
}

bool contains(HashSet *set, int value)
{
    int index = hash(value);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (!set->occupied[pos] && !set->deleted[pos])
            return false;

        if (set->occupied[pos] && set->data[pos] == value)
            return true;
    }

    return false;
}

bool insert(HashSet *set, int value)
{
    if (contains(set, value))
        return false;

    if (set->count == SIZE)
        return false;

    int index = hash(value);
    int deletedPos = -1;

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (set->deleted[pos] && deletedPos == -1)
            deletedPos = pos;

        if (!set->occupied[pos] && !set->deleted[pos]) {
            if (deletedPos != -1)
                pos = deletedPos;

            set->data[pos] = value;
            set->occupied[pos] = true;
            set->deleted[pos] = false;
            set->count++;

            return true;
        }
    }

    if (deletedPos != -1) {
        set->data[deletedPos] = value;
        set->occupied[deletedPos] = true;
        set->deleted[deletedPos] = false;
        set->count++;

        return true;
    }

    return false;
}

bool removeValue(HashSet *set, int value)
{
    int index = hash(value);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (!set->occupied[pos] && !set->deleted[pos])
            return false;

        if (set->occupied[pos] && set->data[pos] == value) {
            set->occupied[pos] = false;
            set->deleted[pos] = true;
            set->count--;
            return true;
        }
    }

    return false;
}

void display(HashSet *set)
{
    printf("Set : ");

    for (int i = 0; i < SIZE; i++) {
        if (set->occupied[i])
            printf("%d ", set->data[i]);
    }

    printf("\n");
}

int main(void)
{
    HashSet set;
    init(&set);

    insert(&set, 10);
    insert(&set, 20);
    insert(&set, 30);
    insert(&set, 20);  // Duplicate ignored

    display(&set);
    printf("Contains 20: %s\n", contains(&set, 20) ? "Yes" : "No");
    removeValue(&set, 20);
    printf("Contains 20 after removal: %s\n", contains(&set, 20) ? "Yes" : "No");
    display(&set);

    return 0;
}
