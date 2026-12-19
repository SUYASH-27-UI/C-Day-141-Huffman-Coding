
#include <stdio.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_NODES (2 * MAX_CHARS)
#define MAX_TEXT 1000

typedef struct {
    char character;
    int frequency;
    int left;
    int right;
    int active;
} Node;

Node nodes[MAX_NODES];
char codes[MAX_CHARS][MAX_CHARS];

int nodeCount = 0;

int findMinimum() {
    int minimum = -1;

    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].active &&
            (minimum == -1 ||
             nodes[i].frequency < nodes[minimum].frequency)) {
            minimum = i;
        }
    }

    return minimum;
}

void generateCodes(int index, char path[], int depth) {
    if (nodes[index].left == -1 &&
        nodes[index].right == -1) {

        if (depth == 0) {
            path[depth++] = '0';
        }

        path[depth] = '\0';

        strcpy(codes[(unsigned char)nodes[index].character], path);
        return;
    }

    if (nodes[index].left != -1) {
        path[depth] = '0';
        generateCodes(nodes[index].left, path, depth + 1);
    }

    if (nodes[index].right != -1) {
        path[depth] = '1';
        generateCodes(nodes[index].right, path, depth + 1);
    }
}

int main() {
    char text[MAX_TEXT];
    int frequency[MAX_CHARS] = {0};

    printf("Enter text to compress: ");

    if (fgets(text, sizeof(text), stdin) == NULL) {
        printf("Input error.\n");
        return 1;
    }

    text[strcspn(text, "\n")] = '\0';

    int length = (int)strlen(text);

    if (length == 0) {
        printf("Empty text cannot be compressed.\n");
        return 1;
    }

    // Count character frequencies
    for (int i = 0; i < length; i++) {
        frequency[(unsigned char)text[i]]++;
    }

    // Create leaf nodes
    for (int i = 0; i < MAX_CHARS; i++) {
        if (frequency[i] > 0) {
            nodes[nodeCount].character = (char)i;
            nodes[nodeCount].frequency = frequency[i];
            nodes[nodeCount].left = -1;
            nodes[nodeCount].right = -1;
            nodes[nodeCount].active = 1;

            nodeCount++;
        }
    }

    // Build Huffman tree
    while (1) {
        int first = findMinimum();

        if (first == -1) {
            break;
        }

        nodes[first].active = 0;

        int second = findMinimum();

        if (second == -1) {
            nodes[first].active = 1;
            break;
        }

        nodes[second].active = 0;

        nodes[nodeCount].character = '\0';
        nodes[nodeCount].frequency =
            nodes[first].frequency + nodes[second].frequency;

        nodes[nodeCount].left = first;
        nodes[nodeCount].right = second;
        nodes[nodeCount].active = 1;

        nodeCount++;
    }

    // Generate Huffman codes
    char path[MAX_CHARS];
    int root = nodeCount - 1;

    generateCodes(root, path, 0);

    printf("\n===== HUFFMAN CODES =====\n");
    printf("Character\tFrequency\tCode\n");

    for (int i = 0; i < MAX_CHARS; i++) {
        if (frequency[i] > 0) {
            char display = (i == ' ') ? '_' : (char)i;

            printf("%c\t\t%d\t\t%s\n",
                   display, frequency[i], codes[i]);
        }
    }

    // Encode original text
    printf("\nEncoded Text:\n");

    for (int i = 0; i < length; i++) {
        printf("%s", codes[(unsigned char)text[i]]);
    }

    printf("\n");

    return 0;
}
