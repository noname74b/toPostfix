#include <stdio.h>
#include <stdlib.h>

#define maxsize 1000

int min(int x, int y){
    return x < y? x : y;
}

int max(int x, int y){
    return x > y? x : y;
}

struct number{
    char sign;
    char* mant;
    int mant_len, exp;
};

void init_num(struct number* num, int mant_len, int exp, char sign ){
    num -> mant = (char*)malloc(mant_len);
    num -> mant_len = mant_len;
    for (int i = 0; i < mant_len; i++) num -> mant[i] = '0';
    num -> exp = exp;
    num -> sign = sign;
}

void free_num(struct number* num){
    free(num -> mant);
    free(num);
}

void cut_zeros(struct number* x){
    char* temp;
    int fsd = x -> mant_len - 1;
    for (int i = 0; i < x -> mant_len; i++){
        if (x -> mant[i] != '0'){
            fsd = i;
            break;
        }
    }
    temp = malloc(x -> mant_len - fsd);
    for (int i = fsd; i < x -> mant_len; i++){
        temp[i-fsd] = x -> mant[i];
    }
    free(x -> mant);
    x -> mant = temp;
    x -> mant_len = x -> mant_len - fsd;
}

void cut_all_zeros(struct number* x){
    cut_zeros(x);
    char* temp;
    int lsd = 0;
    for (int i = x -> mant_len - 1; i > -1; i--){
        if (x -> mant[i] != '0'){
            lsd = i;
            break;
        }
    }
    temp = malloc(lsd + 1);
    for (int i = 0; i <= lsd; i++){
        temp[i] = x -> mant[i];
    }
    x -> exp = x -> exp + x -> mant_len - lsd - 1;
    free(x -> mant);
    x -> mant = temp;
    x -> mant_len = lsd + 1;
    if ((lsd == 0) && (temp[0] == '0')){
        x -> exp = 0;
    }
}


struct number* get_num_from_str(const char* s, int len){
    struct number* res = malloc(sizeof(*res));
    int fpp = -1;
    int numlen = 0;
    for (int i = 0; i < len; i++){
        if (s[i] == '.') fpp = i;
        else numlen++;
    }
    init_num(res, numlen, 0, 1);
    if (fpp == -1){
        for (int i = 0; i < len; i++){
            res -> mant[i] = s[i];
        }
    }
    else{
        int fraclen = len - fpp - 1;
        for (int i = 0; i < fpp; i++){
            res -> mant[i] = s[i];
        }
        for (int i = fpp+1; i < len; i++){
            res -> mant[i-1] = s[i];
        }
        res -> exp = -fraclen;
        if (len == 1){
            free(res -> mant);
            res -> mant = malloc(1);
            res -> mant[0] = '0';
            res -> mant_len = 1;
        }
    }
    return res;
}

void print_num(struct number* x){
    if (x -> sign < 0) printf("-");
    if (x -> exp <= -(x -> mant_len)){
        printf("0.");
        for (int i = 0; i < -x -> mant_len - x -> exp; i++){
            printf("0");
        }
        for (int i = 0; i < x -> mant_len; i++){
            printf("%c", x -> mant[i]);
        }
    } else if ((x -> exp > -(x -> mant_len)) && (x -> exp < 0)){
        for (int i = 0; i < x -> mant_len + x -> exp; i++){
            printf("%c", x -> mant[i]);
        }
        printf(".");
        for (int i = x -> mant_len + x -> exp; i < x -> mant_len; i++){
            printf("%c", x -> mant[i]);
        }
    } else {
        for (int i = 0; i < x -> mant_len; i++){
            printf("%c", x -> mant[i]);
        }
        for (int i = 0; i < x -> exp; i++){
            printf("0");
        }
    }
    printf("\n");
}

int max_abs_idx(struct number* x, struct number* y){ //TODO
    int minexp = min(x -> exp, y -> exp);
    int maxexp = max(x -> exp + x -> mant_len - 1, y -> exp + y -> mant_len - 1);
    int m = 0;
    for (int i = maxexp; i >= minexp; i--){
        if (((x -> exp <= i) && (i <= x -> exp + x -> mant_len - 1)) &&
            ((y -> exp <= i) && (i <= y -> exp + y -> mant_len - 1))){
            if (x -> mant[x -> mant_len + x -> exp - i - 1] > y -> mant[y -> mant_len + y -> exp - i - 1]) break;
            if (x -> mant[x -> mant_len + x -> exp - i - 1] < y -> mant[y -> mant_len + y -> exp - i - 1]){
                m = 1;
                break;
            }
        } else if ((x -> exp <= i) && (i <= x -> exp + x -> mant_len - 1)){
            if (x -> mant[x -> mant_len + x -> exp - i - 1] != '0') break;
        } else if ((y -> exp <= i) && (i <= y -> exp + y -> mant_len - 1)){
            if (y -> mant[y -> mant_len + y -> exp - i - 1] != '0'){
                m = 1;
                break;
            }
        }
    }
    return m;
}

struct number* add(struct number* x, struct number* y){
    int minexp = min(x -> exp, y -> exp);
    int maxexp = max(x -> exp, y -> exp);
    struct number* res = malloc(sizeof(*res));
    init_num(res, max(x -> mant_len + x -> exp - minexp, y -> mant_len + y -> exp - minexp) + 1, minexp, 1);
    int temp = 0, carry = 0, p;
    if (x -> sign * y -> sign == 1){
        for (int i = res -> mant_len - 1; i > -1; i--){
            p = res -> mant_len - i - 1 + minexp;
            if ((x -> exp <= p) && (p <= x -> exp + x -> mant_len - 1)) temp += x -> mant[x -> mant_len + x -> exp - p - 1] - '0';
            if ((y -> exp <= p) && (p <= y -> exp + y -> mant_len - 1)) temp += y -> mant[y -> mant_len + y -> exp - p - 1] - '0';
            res -> mant[i] = (char)(temp % 10 + '0');
            temp /= 10;
        }
        res -> sign = x -> sign;
    }
    else{
        int m = max_abs_idx(x, y);
        res -> sign = ((x -> sign)*(1-m) + (y -> sign)*m);
        for (int i = res -> mant_len - 1; i > -1; i--){
            p = res -> mant_len - i - 1 + minexp;
            if ((x -> exp <= p) && (p <= x -> exp + x -> mant_len - 1)) temp += (x -> mant[x -> mant_len + x -> exp - p - 1] - '0')*((1-m)*2 - 1);
            if ((y -> exp <= p) && (p <= y -> exp + y -> mant_len - 1)) temp += (y -> mant[y -> mant_len + y -> exp - p - 1] - '0')*(m*2 - 1);
            temp += carry;
            carry = 0;
            if (temp < 0) {
                temp += 10;
                carry = -1;
            }
            res -> mant[i] = (char)(temp % 10 + '0');
            temp /= 10;
        }
    }
    cut_zeros(res);
    return res;
}

struct number* sub(struct number* x, struct number* y){
    int minexp = min(x -> exp, y -> exp);
    int maxexp = max(x -> exp, y -> exp);
    struct number* res = malloc(sizeof(*res));
    init_num(res, max(x -> mant_len + x -> exp - minexp, y -> mant_len + y -> exp - minexp) + 1, minexp, 1);
    int temp = 0, carry = 0, p;
    if (x -> sign * y -> sign == -1){
        for (int i = res -> mant_len - 1; i > -1; i--){
            p = res -> mant_len - i - 1 + minexp;
            if ((x -> exp <= p) && (p <= x -> exp + x -> mant_len - 1)) temp += x -> mant[x -> mant_len + x -> exp - p - 1] - '0';
            if ((y -> exp <= p) && (p <= y -> exp + y -> mant_len - 1)) temp += y -> mant[y -> mant_len + y -> exp - p - 1] - '0';
            res -> mant[i] = (char)(temp % 10 + '0');
            temp /= 10;
        }
        res -> sign = x -> sign;
    }
    else{
        int m = max_abs_idx(x, y); // m = 0 -> sign = sign x, m = 1 -> sign = ! sign x
        res -> sign = (x -> sign)*((1-m)*2 - 1);
        for (int i = res -> mant_len - 1; i > -1; i--){
            p = res -> mant_len - i - 1 + minexp;
            if ((x -> exp <= p) && (p <= x -> exp + x -> mant_len - 1)) temp += (x -> mant[x -> mant_len + x -> exp - p - 1] - '0')*((1-m)*2 - 1);
            if ((y -> exp <= p) && (p <= y -> exp + y -> mant_len - 1)) temp += (y -> mant[y -> mant_len + y -> exp - p - 1] - '0')*(m*2 - 1);
            temp += carry;
            carry = 0;
            if (temp < 0) {
                temp += 10;
                carry = -1;
            }
            res -> mant[i] = (char)(temp % 10 + '0');
            temp /= 10;
        }
    }
    cut_zeros(res);
    return res;
}

struct number* copy(struct number* x){
    struct number* res = malloc(sizeof(*res));
    init_num(res, x -> mant_len, x -> exp, x -> sign);
    for (int i = 0; i < x -> mant_len; i++){
        res -> mant[i] = x -> mant[i];
    }
    return res;
}

struct number* shiftl(struct number* x, int shift){
    struct number* res = malloc(sizeof(*res));
    init_num(res, x -> mant_len, x -> exp + shift, x -> sign);
    for (int i = 0; i < x -> mant_len; i++){
        res -> mant[i] = x -> mant[i];
    }
    return res;
}

struct number* mult_by_digit(struct number* x, char val){
    struct number* res = malloc(sizeof(*res));
    init_num(res, x -> mant_len + 1, x -> exp, x -> sign);
    int temp = 0;
    for (int i = res -> mant_len - 1; i > -1; i--){
        if (i != 0) temp += (x -> mant[i-1] - '0')*val;
        res -> mant[i] = (char)(temp % 10 + '0');
        temp /= 10;
    }
    return res;
}

struct number* mult(struct number* x, struct number* y){
    struct number* res = malloc(sizeof(*res));
    init_num(res, x -> mant_len + y -> mant_len, min(x -> exp, y -> exp), x -> sign * y -> sign);
    struct number* temp = copy(x);
    temp -> sign = temp -> sign * y -> sign;
    temp -> exp = y -> exp;
    struct number* mtemp;
    struct number* stemp;
    for (int i = y -> mant_len - 1; i > -1; i--){
        mtemp = mult_by_digit(temp, y -> mant[i] - '0');
        stemp = add(res, mtemp);
        free_num(res);
        res = stemp;
        free_num(mtemp);
        temp -> exp = temp -> exp + 1;
    }
    free_num(temp);
    cut_zeros(res);
    return res;
}


struct number* divide(struct number* x, struct number* y){
    struct number* res = get_num_from_str("0", 1);
    struct number* one = get_num_from_str("1", 1);
    struct number* temp;
    struct number* divident = copy(x);
    divident -> sign = 1;
    struct number* divisor = copy(y);
    divisor -> sign = 1;
    for (int i = x -> exp + x -> mant_len - y -> exp; i > x -> exp - 1000; i--){
        one -> exp = i;
        divisor -> exp = i + y -> exp;
        do{
            temp = sub(divident, divisor);
            free_num(divident);
            divident = temp;
            temp = add(res, one);
            free_num(res);
            res = temp;
        } while (divident -> sign == 1);
        temp = add(divident, divisor);
        free_num(divident);
        divident = temp;
        temp = sub(res, one);
        free_num(res);
        res = temp;
    }
    free_num(divident);
    free_num(divisor);
    free_num(one);
    cut_zeros(res);
    return res;
}

int check_is_number(const char* s){
    int len = 0;
    int fpcount = 0;
    int i = 0;
    while (s[i]){
        len++;
        if (s[i] == '.') fpcount++;
        else if ((s[i] < '0') || (s[i] > '9')) return -1;
        i++;
    }
    return len;
}

int check_is_operator(const char* s){
    if (!s[0]) return -1;
    switch (s[0]){
        case '+': {return 0;}
        case '-': {return 1;}
        case '*': {return 2;}
        case '/': {return 3;}
        default: {return -1;}
    }
}

char equz(struct number* x){
    cut_all_zeros(x);
    if ((x -> mant_len == 1) && (x -> mant[0] == '0')) return 1;
    return 0;
}

static struct number* S[maxsize];
static int top;

void initstack(void){
    top = 0;
}

void push(struct number* x){
    S[top++] = x;
}

struct number* pop(void){
    return S[--top];
}

int isempty(void){
    return !top;
}




int main(){
    char* s;
    char t;
    struct number *a, *b, *c;
    int temp;
    char checked, ZDE;
    do{
        ZDE = 0;
        scanf("%s%c", s, &t);
        checked = 0;
        temp = check_is_operator(s);
        if (temp != -1){
            checked = 1;
            if (top > 1){
                b = pop();
                a = pop();
                switch (temp){
                    case 0:{
                        c = add(a, b);
                        break;
                    }
                    case 1:{
                        c = sub(a, b);
                        break;
                    }
                    case 2:{
                        c = mult(a, b);
                        break;
                    }
                    case 3:{
                        if (equz(b)) {
                            fprintf(stderr, "Division by zero error\n");
                            ZDE = 1;
                            break;
                        } else {
                            c = divide(a, b);
                            break;
                        }
                    }
                }
                if (!ZDE) push(c);
                free_num(a);
                free_num(b);
            }
            else{
                fprintf(stderr, "Not enough arguments for operation %s\n", s);
                break;
            }
        }
        temp = check_is_number(s);
        if (temp != -1){
            checked = 1;
            c = get_num_from_str(s, temp);
            push(c);            
        }
        if (!checked){
            fprintf(stderr, "Invalid number/operator \"%s\"\n", s);
        }
    } while (t != '\n');
    if (t == '\n'){
        if (top > 1){
            fprintf(stderr, "Too much numbers\n");
        }
        else if (top == 1){
            c = pop();
            cut_all_zeros(c);
            print_num(c);
            free_num(c);
        }
        else{
            fprintf(stderr, "Not enough numbers\n");
        }
    }
    return 0;
}
