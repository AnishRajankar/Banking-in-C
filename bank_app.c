/*Write
Develop a menu-driven banking application that simulates basic banking operations. 
The program must accept an initial account balance from the user and provide the following options through a menu:
1. Deposit: Accept an amount, add it to the account balance and generate a transaction report.
2. Withdraw: Accept an amount, verify sufficient balance, deduct it and generate a transaction report.
3. Check Balance: Display the current account balance.
4. Quit: Exit the application and display the final transaction summary.
Every deposit and withdrawal must generate a random transaction ID. Transaction IDs must be unique and must not repeat during a single execution.

The transaction report must contain the transaction ID, transaction type, transaction amount and updated account balance. 
A final summary report must be displayed when the user quits, showing the total number of transactions, total deposits, total withdrawals and final account balance

Constraints:
- Initial balance must be entered by the user.DONE
- Reject zero or negative transaction amounts.DONE
- Prevent withdrawals exceeding the available balance.DONE
- Handle invalid menu choices.DONE
- The application must continue running until the user selects Quit.DONE.*/



#include <stdio.h>
#include <stdlib.h>//for rand and srand
#include <time.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
// Web only: waits for one line typed into the page's terminal, copies it into buf
EM_ASYNC_JS(int, web_read_line, (char *buf, int size), {
    const line = await requestLineInput();
    const bytes = new TextEncoder().encode(line);
    const n = Math.min(bytes.length, size - 1);
    HEAPU8.set(bytes.subarray(0, n), buf);
    HEAPU8[buf + n] = 0;
    return n;
});
#endif

int read_int(void){
    char line[256], extra;
    int x;
#ifdef __EMSCRIPTEN__
    fflush(stdout);                                          // show the prompt before waiting
    web_read_line(line, sizeof line);
#else
    if (fgets(line, sizeof line, stdin) == NULL) exit(0);    // input closed: stop
#endif
    if (sscanf(line, " %d %c", &x, &extra) == 1) return x;   // a number and nothing else on the line
    return -1;                                               // anything else
}
int deposit();
int withdraw();
//void trans_report(int type, int amt);//why not call it 'transport'
void generate_row(int id,int type,int amt);
int balance;
int min_balance;
int max_trans=10;
//int trans_id[max_trans];


int main(){
    srand(time(NULL)); //seeds the random function with current time, fetched by time(NULL).only once needed.
    
    //minimum balance
    do{
    printf("ENTER MINIMUM BALANCE FOR THIS ACCOUNT (> 0) --> ₹");
    min_balance = read_int();
    }while(min_balance<0);

    //account balance

    int balance_set = 0;
    while (!balance_set){
    printf("\nSET YOUR ACCOUNT BALANCE (>= ₹%d)--> ₹",min_balance);
    balance = read_int();
    if (balance > -1 && balance >= min_balance){
        printf("\nBALANCE SET!\n");
        balance_set = balance;
        break;
    }
    else{
        printf("\nI. BALANCE SHOULD BE AN INTEGER (NO DECIMAL ALLOWED) & POSITIVE IN VALUE.\n\nII. BALANCE MUST BE EQUAL TO OR EXCEED MINIMUM BALANCE. (₹%d)\n",min_balance);
    }
    }

    //max transactions to make arrays.
    printf("\nI. ONE DEPOSIT COUNTS AS ONE TRANSACTION.\nII. ONE WITHDRAWAL COUNTS AS ONE TRANSACTION.\nIII. CHECKING BALANCE & VIEWING SESSION SUMMARY DO NOT COUNT AS TRANSACTIONS.\n");
    do {
        printf("\nMAX TRANSACTIONS ALLOWED FOR THIS SESSION (RECOMMENDED IS 5 , MINIMUM IS 1) -->");
        max_trans = read_int();
    }while (max_trans < 1);

    //transaction data arrays

    int *trans_id = calloc(max_trans,sizeof(int));
    int *trans_type = calloc(max_trans,sizeof(int));
    int *trans_amt = calloc(max_trans,sizeof(int));
    int *trans_balance = calloc(max_trans,sizeof(int));
    int trans_locale = 0;
    int no_dep = 0;
    int no_wit = 0;
    int total_deposits = 0;
    int total_withdrawals = 0;
    
    //main menu loop 

    int user_input = 0;
    while (user_input != 4){
        if (trans_locale == max_trans){
            user_input = 4;
            printf("\nMAX TRANSACTIONS (%d) REACHED. START ANOTHER SESSION TO CONTINUE BANKING.\n",max_trans);
        }
        else{
        printf("\nMENU - ENTER NUMBER TO CONTINUE :\n");
        printf("1 - DEPOSIT AMOUNT.\n");
        printf("2 - WITHDRAW AMOUNT.\n");
        printf("3 - CHECK BALANCE AMOUNT.\n");
        printf("4 - QUIT & VIEW SESSION SUMMARY.\n");

        printf("\nENTER NUMBER (1-4) --> ");
        user_input = read_int();
        }

        switch (user_input){
            case 1:
                int dep_amt = deposit();
                int id = rand()%10000 + 10000;
                //additional safeguard to get unique id.
                for (int i = 0;i < trans_locale;i++){
                    if (trans_id[i] == id){
                        id = rand()%10000 + 10000;
                        break;
                    }
                }
                trans_id[trans_locale] = id;
                trans_type[trans_locale] = 1;
                trans_amt[trans_locale] = dep_amt;
                trans_balance[trans_locale] = balance;
                trans_locale += 1;
                no_dep += 1;
                total_deposits += dep_amt;
                generate_row(id,1,dep_amt);
                break;
            case 2:
                int wit_amt = withdraw();
                if (wit_amt != 0){
                id = rand()%10000 + 10000;
                //additional safeguard to get unique id.
                for (int i = 0;i < trans_locale;i++){
                    if (trans_id[i] == id){
                        id = rand()%10000 + 10000;
                        break;
                    }
                }
                trans_id[trans_locale] = id;
                trans_type[trans_locale] = 2;
                trans_amt[trans_locale] = wit_amt;
                trans_balance[trans_locale] = balance;
                trans_locale += 1;
                no_wit += 1;
                total_withdrawals += wit_amt;
                generate_row(id,2,wit_amt);
                }
                break;
            case 3:
                printf("\nCURRENT ACCOUNT BALANCE IS --> ₹%d.\n",balance);
                break;
            case 4:
                printf("\n= = = = = SESSION SUMMARY = = = = =\n");
                printf("SHORT SUMMARY -->\n");
                printf("NO. OF TRANSACTIONS = %d.\n",trans_locale);
                printf("YOU MADE %d DEPOSIT(S).\n",no_dep);
                printf("TOTAL DEPOSIT AMOUNT --> +₹%d.\n",total_deposits);
                printf("YOU MADE %d WITHDRAWAL(S).\n",no_wit);
                printf("TOTAL WITHDRAWAL AMOUNT --> -₹%d.\n",total_withdrawals);
                printf("INITIAL BALANCE --> ₹%d.\n",balance_set);
                printf("FINAL BALANCE --> ₹%d.\n",balance);
                printf("\nDETAILED SUMMARY -->\n");
                if (trans_locale != 0){
                for(int i = 0;i < trans_locale;i++){
                    int id = trans_id[i];
                    int type = trans_type[i];
                    int amt = trans_amt[i];
                    int bala = trans_balance[i];
                    printf("\n= = = TRANSACTION ID :- %d = = =\n",id);
                    printf("\nTRANSACTION TYPE -> ");
                    switch (type){
                        case 1:
                            printf("DEPOSIT\n");
                            printf("\nADDED AMOUNT -> ₹%d\n",amt);
                            break;
                        case 2:
                            printf("WITHDRAWAL\n");
                            printf("\nWITHDRAWN AMOUNT -> ₹%d\n",amt);
                            break;
                    }
                    printf("\nCURRENT BALANCE -> ₹%d\n",bala);
                    printf("\n= = = END OF TRANSACTION = = =\n");
                    }
                }
                else{
                    printf("\nNOT APPLICABLE AS TRANSACTIONS ARE ZERO/ NO ACTIVITY.\n");
                }
                printf("\n= = = = = END OF SESSION = = = = =\n");
                printf("\n THANK YOU FOR BANKING WITH US.");
                break;
            default:
                printf("Invalid Choice. Choose among 1, 2, 3 or 4.");
                break;
        }
    }
    free(trans_id); free(trans_type); free(trans_amt); free(trans_balance);
    return 0;
}

//deposit function, withdrawal function, row and summary.

int deposit(){
    int add = 0;
    while (!add){
        printf("CURRENT BALANCE --> ₹%d.",balance);
        printf("\nENTER AMOUNT YOU WISH TO ADD --> ₹");
        add = read_int();
        if (add > 0){
            balance = balance + add;
            printf("\nSUCCESS !\n");
            printf("\nTOTAL BALANCE NOW IS --> ₹%d.\n",balance);
            break;
        }
        else{
            printf("ADD ONLY POSITIVE INTEGER AMOUNT.");
            add = 0;
        }
    }
    return add;
}

int withdraw(){
    int subtract = 0;
    while (!subtract){
        printf("\nCURRENT BALANCE --> ₹%d",balance);
        if (balance > min_balance){
        printf("\nENTER AMOUNT YOU WISH TO WITHDRAW --> ₹");
        subtract = read_int();
        int withdrawable = balance - min_balance;
        int diff = subtract - withdrawable;
        if (subtract > 0){
            if (diff > 0){
                printf("\nCANNOT DEDUCT MORE THAN MINIMUM BALANCE! (₹ %d)\n",min_balance);
                printf("\nMAX WITHDRAWABLE AMOUNT IS --> ₹%d.\n",withdrawable);
                subtract = 0;
            }

            else if(diff == 0){//needed to prevent infinite loop.   
                balance = balance - subtract;
                printf("\nSUCCESS !\n");
                printf("\nTOTAL BALANCE NOW IS --> ₹%d.\n",min_balance);
                //trans_report(2,subtract);
                break;
            }
            else{
                balance = balance - subtract;
                printf("\nSUCCESS !\n");
                printf("\nTOTAL BALANCE NOW IS --> ₹%d.\n",balance);
                //trans_report(2,subtract);
                break;
            }
        
        }
        else{
            printf("\n WITHDRAWAL AMOUNT SHOULD BE AN INTEGER (NO DECIMAL ALLOWED) & POSITIVE IN VALUE.");
            subtract = 0;    
            }
    }
    else{
        printf("\nBALANCE IS EQUAL TO MINIMUM BALANCE ₹%d. CANNOT PERFORM WITHDRAWAL. DEPOSIT FIRST.\n",min_balance);
        break;
    }
    }
    return subtract;
}


void generate_row(int id,int type,int amt){
    printf("\n= = = TRANSACTION SUMMARY = = =\n");
    printf("\nTRANSACTION-ID -> %d\n",id);
    printf("\nTRANSACTION TYPE -> ");
    switch (type){
        case 1:
            printf("DEPOSIT\n");
            printf("\nADDED AMOUNT -> ₹%d\n",amt);
            break;
        case 2:
            printf("WITHDRAWAL\n");
            printf("\nWITHDRAWN AMOUNT -> ₹%d\n",amt);
            break;
    }
    printf("\nCURRENT BALANCE -> ₹%d\n",balance);
    printf("\n= = = END OF SUMMARY = = =\n");
}


void summary_row(int id,int type,int amt){
    printf("\n= = = TRANSACTION SUMMARY = = =\n");
    printf("\nTRANSACTION-ID -> %d\n",id);
    printf("\nTRANSACTION TYPE -> ");
    switch (type){
        case 1:
            printf("DEPOSIT\n");
            printf("\nADDED AMOUNT -> ₹%d\n",amt);
            break;
        case 2:
            printf("WITHDRAWAL\n");
            printf("\nWITHDRAWN AMOUNT -> ₹%d\n",amt);
            break;
    }
    printf("\nCURRENT BALANCE -> ₹%d\n",balance);
    printf("\n= = = END OF SUMMARY = = =\n");
}

//END