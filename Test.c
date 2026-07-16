int global_counter = 0;

int add(int a, int b) {
    int result = a + b;   
    global_counter = result; 
    return result;         
}

int sum_array(int *arr, int n) {
    int total = 0;          
    for (int i = 0; i < n; i++) {
        total = total + arr[i]; 
    }
    return total;
}

int main(void) {
    int numbers[5] = {1, 2, 3, 4, 5};
    int sum = sum_array(numbers, 5);
    int doubled = add(sum, sum);
    return doubled - global_counter;
}