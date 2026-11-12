#include <stdlib.h>
#include <string.h>

static const char* letters[10] = {
    "",     // 0
    "",     // 1
    "abc",  // 2
    "def",  // 3
    "ghi",  // 4
    "jkl",  // 5
    "mno",  // 6
    "pqrs", // 7
    "tuv",  // 8
    "wxyz"  // 9
};

static char** traverse(const char* digits, const int digit_length, char** combs, int* combs_idx, char comb[], const int comb_idx) {
    if (digit_length == comb_idx) {
        char* copied_comb = malloc(sizeof(char) * (digit_length + 1));
        strcpy(copied_comb, comb);
        combs[*combs_idx] = copied_comb;
        (*combs_idx)++;
        return combs;
    }
    const char* word = letters[digits[comb_idx] - '0'];
    const int word_length = (int) strlen(word);
    for (int i = 0; i < word_length; i++) {
        comb[comb_idx] = word[i];
        traverse(digits, digit_length, combs, combs_idx, comb, comb_idx + 1);
    }
    return combs;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** letterCombinations(char* digits, int* returnSize) {
    const int length = (int) strlen(digits);
    int combs_length = 1;
    for (int i = 0; i < length; i++) {
        combs_length *= (int) strlen(letters[digits[i] - '0']);
    }
    *returnSize = combs_length;
    char comb[length + 1];
    comb[length] = '\0';
    int combs_idx = 0;
    return traverse(digits, length, malloc(sizeof(char*) * combs_length), &combs_idx, comb, 0);
}