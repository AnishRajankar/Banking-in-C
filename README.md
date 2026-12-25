# A BANKING APPLICATION IN C

## NEW THINGS LEARNT/SKILLS ACQUIRED -


1. Randomization, and random integers in C, complete with seeding srand() with time(NULL). For the first time went BEYOND stdio library, and used stdlib.h and time.h for this.

2. Checking for valid integer, first on my own with comparing scanf() output with 1, so as to clarify whether user gave integer or not, then had to change due to the interactive web deployment.

3. Memory allocation using calloc() and malloc() for transaction saving. Used calloc(), as it defaults to 0 for each index value, whereas malloc requires us to declare FULL array simultaneously. This is important to do in this case because I shouldn't just ASSUME how many transactions there could be (for determining array size), so hence I ask user themself to define how many are allowed in that particular sesh in the max_trans variable. I could have even programmed for loop to terminate once it hit 0 in the array, at any position, but I was maintaining a trans_locale variable to know which index is empty next anyway, so used that.

4. Learnt about pointers because of this with the asterisk(*) before variable name. Knew they existed but wasn't able to use them until this project. Absolute cinema at (around) lines 95 through 98 because of them!

5. Learnt I am BAD at basic maths, messed up subtraction of minimum balance initially, fortunately didn't make sense to me once done and was proof reading, and saved the day! (See the two variables 'withdrawable' and 'diff' in withdraw() function).

6. Learnt how to beautify the UI a little bit, though I won't call myself the most aesthetic person, it is still in the 'DOES THE JOB' tier.

7. Learnt it is imp to free() memory once done, especially for big applications.

8. Rupee symbol(₹) is ctrl+alt+4.

9. Learnt how to use Claude properly. I DID NOT use it to generate the logic of the code, but rather once I was done, I asked it to TEST it on all the millions of cases it could come up with, as it wasn't practical for me to do that. Though my OWN initial testing DID catch a few errors (like ₹0 balance kept it in infinite withdraw() loop, which I had to fix myself with an else if condition, see around line 250.)

10. Another use of Claude was that once I manually fixed all my bugs, I wanted to deploy this as a workable app to GitHub Pages. This one uses the emcc library but it ONLY worked on my localhost thing. So Claude helped with the terminal.html file, and connected it to the c file, the code being found in the initial lines(25 through 36) of bank_app.c.

11. Learnt AND used  git commands and how to commit from PC itself, as upto this point I just use to hit * + * on the GitHub website and upload! I even made a small cheat sheet [here.](https://github.com/AnishRajankar/Banking-in-C/blob/main/make_new_repo.txt)

12. Learnt about markdown formatting, using the hashtags and asterisks, allowing me to write this file FULLY by myself!

Do check out the working app at https://ani.is-a.dev/Banking-in-C/ 

As it compiles natively in the web, no need to download any file!

## WORKING -

* Basically the app takes minimum balance needed for account FIRST, then asks user to set current balance (must be >= min_balance). Then, as C does NOT allow arrays without length to be declared, we ask user how many transactions they wish to do in THIS PARTICULAR SESSION, say 3. Then array with 3 values (as we use calloc() it defaults to 0) is made. I maintain array for transaction id, transaction type (deposit/withdraw), transaction amount and balance situation AFTER said transaction has taken place. Another var called trans_locale actually helps move the index +1 step after data is updated, so that it points where to store data when next transaction takes place. It also helps track how many transactions have taken place (as we CANNOT exceed max).

* Then the MAIN loop is basic switch-case, with 4 options, and a default, to handle invalid input. A read_int function actually helped check user enters int and NOT float,char etc. It validates input properly even in the browser interface as I have tested.  Rupee symbol DOES NOT work in terminal, fortunately renders properly in browser.

* deposit(), withdraw() work very similarly, but withdraw has additional step of checking whether withdraw amount is leaving enough in account and is NOT more than min balance. Also, negative vals were breaking both of these, so banned those too, plus zero also not allowed (so >0). After each deposit/withdrawal, srand(time(NULL)) generates the random ID as requested, of 5 digits and shows what happened in that transaction. All data gets stored in respective arrays automatically. 

* Check balance is NOT a function, as my function is a GLOBAL value, I just display it.

* Quit stops the operation (while condition of loop) and generates summary with for loop for all transactions. trans_locale comes in handy here as it can tell for loop when to stop, especially useful in case user stops BEFORE max_transactions run out. It then quits, and ends with thank you.

* Each time loop runs, it compares trans_locale with max_trans, to ensure max transctions have NOT been surpassed. If so, loop breaks, and summary is generated (basically i forced user_input as 4 or 'quit' ).


## PROOF OF WORK -

* The screenshots are collated [here.](https://github.com/AnishRajankar/Banking-in-C/tree/main/screenshots)

    * Initialization,minimum balance,current balance & maximum transactions. 
    * ![Screenshot](https://raw.githubusercontent.com/AnishRajankar/Banking-in-C/refs/heads/main/screenshots/1.setting_balance_and_other_details.png "Terminal Screenshot")

    * deposit() Function 
    * ![Screenshot](https://raw.githubusercontent.com/AnishRajankar/Banking-in-C/refs/heads/main/screenshots/2.deposit().png "Terminal Screenshot")

    * withdraw() Function 
    * ![Screenshot](https://raw.githubusercontent.com/AnishRajankar/Banking-in-C/refs/heads/main/screenshots/3.withdraw().png "Terminal Screenshot")

    * balance() Function 
    * ![Screenshot](https://raw.githubusercontent.com/AnishRajankar/Banking-in-C/refs/heads/main/screenshots/4.balance().png "Terminal Screenshot")

    * quit() Function 
    * ![Screenshot](https://raw.githubusercontent.com/AnishRajankar/Banking-in-C/refs/heads/main/screenshots/5.quit()%20and%20summary.png "Terminal Screenshot")


## OTHER WORKS IN C LANGUAGE -

Board Games won't bore you anymore! Checkout -->
* TicTacToe (in C) --> https://ani.is-a.dev/tictactoe/
  * [Github Repo](https://github.com/AnishRajankar/tictactoe)
+ Connect4 (in C) --> https://ani.is-a.dev/Connect4/
  * [Github Repo](https://github.com/AnishRajankar/Connect4)

I actually RE-USED the terminal.html from these projects for this!

Thank You.