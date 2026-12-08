
#include "main.h"

//Validate the operands and compare their magnitude if required
int validate(char *num1, char *num2)
{
    int i = 0, len1 = 0, len2 = 0;
    
    //Skip sign
    if(num1[0] == '+' || num1[0] == '-')
        i = 1;
        
    if(num1[i] == '\0')
    {
        return 0;
    }

    

    //Validate operand 1
    while(num1[i] != '\0')
    {
        if(num1[i] < '0' || num1[i] > '9')
            return 0;
        i++;
    }
    
    i = 0;
    
    // Skip the sign
    if(num2[0] == '+' || num2[0] == '-')
        i = 1;

    if(num2[i] == '\0')
    {
        return 0;
    }
    
    // Validate operand 2
    while(num2[i] != '\0')
    {
        if(num2[i] < '0' || num2[i] > '9')
            return 0;
        i++;
    }
    
    
    // Find the length excluding the sign
    len1 = strlen(num1);
    len2 = strlen(num2);
    
    if(num1[0] == '+' || num1[0] == '-')
        len1--;
    
    if(num2[0] == '+' || num2[0] == '-')
        len2--;
    
    // Compare the lengths
    if(len1 > len2)
        return 1;
    
    if(len2 > len1)
        return 2;
    
    // Compare digit by digit when lengths are equal
    i = 0;
    
    if(num1[0] == '+' || num1[0] == '-')
        i = 1;
    
    int j = 0;
    
    if(num2[0] == '+' || num2[0] == '-')
        j = 1;
    
    while(num1[i] != '\0' && num2[j] != '\0')
    {
        if(num1[i] > num2[j])
            return 1;
        
        if(num2[j] > num1[i])
            return 2;
        
        i++;
        j++;
    }
    
    return 1;
}

//Remove unnecessary leading zeros
void normalize(char *num)
{
    int i = 0, j = 0;

    //Skip the sign
    if(num[0] == '+' || num[0] == '-')
        i = 1;

    //Check for sign-only input
    if(num[i] == '\0')
        return;

    //Skip unnecessary zeros
    while(num[i] == '0' && num[i + 1] != '\0')
        i++;

    //Move the remaining string to the beginning
    j = (num[0] == '+' || num[0] == '-') ? 1 : 0;

    
    while(num[i] != '\0')
    {
        num[j] = num[i];
        i++;
        j++;
    }

    num[j] = '\0';
}

// Insert digits to DLL
int digit_to_list(char *num, Dl **head, Dl **tail)
{
    int i = 0;
    
    // Skip the sign
    if(num[0] == '+' || num[0] == '-')
        i = 1;
    
    // Insert each digit into the list
    while(num[i] != '\0')
    {
        if(dl_insert_last(head, tail, num[i] - '0') == 0)
            return 0;
        
        i++;
    }
    
    return 1;
}

int main(int argc, char *argv[])
{
    Dl *operand1_head = NULL, *operand1_tail = NULL;
    Dl *operand2_head = NULL, *operand2_tail = NULL;
    Dl *result_head = NULL, *result_tail = NULL;
    
    int validation_result = 0;
    int result_sign = 1;
    char operator;
    char *num1, *num2;
    
    // Checking command line arguments
    if(argc != 4)
    {
        printf("\nInvalid arguments\n");
        printf("Use: ./APC operand1 operator operand2\n");
        return 1;
    }
    
    // Check the operator
    if(strlen(argv[2]) != 1 ||
       (argv[2][0] != '+' && argv[2][0] != '-' &&
        argv[2][0] != 'x' && argv[2][0] != '/'))
    {
        printf("Invalid operator\n");
        return 1;
    }
    //Assigning the original operator
    operator = argv[2][0];

    normalize(argv[1]);
    normalize(argv[3]);
    
    // Validate the operands
    validation_result = validate(argv[1], argv[3]);
    
    if(validation_result == 0)
    {
        printf("Invalid operand\n");
        return 1;
    }
    //Assigning the original operand
    else if(validation_result == 1)
    {
        num1 = argv[1];
        num2 = argv[3];
    }
    else if(validation_result == 2)
    {
        if(operator == '/')
        {
            printf("0\n");
            return 0;
        }
        num2 = argv[1];
        num1 = argv[3];
    }
    
    
    // Check if the divisor is zero
    if(operator == '/')
    {
        int i = (argv[3][0] == '+' || argv[3][0] == '-') ? 1 : 0;

        while(argv[3][i] == '0')
            i++;

        if(argv[3][i] == '\0')
        {
            printf("Division by zero error\n");
            return 1;
        }
    }
    
    // Determine operand signs
    int sign1 = (argv[1][0] == '-') ? -1 : 1;
    int sign2 = (argv[3][0] == '-') ? -1 : 1;
    
    // Determine the actual operation
    char actual_operator = operator;

    if(operator == '+' || operator == '-')
    {
        if(operator == '+')
        {
            if(sign1 != sign2)
                actual_operator = '-';
            else
                actual_operator = '+';
        }
        else
        {
            if(sign1 != sign2)
                actual_operator = '+';
            else
                actual_operator = '-';
        }

        // Determine result sign
        if(actual_operator == '+')
        {
            result_sign = sign1;
        }
        else
        {
            if(validation_result == 1)
                result_sign = sign1;
            else
                result_sign = (operator == '-') ? -sign2 : sign2;
        }
    }
    else
    {
        // Determine result sign for multiplication and division
        result_sign = sign1 * sign2;
    }
    // Create operand 1 DLL
    if(digit_to_list(num1, &operand1_head, &operand1_tail) == 0)
    {
        printf("Memory allocation failed\n");
        return 1;
    }
    
    // Create operand 2 DLL
    if(digit_to_list(num2, &operand2_head, &operand2_tail) == 0)
    {
        printf("Memory allocation failed\n");
        dl_delete_list(&operand1_head, &operand1_tail);
        return 1;
    }
    
    // Call the arithmetic function
    switch(actual_operator)
    {
        case '+':
            addition(&operand1_head, &operand1_tail, &operand2_head, &operand2_tail, &result_head, &result_tail);
            break;

        case '-':
            subtraction(&operand1_head, &operand1_tail, &operand2_head, &operand2_tail, &result_head, &result_tail);
            break;

        case 'x':
            multiplication(&operand1_head, &operand1_tail, &operand2_head, &operand2_tail, &result_head, &result_tail);
            break;

        case '/':
            division(&operand1_head, &operand1_tail, &operand2_head, &operand2_tail, &result_head, &result_tail);
            break;
    }
    
    // Check result
    if(result_head == NULL)
    {
        printf("Operation failed\n");
        dl_delete_list(&operand1_head, &operand1_tail);
        dl_delete_list(&operand2_head, &operand2_tail);
        return 1;
    }
    
    // Print the result
    if(result_sign == -1 && (result_head -> data  != 0))
        printf("-");
    
    print_list(result_head);
    
    // Free the operand lists
    dl_delete_list(&operand1_head, &operand1_tail);
    dl_delete_list(&operand2_head, &operand2_tail);
    
    return 0;
}