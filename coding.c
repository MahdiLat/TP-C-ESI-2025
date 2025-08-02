
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>
#include <math.h>
#include "JEU_QA_LL_BIBLIO.h"
#define MAX_STR_LEN 512
#define MAX_OPTIONS 4
//When reading data from a file using fgets(), each line includes a newline character (\n) at the end.
//  This can cause issues when processing strings,
//  especially when using strtok() or comparing string , thats why i create this function
void remove_newline(char *str) {
    if (str) {
        char *newline_pos = strchr(str, '\n');  //searches for the first occurrence of \n in str.
        if (newline_pos) {
            *newline_pos = '\0';
        } //Replace the \n character with \0 (null terminator)
    }
}

Question* filling_QUESTION() {  //reads from the file and store the questions in a linked list 
    Question* head = NULL; //the first question 
    Question* tail = NULL; // the last question 
    FILE *PF = fopen("QUESTIONS.txt", "r");  // opening the file with the right of reading "r"
    if (PF == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[1024];  // storing a line from the file until the end of it 
    while (fgets(line, sizeof(line), PF) != NULL) {
        remove_newline(line);  //Removes the newline character (\n) at the end of the string.
        //Splits the line into tokens using ; as the delimiter
        char *num = strtok(line, ";");
        char *dom = strtok(NULL, ";");
        char *dif = strtok(NULL, ";");
        char *cont = strtok(NULL, ";");
        char *opts_str = strtok(NULL, ";");
        char *ans = strtok(NULL, ";");

        if (!num || !dom || !dif || !cont || !ans) continue;  // each question must be in this format 

        int id = atoi(num);  //Convert num to an integer. (atoi convert char to integer )
        remove_newline(dom);
        remove_newline(dif);
        remove_newline(cont);
        remove_newline(ans);
        //now we put all these in the linked list 
        Question *q;
        Allocateq(&q);

        
        Ass_Qnb(q, id);
        Ass_domain(q, dom);
        Ass_content(q, cont);   // all these functions are explained in the bib.
        Ass_answer(q, ans);

        
        if (strcmp(dif, "EASY") == 0) {
            Ass_difficulty(q, EASY);
        } else if (strcmp(dif, "MEDIUM") == 0) {
            Ass_difficulty(q, MEDIUM);
        } else {
            Ass_difficulty(q, HARD);
        }

        
        char *opts[MAX_OPTIONS] = {NULL, NULL, NULL, NULL};
        int opt_count = 0;

        if (opts_str && (strcmp(dif, "EASY") == 0 || strcmp(dif, "MEDIUM") == 0)) {
            char *opt_tok = strtok(opts_str, "|");   // i used | to separe between options in the file 
            while (opt_tok && opt_count < MAX_OPTIONS) {
                opts[opt_count++] = opt_tok;
                opt_tok = strtok(NULL, "|");      // getting the next options 
            }
        }

        
        for (int i = 0; i < opt_count; i++) {
            Ass_option(q, i, opts[i]);           // assinging the options to the question 
        }

        
        if (head == NULL) {
            head = q;
        } else {
            Ass_adrq(tail, q);
        }
        tail = q; // moving tail to p cause now its the last node of the list 
    }

    fclose(PF);  // closing the file 
    return head; // returning the head of the list 
}
void printing_questions(Question* head) {
    Question* current = head;
    while (current != NULL) {
        printf("\n\033[1;33mQuestion %d:\033[0m\n", question_number(current));  // Yellow
        printf("\033[1;35mDomain:\033[0m %s\n", Domain(current));               // Magenta
        printf("\033[1;36mDifficulty:\033[0m %s\n", DifficultyToString(current->difficulty));  // Cyan
        printf("\033[1;34mContent:\033[0m %s\n", Content(current));              // Blue

        if (current->difficulty == EASY || current->difficulty == MEDIUM) {
            printf("\033[1;36mOptions:\033[0m\n");
            for (int i = 0; i < (current->difficulty == EASY ? 2 : 4); i++) {
                printf("  \033[1;36m%d.\033[0m %s\n", i + 1, GetOption(current, i));  // Cyan for numbers
            }
        } else {
            printf("\033[1;31m(No options for HARD questions)\033[0m\n");  // Red for hard questions
        }

        printf("\033[1;32mAnswer:\033[0m %s\n", Answer(current));  // Green
        current = Nextq(current);  // Move to the next question
    }
}


void free_questions(Question* head) {
    Question* temp;
    while (head != NULL) {
        temp = head;
        head = Nextq(head);               // free the entire list node by node 
        FreeQuestion(temp);
    }
}
int id_existence(int id) {   // make sure thereis no questions wirh the same id 
    FILE *file = fopen("QUESTIONS.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 0;  // Assume ID does not exist if file cannot be read
    }

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        char *num = strtok(line, ";");  // Extract question ID
        if (num && atoi(num) == id) {   // Convert to integer and compare
            fclose(file);
            return 1;  // ID already exists
        }
    }

    fclose(file);
    return 0;  // ID does not exist
}

void add_q_file() {
    FILE *file = fopen("QUESTIONS.txt", "a");  // opening a file with the right to add question in the end of line 
    if (file == NULL) { // and with the new line so here we use the function remove new line 
        perror("Error opening file");
        return;
    }

    Question *q;
    Allocateq(&q); 
     // format of the question we want to enter 
    int id;
    char domain[MAX_STR_LEN], difficulty[MAX_STR_LEN], content[MAX_STR_LEN], answer[MAX_STR_LEN];
    char options[MAX_OPTIONS][MAX_STR_LEN]; 
    int num_options = 0;                        

    // entering deferent fields of the questions 
    printf("Enter Question ID: ");
    scanf("%d", &id);
    getchar();  
    if (id_existence(id)) {  // to make sure the id is not used in another question
        printf(" Question with ID %d already exists , please change it .!\n", id);
        fclose(file);
        return;  
    }
    printf("Enter the Domain: ");
    fgets(domain, sizeof(domain), stdin);
    remove_newline(domain); 

    printf("Enter Difficulty (EASY, MEDIUM, HARD) (IN CAPITAL LETTERS PLEASE): ");
    fgets(difficulty, sizeof(difficulty), stdin);
    remove_newline(difficulty);

    printf("Enter Question Content: ");
    fgets(content, sizeof(content), stdin);
    remove_newline(content); 
    Ass_Qnb(q, id);  // assinging id 
    Ass_domain(q, domain); // domain of the question 
    Ass_content(q, content); // content 
    if (strcmp(difficulty, "EASY") == 0) {
        Ass_difficulty(q, EASY);
        num_options = 2;
    } else if (strcmp(difficulty, "MEDIUM") == 0) { // entering the diffuculty
        Ass_difficulty(q, MEDIUM);
        num_options = 4;
    } else {
        Ass_difficulty(q, HARD);
    }

    for (int i = 0; i < num_options; i++) {
        printf("Enter Option %d: ", i + 1);
        fgets(options[i], sizeof(options[i]), stdin);  // entering the options 
        remove_newline(options[i]);
        Ass_option(q, i, options[i]);  
    }

    printf("Enter the  Correct Answer: ");
    fgets(answer, sizeof(answer), stdin);  // entering the answer 
    remove_newline(answer);
    Ass_answer(q, answer);

   
    fprintf(file, "%d;%s;%s;%s;", id, domain, DifficultyToString(q->difficulty), content); // write it to the file 

    if (num_options > 0) {
        for (int i = 0; i < num_options; i++) {
            fprintf(file, "%s", GetOption(q, i));
            if (i < num_options - 1) {              // for easy and medium questions
                fprintf(file, " | ");
            }
        }
    }

    fprintf(file, ";%s\n", Answer(q));  

    fclose(file); // close file to save changes 
    FreeQuestion(q);
}
//==========================================================================================================================
//this is about the question of deleting a question 
//Deleting a Question: Search for the question by ID, remove it from the linked list, and then rewrite QUESTIONS.txt without the deleted question to permanently remove it.
Question* list_supp_val(Question* head, int val) { // this is similar to the algorithme we saw in TD .
    Question* t = head;
    Question* q = NULL; // Pointer to the previous node

    // Check if the list is empty
    if (t == NULL)
        return NULL;

    // Check if the first node contains the value to be removed
    if (question_number(t) == val) {
        head = Nextq(head);
        free(t);
        return head;
    }

    // Traverse the list to find the node with the specified value
    while (t != NULL && question_number(t) != val) {
        q = t;
        t = Nextq(t);
    }

    // If the node with the specified value is found, remove it
    if (t != NULL) {
        Ass_adrq(q, Nextq(t)); // Correctly link previous node to next node
        FreeQuestion(t); // Free memory
    }

    return head;
}

//============================================================================================
//this is for the registration of a player 
int id_exists(Players* head, int id) { // to make sure there is not two players with the same id 
    Players* ad = head;
    while (ad != NULL) {
        if (idp(ad) == id) {
            return 1; 
        }
        ad = Nextp(ad);
    }
    return 0; 
}
int pseudonym_exists(Players* head, char* pseudonym) { // to amke sure there is not two players with the  same nickname
    Players* lll = head;
    while (lll != NULL) {
        if (strcmp(psy(lll), pseudonym) == 0) {
            return 1; 
        }
        lll = Nextp(lll);
    }
    return 0; 
}
void select_favorite_areas(Players* player, Question* question_list) {
    // Get all unique domains
    int domain_count = 0;
    char** domains = NULL;
    Question* current = question_list;
    
    while (current != NULL) {
        char* domain = Domain(current);
        int found = 0;
        
        // Check if domain already exists in our list
        for (int i = 0; i < domain_count; i++) {
            if (strcmp(domains[i], domain) == 0) {
                found = 1;
                break;
            }
        }
        
        // If new domain, add to list
        if (!found) {
            domains = realloc(domains, (domain_count + 1) * sizeof(char*));
            domains[domain_count] = malloc(strlen(domain) + 1);
            strcpy(domains[domain_count], domain);
            domain_count++;
        }
        
        current = Nextq(current);
    }
    
    // Display domains with numbers
    printf("\n\033[1;33mAvailable domains:\033[0m\n");  
    for (int i = 0; i < domain_count; i++) {
        printf("\033[1;34m%2d. %s\033[0m\n", i + 1, domains[i]);  
    }
    
    // Get player's 3 choices
    printf("\n\033[1;34mSelect 3 favorite domains (enter numbers separated by spaces):\033[0m ");
    int choices[3] = {0};
    int valid = 0;
    
    while (!valid) {
        valid = 1;
        if (scanf("%d %d %d", &choices[0], &choices[1], &choices[2]) != 3) {
            printf("\033[1;31mInvalid input. Please enter 3 numbers separated by spaces:\033[0m ");
            while (getchar() != '\n'); // Clear input buffer
            valid = 0;
            continue;
        }
        for (int i = 0; i < 3; i++) {
            if (choices[i] < 1 || choices[i] > domain_count) {
                printf("\033[1;31mChoice %d is invalid. Please enter numbers between 1 and %d:\033[0m ", 
                      choices[i], domain_count);
                valid = 0;
                break;
            }
        }
        if (valid && (choices[0] == choices[1] || choices[0] == choices[2] || choices[1] == choices[2])) {
            printf("\033[1;31mDuplicate choices detected. Please select 3 different domains:\033[0m ");
            valid = 0;
        }
    }
    
    // Assign the selected domains
    for (int i = 0; i < 3; i++) {
        Ass_favarea(player, i, domains[choices[i] - 1]);
    }
    
    printf("\n\033[1;32mFavorite areas successfully selected!\033[0m \n");  

    // Free memory
    for (int i = 0; i < domain_count; i++) {
        free(domains[i]);
    }
    free(domains);
}

Players* create_player(Players* head, Question* question_list) {
    Players* newp;
    Allocatep(&newp);
    
    // Get player ID
    int id;
    do {
        printf("\n\033[1;34mEnter the player ID:\033[0m ");  // Blue
        scanf("%d", &id);
        if (id_exists(head, id)) {
            printf("\033[1;31mThis ID is already taken. Try a different one please!\033[0m\n");  // Red
        }
    } while (id_exists(head, id));
    Ass_ID(newp, id);

    // Get pseudonym
    char pseudonym[50];
    do {
        printf("\n\033[1;34mEnter pseudonym (a nickname):\033[0m ");  // Blue
        scanf("%49s", pseudonym);
        if (pseudonym_exists(head, pseudonym)) {
            printf("\033[1;31mThis pseudonym is already taken. Try a different one!\033[0m\n");  // Red
        }
    } while (pseudonym_exists(head, pseudonym));  
    Ass_pseudonym(newp, pseudonym);

    // Get registration date
    char reg_date[20];
    printf("\n\033[1;34mEnter registration date (DD-MM-YYYY):\033[0m ");  // Blue
    scanf("%19s", reg_date);
    Ass_registrationdate(newp, reg_date);

    // Select favorite areas
    printf("\n\033[1;33mNow, let's choose your favorite areas!\033[0m\n");  // Yellow
    select_favorite_areas(newp, question_list);

    // Initialize game stats
    Ass_numberofgamesplayed(newp, 0);
    Ass_totalscore(newp, 0);
    Ass_adrp(newp, NULL);

    printf("\n\033[1;32mPlayer successfully created!\033[0m \n");  // Green
    return newp;
}

Players* add_player(Players* head, Players* newp) {
    if (head == NULL) {
        return newp;
    }
    Players* temp = head;              // add a player to the list 
    while (Nextp(temp) != NULL) {
        temp = Nextp(temp);
    }
    Ass_adrp(temp, newp);
    return head;
}
// Function to display all players
void display_players(Players* head) {  // print the list of players 
    if (head == NULL) {
        printf("No players registered yet.\n");
        return;
    }

    Players* bck = head;
    while (bck != NULL) {
        printf("\nPlayer ID: %d\n", idp(bck));
        printf("Pseudonym: %s\n", psy(bck));
        printf("Registration Date: %s\n", reg_date(bck));
        
        // Store favorite areas in an array
        char* favorite_areas[3];
        for (int i = 0; i < 3; i++) {
            favorite_areas[i] = get_favarea(bck, i);
        }

        // Print favorite areas dynamically
        printf("Favorite Areas: ");
        for (int i = 0; i < 3; i++) {
            printf("%s", favorite_areas[i]);
            if (i < 3 - 1) {
                printf(", ");
            }
        }
        printf("\n");

        printf("Games Played: %d\n", numberofgames(bck));
        printf("Total Score: %d\n", scorep(bck));
        bck = Nextp(bck);
    }
}
void free_players(Players* head) {
    Players* temp;
    while (head != NULL) {               // to free the memory 
        temp = head;
        head = Nextp(head);
        FreePlayer(temp);
    }
}
// now deleting a player from the list (the is the same function as for delete a question ) 
Players* list_supp_player(Players* head, int val) { // this is similar to the algorithme we saw in TD .
    Players* t = head;
    Players* q = NULL; // Pointer to the previous node

    // Check if the list is empty
    if (t == NULL)
        return NULL;

    // Check if the first node contains the value to be removed
    if (idp(t) == val) {
        head = Nextp(head);
        free(t);
        return head;
    }

    // Traverse the list to find the node with the specified value
    while (t != NULL && idp(t) != val) {
        q = t;
        t = Nextp(t);
    }

    // If the node with the specified value is found, remove it
    if (t != NULL) {
        Ass_adrp(q, Nextp(t)); // Correctly link previous node to next node
        FreePlayer(t); // Free memory
    }

    return head;
}
//===============================================================================================
// now spliting the list of questions into 3 lists (easy,hard and medium)
//this the same algorithme we did in the TD session
void insert_tail(Question** head, Question** tail, Question* newnode) { // insert a new node in the end 
    Ass_adrq(newnode, NULL); 

    if (*head == NULL) {
        *head = newnode; // First node in the list
    } else {
        Ass_adrq(*tail, newnode); // Link the previous tail to new node
    }
    
    *tail = newnode; // Update tail pointer
}
void split_questions_by_difficulty(Question* head, Question** listeasy, Question** listmedium, Question** listhard) {
    Question *tail_easy = NULL, *tail_medium = NULL, *tail_hard = NULL;
    *listeasy = NULL;
    *listmedium = NULL;
    *listhard = NULL;          // the same as we did in TD

    Question* ad = head;
    while (ad != NULL) {
        Question* newnode;
        Allocateq(&newnode);  
      // making a copy of the node 
        Ass_Qnb(newnode, question_number(ad));
        Ass_domain(newnode, Domain(ad));
        Ass_difficulty(newnode, ad->difficulty);
        Ass_content(newnode, Content(ad));
        Ass_answer(newnode, Answer(ad));

        int numoptions = 0;
        if (ad->difficulty == EASY) numoptions = 2;
        else if (ad->difficulty == MEDIUM) numoptions = 4;

        for (int i = 0; i < numoptions; i++) {
            Ass_option(newnode, i, GetOption(ad, i));
        }

        // Insert into respective difficulty list
        if (ad->difficulty == EASY) {
            insert_tail(listeasy, &tail_easy, newnode);  // moving easy questions to their list 
        } else if (ad->difficulty == MEDIUM) {
            insert_tail(listmedium, &tail_medium, newnode); // moving medium questions to their list 
        } else {
            insert_tail(listhard, &tail_hard, newnode);  //moving hard questions to their list 
        }

        ad = Nextq(ad);  // the next node 
    }
}

//===============================================================================================
//Randomly select a question from a domain ‘x’ with a given difficulty level ‘y’. 
// my idea is to create a list the contains the questions which contains a specified area and diffuculty 
/// we read the file and add these  questions to the list 
//then i will write an algorithme which selects a random node of the list and print the question , then 
//delete that question from the list and not from the file for the game later to prevent this random question 
//showing twice 
Question* listquestionswithspecifiedareaanddiff(Question* head, char* domain, Difficulty difficulty) {
    Question* new_head = NULL;     // head of the new list 
    Question* new_tail = NULL;    // tail for the new list 

    while (head != NULL) {
        if (strcmp(Domain(head), domain) == 0 && head->difficulty == difficulty) {
            Question* newnodee;
            Allocateq(&newnodee); // allocate a node 

            
            Ass_Qnb(newnodee, question_number(head)); //the question number 
            Ass_domain(newnodee, Domain(head)); //domain of the question 
            Ass_difficulty(newnodee, head->difficulty); // for the diffuculty 
            Ass_content(newnodee, Content(head)); //for the content 
            Ass_answer(newnodee, Answer(head));

            
            for (int i = 0; i < (difficulty == EASY ? 2 : (difficulty == MEDIUM ? 4 : 0)); i++) {
                Ass_option(newnodee, i, GetOption(head, i));
            }

            
            if (new_head == NULL) {
                new_head = newnodee;   // the new head 
            } else {
                Ass_adrq(new_tail, newnodee);  
            }
            new_tail = newnodee;  // Update tail
        }

        
        head = Nextq(head);  // pass the the next node of the old list which contains all the questions 
    }

    return new_head;   // returning head of the new list 
}
// now er write the function that select a random node from the list and print that question and free that node 
// we use the function srand but first we have to count the number of questions in the list we previously obtained
int qst_number(Question* head ){  // or the length of the list 
    int cmp = 0;
    Question* ad = head ;
    while (ad != NULL ){                //the same alorithme we saw in TD
        cmp++;
        ad = Nextq(ad);
    }
    return cmp;
}
Question* selectrandomquestion(Question** head) { //amd deleting it from the last using the function i write in the second question
    int count = qst_number(*head); // Count total questions
    if (count == 0) {
        printf("The list is empty.\n");
        return NULL;
    }

    srand(time(NULL));  // Seed the random number generator
    int random_nodenum = rand() % count;  // Generate a random number which not greater than list length

    Question* backup = *head;
    for (int i = 0; i < random_nodenum; i++) {
        backup = Nextq(backup);
    }

    int random_Q_number = question_number(backup);  //(each question has a unique number )
    *head = list_supp_val(*head, random_Q_number); // deleting the random question from the list 

    return backup;  // Return the removed question
}
//=======================================================================================================
// now calculating the score for a question 
int calculer_score(Players* contender , Question* question) { // the answer must be correct
    int score = 0; // assigning score to zero 
    Difficulty diff = get_difficulty(question);
    int is_favorite = 0;  // tried to use a boolean but i had errors 
    for (int i = 0; i < 3; i++) {
    if (strcmp(get_favarea(contender, i), Domain(question)) == 0) {
        is_favorite = 1;  // Ensures it's either 0 or 1
    }
}


    if (diff == EASY && is_favorite) {
        score = 1;                         // system scoring for easy questions 
    } else if (diff == EASY) {
        score = 2;
    } 
    else if (diff == MEDIUM && is_favorite) {
        score = 2;                                  // system scoring for medium questions 
    } else if (diff == MEDIUM) {
        score = 3;
    } 
    else if (diff == HARD && is_favorite) {
        score = 4;                                     // system scoring for hard question 
    } else if (diff == HARD) { 
        score = 5;
    }

    return score;
}
//===============================================================================================
// now begining a game question anwers then giving its score 
// we will use the functions we wrote previously
//level 1: 6 easy questions  6 medium and 3 hard questions 
//level 2: 5 easy 5 medium 5 hard 
//level 3: 2 easy 5 medium 8 hard
// we will use the function selectrandomquestion to select 15 random questions
// then we will print it and ask the player to answer them 
// then we will calculate the score and print it
// before each question the player is asked if he wants a question from his fav area ( he has 3 favorite areas)
// if he says yes we will select a random question from one of his favorite areas 
// if he says no we will select a random question from the list (not from his favorite areas)
void clear_all_spaces(char* str) {
    int i = 0, j = 0;
    
    while (str[i] != '\0') {  
        if (str[i] != ' ') {  
            str[j++] = str[i];
        }
        i++;  
    }
    
    str[j] = '\0';  
}


//turn all letters tu upercase in a srting 
void to_uppercase(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to clean a string (remove spaces and convert to uppercase)
void clean_string(char* str) {
    clear_all_spaces(str);
    to_uppercase(str);
}

char* select_random_fav_area(Players* player) { // to make su
    srand(time(NULL));  
    int random_index = rand() % 3;  // Choose a random favorite area
    return get_favarea(player, random_index);
}
bool is_favorite_domain(Players* player, const char* domain) {  // returns true if the area of the question is from favorite areas,otherwise returns false
    for (int i = 0; i < 3; i++) {
        if (strcmp(get_favarea(player, i), domain) == 0) {
            return true;
        }                                 
    }
    return false;
}
Question* select_random_question_for_player(Players* player, Question** easy_list, Question** medium_list, Question** hard_list) {
    char choice;
    printf("DO YOU WANT TO BE ASKED A QUESTION FROM YOUR FAV AREAS (Y/N) ");  // asking the player if he wants a qyestion from fav areas
    scanf(" %c", &choice);

    if (toupper(choice) == 'Y') {
        char* fav_area = select_random_fav_area(player); // select random from fav domains 
        Question* selected = NULL;

        // Try selecting from each difficulty
        if (!selected){
         selected = listquestionswithspecifiedareaanddiff(*easy_list, fav_area, EASY); //look  in easy questions
        }
        if (!selected) {
        selected = listquestionswithspecifiedareaanddiff(*medium_list, fav_area, MEDIUM); // if not found medium questions
        }
        if (!selected){
         selected = listquestionswithspecifiedareaanddiff(*hard_list, fav_area, HARD);//yhen hard
        }
        if (selected) {
            return selected; // if a question is found return it 
        }
        
        printf("SORRY BUT THERE IS NO SUCH QUESTION IN THE LIST WE WILL GIVE YOU A RANDOM ONE INSTEAD ..\n");
    }

    // If no favorite area question found or player chose 'N'
    int total = qst_number(*easy_list) + qst_number(*medium_list) + qst_number(*hard_list); // calculating the remaining questions
    if (total == 0) {
        return NULL;
    }
    int random = rand() % total; // generating arandom number 
    if (random < qst_number(*easy_list)){
     return selectrandomquestion(easy_list);  // select from the aesy questions
    }
    else if (random < qst_number(*easy_list) + qst_number(*medium_list)) {
    return selectrandomquestion(medium_list);  // select from medium questions
    }
    else{
     return selectrandomquestion(hard_list);//select from hard questions
    }
}
//===========================================================================================================
void DisplayAnsweredQuestions(Game *game) {
    for (int i = 0; i < 15; i++) {
        AnsweredQuestion aq = Get_AnsweredQuestion(game, i);
        if (Get_QstID(&aq) == 0) break;
        int score = Get_Score(&aq);
        const char* answer = Get_GivenAnswer(&aq);
        bool is_fav = Get_IsFavorite(&aq);
        if (score > 0) {
            printf("\033[1;32m"); 
        } else {
            printf("\033[1;31m"); 
        }
        printf("Q%d: ID:%d Score:%d ", i + 1, Get_QstID(&aq), score);
        if (is_fav) {
            printf("\033[1;33m[FAV] "); 
        }
        if (score > 0) {
            printf("\033[1;32m");
        } else {
            printf("\033[1;31m");
        }
        printf("Answer: '%s'\n", answer);
        printf("\033[0m");
    }
}
//======================================================================================================
Game* Ass_game(Players* player) { // alocating a game node 
    if (!player) return NULL;
    
    Game* game;
    AllocateGame(&game);
    if (!game) return NULL;

    Ass_PlayerID(game, idp(player));  //Assign the player id to the game 
    Ass_scoreofgame(game, 0);      // score of game before playing zero 
    Ass_adrg(game, NULL);           // assing to NULL 

    // Level selection
    int level;
    do {
        printf("\n==== Game Level Selection ====\n");
        printf("1. Level 1 (6 Easy, 6 Medium, 3 Hard)\n");
        printf("2. Level 2 (5 Easy, 5 Medium, 5 Hard)\n");
        printf("3. Level 3 (2 Easy, 5 Medium, 8 Hard)\n");
        printf("Enter level (1-3): ");
        scanf("%d", &level);
    } while (level < 1 || level > 3);
    
    Ass_GameLevel(game, level);  // assign the level after selecting it 
    return game;
}
//==========================================================================================================
Game* start_game(Players* player, Question** easy_list, Question** medium_list, Question** hard_list) {
    // Initialize game structure
    Game* game = Ass_game(player);
    if (!game) {
        printf("\033[1;31mFailed to initialize game!\033[0m\n");
        return NULL;
    }

    int level = Get_GameLevel(game);

    // Set question counts based on level
    int easy_needed, medium_needed, hard_needed;

    if (level == 1) {
        easy_needed = 6; medium_needed = 6; hard_needed = 3;
    } else if (level == 2) {
        easy_needed = 5; medium_needed = 5; hard_needed = 5;
    } else {  
        easy_needed = 2; medium_needed = 5; hard_needed = 8;
    }

    int total_questions = easy_needed + medium_needed + hard_needed; // Must be 15
    int score = 0, question_index = 0;

    printf("\n\033[1;34m=== Starting Game ===\033[0m\n");
    printf("\033[1;36mPlayer: %s | Level: %d\033[0m\n", psy(player), level);

    while (question_index < total_questions) {
        // Determine which difficulty to ask next
        Difficulty next_diff;
        if (easy_needed > 0 && qst_number(*easy_list) > 0) {
            next_diff = EASY;
        } else if (medium_needed > 0 && qst_number(*medium_list) > 0) {
            next_diff = MEDIUM;
        } else if (hard_needed > 0 && qst_number(*hard_list) > 0) {
            next_diff = HARD;
        } else {
            printf("\033[1;31mNo more questions available!\033[0m\n");
            break;
        }

        Question* q = NULL;
        bool is_favorite = false;
        
        char fav_choice;
        printf("\n\033[1;33mQuestion %d/%d\033[0m\n", question_index+1, total_questions);
        printf("\033[1;33mDo you want a question from your favorite areas? (Y/N): \033[0m");
        scanf(" %c", &fav_choice);

        if (toupper(fav_choice) == 'Y') {
            char* fav_area = select_random_fav_area(player);
            Question** current_list = (next_diff == EASY) ? easy_list : (next_diff == MEDIUM) ? medium_list : hard_list;
            Question* current = *current_list;
            Question* prev = NULL;
            while (current && !q) {
                if (strcmp(Domain(current), fav_area) == 0) {
                    q = current;
                    is_favorite = true;
                    if (prev) Ass_adrq(prev, Nextq(current));
                    else *current_list = Nextq(current);
                    Ass_adrq(q, NULL);
                }
                prev = current;
                current = Nextq(current);
            }
        }
        
        if (!q) {
            q = (next_diff == EASY) ? selectrandomquestion(easy_list) :
                (next_diff == MEDIUM) ? selectrandomquestion(medium_list) :
                selectrandomquestion(hard_list);
            if (q) is_favorite = is_favorite_domain(player, Domain(q));
        }

        if (!q) {
            printf("\033[1;31mNo questions available!\033[0m\n");
            continue;
        }

        // Initialize AnsweredQuestion structure
        AnsweredQuestion aq;
        Ass_QstID(&aq, question_number(q));
        Ass_Score(&aq, 0);
        Ass_IsFavorite(&aq, is_favorite);
        Ass_GivenAnswer(&aq, "");

        printf("\n\033[1;34m=====================================================\033[0m\n");
        printf("\033[1;36m                    QUESTION\033[0m\n");
        printf("\033[1;34m=====================================================\033[0m\n");
        printf("\033[1;33m Difficulty: %s\033[0m\n", DifficultyToString(q->difficulty));
        printf("\n\033[1;36m %s\033[0m\n", Content(q));
        printf("\033[1;34m-----------------------------------------------------\033[0m\n");
    
        if (q->difficulty != HARD) {
            int num_options = (q->difficulty == EASY) ? 2 : 4;
            printf("\n\033[1;36m Options:\033[0m\n");
            for (int i = 0; i < num_options; i++) {
                printf("  \033[1;34m%d) %s\033[0m\n", i + 1, GetOption(q, i));
            }
            printf("\033[1;34m-----------------------------------------------------\033[0m\n");
    
            int choice;
            do {
                printf("\033[1;33m Your choice (1-%d): \033[0m", num_options);
                scanf("%d", &choice);
            } while (choice < 1 || choice > num_options);
    
            Ass_GivenAnswer(&aq, GetOption(q, choice - 1));
        } else {
            char player_answer[256];
            printf("\n\033[1;33m  Enter your answer: \033[0m");
            scanf(" %[^\n]", player_answer);
            Ass_GivenAnswer(&aq, player_answer);
        }
    
        printf("\n\033[1;32m Answer Submitted!\033[0m\n");
        printf("\033[1;34m=====================================================\033[0m\n");

        // Check answer and calculate score
        clean_string(Get_GivenAnswer(&aq));
        char correct[512];
        strcpy(correct, Answer(q));
        clean_string(correct);

        if (strcmp(Get_GivenAnswer(&aq), correct) == 0) {
            int q_score = calculer_score(player, q);
            Ass_Score(&aq, q_score);
            score += q_score;
            printf("\033[1;32mCorrect! +%d points\033[0m\n", q_score);
        } else {
            printf("\033[1;31mWrong! Correct answer: %s\033[0m\n", Answer(q));
        }

        // Store in game's question array
        Ass_AnsweredQuestion(game, question_index, aq);
        question_index++;

        // Update counters
        switch (next_diff) {
            case EASY: easy_needed--; break;
            case MEDIUM: medium_needed--; break;
            case HARD: hard_needed--; break;
        }

        FreeQuestion(q); // Delete the question 
    }

    // Update game and player stats
    Ass_scoreofgame(game, score);
    Ass_numberofgamesplayed(player, numberofgames(player) + 1);
    Ass_totalscore(player, scorep(player) + score);

    printf("\n\033[1;34m=== Game Over ===\033[0m\n");
    printf("\033[1;36mFinal Score: %d\033[0m\n", score);
    
    return game;
}

//======================================================================================
//now for the 7th question
void add_game(Game** listofgames, Game* new_game) {
    if (!new_game) return;

    if (*listofgames == NULL) {  // Correct NULL check
        *listofgames = new_game;  // First node
    } else {
        Game* bck = *listofgames;
        while (Nextg(bck)) {  // Traverse to the last node
            bck = Nextg(bck);
        }
        Ass_adrg(bck, new_game);  // Link new node
    }
}

int calculate_total_score(Players* player, Game* game_list) {
    if (!player || !game_list) {
        printf("This player or game does not exist.\n");
        return 0;
    }

    int total_score = 0;
    Game* bck = game_list;

    while (bck != NULL) {
        if (Get_PlayerID(bck) == idp(player)) {  // Match game with player
            total_score += Get_scoreofgame(bck);
        }
        bck = Nextg(bck);  // Move to next game
    }

    return total_score;
}
//====================================================================================
void swap_players(Players* a, Players* b) { // swapping two players nodes 
    //we save a data in a tmp and do the swapping 
    // Swap ID
    int temp_id = idp(a);
    Ass_ID(a, idp(b));
    Ass_ID(b, temp_id);
    // Swaping the nickname 
    char temp_name[50];
    strcpy(temp_name, psy(a));
    Ass_pseudonym(a, psy(b));
    Ass_pseudonym(b, temp_name);
    // Swap Favorite Areas 
    char temp_fav[3][100];
    for (int i = 0; i < 3; i++) {
        strcpy(temp_fav[i], get_favarea(a, i));
        Ass_favarea(a, i, get_favarea(b, i));
        Ass_favarea(b, i, temp_fav[i]);
    }
    // Swap Number of Games Played
    int temp_games = numberofgames(a);
    Ass_numberofgamesplayed(a, numberofgames(b));
    Ass_numberofgamesplayed(b, temp_games);
    // Swap Registration Date
    char temp_date[20];  // we store the reg date 
    strcpy(temp_date, reg_date(a));
    Ass_registrationdate(a, reg_date(b));
    Ass_registrationdate(b, temp_date);
    // Swap Total Score
    int temp_score = scorep(a);
    Ass_totalscore(a, scorep(b));
    Ass_totalscore(b, temp_score);
}

void Bubble_sorting_numbersofgamesplayed(Players* head) { // as we did in the TD
    if (!head || !Nextp(head)) return ; 

    bool sorting;
    Players *bck, *next_player;
    
    do {
        sorting = false;
        bck = head;

        while (Nextp(bck) != NULL) {
            next_player = Nextp(bck);

            // Compare number of games played 
            if (numberofgames(bck) < numberofgames(next_player)) {
                swap_players(bck, next_player); // swapping 
                sorting = true;
            }
            bck = Nextp(bck);
        }
    } while (sorting);
}
void Bubble_sorting_totalscore(Players* head){ // same as the previous function
    if (!head || !Nextp(head)) return ; 

    bool sorting;
    Players *bck, *next_player;
    
    do {
        sorting = false;
        bck = head;

        while (Nextp(bck) != NULL) {
            next_player = Nextp(bck);

            // Compare number of games played 
            if (scorep(bck) < scorep(next_player)) {
                swap_players(bck, next_player); // swapping 
                sorting = true;
            }
            bck = Nextp(bck);
        }
    } while (sorting);

}
//========================================================================================

void display_menu() {
    printf("\n\033[1;33m===== Q&A Game Management System =====\033[0m\n");
    printf("\033[1;36m1.\033[0m Manage Questions\n");
    printf("\033[1;36m2.\033[0m Manage Players\n");
    printf("\033[1;36m3.\033[0m Split Questions by Difficulty\n");
    printf("\033[1;36m4.\033[0m Select Random Question\n");
    printf("\033[1;36m5.\033[0m Calculate Score for a Question\n");
    printf("\033[1;36m6.\033[0m Play a Game\n");
    printf("\033[1;36m7.\033[0m Calculate Player's Total Score\n");
    printf("\033[1;36m8.\033[0m Sort Players\n");
    printf("\033[1;36m0.\033[0m Exit\n");
    printf("\033[1;33m====================================\033[0m\n");
    printf("\033[1;32mEnter your choice: \033[0m");
}

void question_menu() {
    printf("\n\033[1;33m===== Question Management =====\033[0m\n");
    printf("\033[1;36m1.\033[0m Add a Question\n");
    printf("\033[1;36m2.\033[0m Delete a Question\n");
    printf("\033[1;36m3.\033[0m Display All Questions\n");
    printf("\033[1;36m0.\033[0m Back to Main Menu\n");
    printf("\033[1;33m==============================\033[0m\n");
    printf("\033[1;32mEnter your choice: \033[0m");
}

void player_menu() {
    printf("\n\033[1;33m===== Player Management =====\033[0m\n");
    printf("\033[1;36m1.\033[0m Add a Player\n");
    printf("\033[1;36m2.\033[0m Delete a Player\n");
    printf("\033[1;36m3.\033[0m Display All Players\n");
    printf("\033[1;36m0.\033[0m Back to Main Menu\n");
    printf("\033[1;33m============================\033[0m\n");
    printf("\033[1;32mEnter your choice: \033[0m");
}

void sort_menu() {
    printf("\n\033[1;33m===== Sort Players =====\033[0m\n");
    printf("\033[1;36m1.\033[0m Sort by Number of Games Played\n");
    printf("\033[1;36m2.\033[0m Sort by Total Score\n");
    printf("\033[1;36m0.\033[0m Back to Main Menu\n");
    printf("\033[1;33m=======================\033[0m\n");
    printf("\033[1;32mEnter your choice: \033[0m");
}
int main() {
    // Initialize data structures
    Question* question_list = filling_QUESTION();
    Question* easy_list = NULL;
    Question* medium_list = NULL;
    Question* hard_list = NULL;
    
    Players* player_list = NULL;
    Game* game_list = NULL;
    
    int choice, sub_choice, id;
    char domain[30], answer[512];
    Difficulty difficulty;
    
    do {
        display_menu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: // Manage Questions
                do {
                    question_menu();
                    scanf("%d", &sub_choice);
                    
                    switch(sub_choice) {
                        case 1: // Add Question
                            add_q_file();
                            // Reload questions to include the new one
                            free_questions(question_list);
                            question_list = filling_QUESTION();
                            break;
                            
                        case 2: // Delete Question
                            printf("Enter question ID to delete: ");
                            scanf("%d", &id);
                            question_list = list_supp_val(question_list, id);
                            
                            break;
                            
                        case 3: // Display Questions
                            printing_questions(question_list);
                            break;
                            
                        case 0: // Back to main
                            break;
                            
                        default:
                            printf("Invalid choice!\n");
                    }
                } while(sub_choice != 0);
                break;
                
            case 2: // Manage Players
                do {
                    player_menu();
                    scanf("%d", &sub_choice);
                    
                    switch(sub_choice) {
                        case 1: // Add Player
                            {
                                Players* new_player = create_player(player_list, question_list);
                                player_list = add_player(player_list, new_player);
                            }
                            break;
                            
                        case 2: // Delete Player
                            printf("Enter player ID to delete: ");
                            scanf("%d", &id);
                            player_list = list_supp_player(player_list, id);
                            break;
                            
                        case 3: // Display Players
                            display_players(player_list);
                            break;
                            
                        case 0: // Back to main
                            break;
                            
                        default:
                            printf("Invalid choice!\n");
                    }
                } while(sub_choice != 0);
                break;
                
            case 3: // Split Questions by Difficulty
                if (easy_list || medium_list || hard_list) {
                    free_questions(easy_list);
                    free_questions(medium_list);
                    free_questions(hard_list);
                }
                split_questions_by_difficulty(question_list, &easy_list, &medium_list, &hard_list);
                printf("\nQuestions split by difficulty:\n");
                printf("Easy questions: %d\n", qst_number(easy_list));
                printing_questions(easy_list);
                printf("============================================================================\n");
                printf("Medium questions: %d\n", qst_number(medium_list));
                printing_questions(medium_list);
                printf("==========================================================================\n");
                printf("Hard questions: %d\n", qst_number(hard_list));
                printing_questions(hard_list);
                break;
                
            case 4: // Select Random Question
                if (!easy_list || !medium_list || !hard_list) {
                    printf("Please split questions by difficulty first (option 3)!\n");
                    break;
                }
                
                printf("Enter domain: ");
                scanf("%s", domain);
                printf("Enter difficulty (0-Easy, 1-Medium, 2-Hard): ");
                scanf("%d", (int*)&difficulty);
                
                Question* filtered_list = listquestionswithspecifiedareaanddiff(
                    question_list, domain, difficulty);
                
                if (filtered_list) {
                    Question* random_q = selectrandomquestion(&filtered_list);
                    if (random_q) {
                        printf("\nRandom Question:\n");
                        
                       
                        printf("Difficulty: %s\n", DifficultyToString(random_q->difficulty));
                        printf("Content: %s\n", Content(random_q));
                        
                        if (random_q->difficulty != HARD) {
                            printf("Options:\n");
                            int num_options = (random_q->difficulty == EASY) ? 2 : 4;
                            for (int i = 0; i < num_options; i++) {
                                printf("%d. %s\n", i+1, GetOption(random_q, i));
                            }
                        }
                        
                        printf("Answer: %s\n", Answer(random_q));
                        FreeQuestion(random_q);
                    } else {
                        printf("No questions available in this category!\n");
                    }
                    free_questions(filtered_list);
                } else {
                    printf("No questions found for this domain and difficulty!\n");
                }
                break;
                
            case 5: // Calculate Score for a Question
                if (!player_list) {
                    printf("No players registered yet!\n");
                    break;
                }
                
                printf("Enter player ID: ");
                scanf("%d", &id);
                
                Players* player = player_list;
                while (player && idp(player) != id) {
                    player = Nextp(player);
                }
                
                if (!player) {
                    printf("Player not found!\n");
                    break;
                }
                
                printf("Enter question ID: ");
                scanf("%d", &id);
                
                Question* q = question_list;
                while (q && question_number(q) != id) {
                    q = Nextq(q);
                }
                
                if (!q) {
                    printf("Question not found!\n");
                    break;
                }
                
                printf("Enter your answer: ");
                scanf(" %[^\n]", answer);
                
                // Check if answer is correct
                if (strcmp(answer, Answer(q)) == 0) {
                    int score = calculer_score(player, q);
                    printf("Correct! Score: %d\n", score);
                } else {
                    printf("Incorrect! The correct answer is: %s\n", Answer(q));
                }
                break;
                
            
                case 6: // Play a Game
                if (!player_list) {
                    printf("No players registered yet!\n");
                    break;
                }
                
                printf("Enter player ID: ");
                scanf("%d", &id);
                
                Players* game_player = player_list;
                while (game_player && idp(game_player) != id) {
                    game_player = Nextp(game_player);
                }
                
                if (!game_player) {
                    printf("Player not found!\n");
                    break;
                }
                
                if (!easy_list || !medium_list || !hard_list) {
                    printf("Please split questions by difficulty first (option 3)!\n");
                    break;
                }
                
                Game* new_game = start_game(game_player, &easy_list, &medium_list, &hard_list);
                if (new_game) {
                    add_game(&game_list, new_game);
                    
                    // Display game statistics
                    printf("\n=== Game Statistics ===\n");
                    printf("Player: %s (ID: %d)\n", psy(game_player), idp(game_player));
                    printf("Game Level: %d\n", Get_GameLevel(new_game));
                    printf("Final Score: %d\n\n", Get_scoreofgame(new_game));
                    
                    printf("Question Details:\n");
                    DisplayAnsweredQuestions(new_game);
                    
                    printf("\n\nPlayer Updated Stats:\n");
                    printf("Total Games Played: %d\n", numberofgames(game_player));
                    printf("Total Score: %d\n", scorep(game_player));
                }
                break;
                
            case 7: // Calculate Player's Total Score
                if (!player_list) {
                    printf("No players registered yet!\n");
                    break;
                }
                
                printf("Enter player ID: ");
                scanf("%d", &id);
                
                Players* score_player = player_list;
                while (score_player && idp(score_player) != id) {
                    score_player = Nextp(score_player);
                }
                
                if (!score_player) {
                    printf("Player not found!\n");
                    break;
                }
                
                int total_score = calculate_total_score(score_player, game_list);
                printf("Total score for player %s (ID: %d): %d\n", 
                       psy(score_player), idp(score_player), total_score);
                break;
                
            case 8: // Sort Players
                if (!player_list) {
                    printf("No players registered yet!\n");
                    break;
                }
                
                do {
                    sort_menu();
                    scanf("%d", &sub_choice);
                    
                    switch(sub_choice) {
                        case 1: // Sort by games played
                            Bubble_sorting_numbersofgamesplayed(player_list);
                            printf("\nPlayers sorted by number of games played:\n");
                            display_players(player_list);
                            break;
                            
                        case 2: // Sort by total score
                            Bubble_sorting_totalscore(player_list);
                            printf("\nPlayers sorted by total score:\n");
                            display_players(player_list);
                            break;
                            
                        case 0: // Back to main
                            break;
                            
                        default:
                            printf("Invalid choice!\n");
                    }
                } while(sub_choice != 0);
                break;
                
            case 0: // Exit
                printf("Exiting...\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);
    
    // Clean up memory
    free_questions(question_list);
    free_questions(easy_list);
    free_questions(medium_list);
    free_questions(hard_list);
    free_players(player_list);
    
    // Need to implement free_games function if you have one
    // free_games(game_list);
    
    return 0;
}
