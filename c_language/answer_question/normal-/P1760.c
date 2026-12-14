#include <stdio.h>

int main(){
    int n = 0;
    scanf("%d", &n);
    if (n <= 0) {
        printf("0");
        return 0;
    }
    int num[100000] = {0};
    num[0] = 1;
    int length = 1;
    for (int i = 0; i < n; i++) {
        int carry = 0;
        for (int j = 0; j < length; j++) {
            int memory = num[j] * 2 + carry;
            num[j] = memory % 10;
            carry = memory / 10;
        }
        if (carry != 0) {
            num[length++] = carry;
        }
    }
    num[0]--;
    while (length > 1 && num[length - 1] == 0) {
        length--;
    }

    for (int i = length - 1; i >= 0; i--) {
        printf("%d", num[i]);
    }

    return 0;
}