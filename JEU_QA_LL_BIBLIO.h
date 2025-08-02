#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <stdbool.h>
typedef struct Player {
    int ID;
    char pseudonym[50];
    char registration_date[20]; 
    char favorite_areas[3][100]; // we assume each player have 3 favorite areas 
    int number_of_games_played ; 
    int total_score ; 
    struct Player *next;
} Players;
//=============================================================
typedef enum { EASY, MEDIUM, HARD } Difficulty; /*
EASY   = 0
MEDIUM = 1
HARD   = 2
*/
typedef struct Question {
    int Q_number;
    char domain[30];
    Difficulty difficulty;
    char content[512];
    char options[4][512]; // max options and MAX STR LENGTH
    char answer[512];
    struct Question *next;  // Pointer to the next question
}   Question;
//===============================================================
typedef struct {
    int qst_id ;
    char answer[256];
    int score_of_qst;    //how many points the player gain if he correctly answer the question
    bool is_favorite_area; // Indicates if the question is in the player's favorite area.
} AnsweredQuestion;

typedef struct Game {
    int player_id;
    int game_level;
    AnsweredQuestion questions[15];   //thre is  max 15 questions per game 
    int scoreofthegame ;
    struct Game *next;
}Game;
//===========================================================================
void Allocatep(Players **p) {
    *p = (Players*)malloc(sizeof(Players));
}

void Ass_ID(Players *P, int id) {
    P->ID = id;
}

void Ass_pseudonym(Players *P, char pseudonymm[]) {
    strcpy(P->pseudonym, pseudonymm); 
}

void Ass_registrationdate(Players *P, char registrationdate[]) {
    strcpy(P->registration_date, registrationdate);
}

void Ass_numberofgamesplayed(Players *P, int nbgames) {
    P->number_of_games_played = nbgames;
}

void Ass_totalscore(Players *P, int score) {
    P->total_score = score;
}
void Ass_favarea(Players *P, int index, char favoritearea[]) {
    if (index >= 0 && index < 5) {
        strcpy(P->favorite_areas[index], favoritearea);
    } 
}
void Ass_adrp(Players *P, Players *Q) {
    P->next = Q;  // Set the next pointer of P to point to Q
}

Players* Nextp(Players *P) {
    return P->next;  // Return the next node in the list
}

int idp(Players *P) {
    return P->ID;
}

int scorep(Players *P) {
    return P->total_score;
}

char *reg_date(Players *P) {
    return P->registration_date;
}

int numberofgames(Players *P) {
    return P->number_of_games_played;
}
char *psy(Players *P) {
    return P->pseudonym;
}
char *get_favarea(Players *P, int index) {
    
    if (index >= 0 && index < 3) {
        return P->favorite_areas[index];
    }
    return NULL;
}

void FreePlayer(Players *P) {
    free(P);
}

//===============================================================

void Allocateq(Question **p) {
    *p = (Question*)malloc(sizeof(Question));
}

// Setters
void Ass_domain(Question *P, char domainn[]) {
    strcpy(P->domain, domainn);
}

void Ass_content(Question *P, char contentn[]) {
    strcpy(P->content, contentn);
}

void Ass_option(Question *P, int index, char optionn[]) {
    if (index >= 0 && index < 4) {
        strcpy(P->options[index], optionn);
    }
}

void Ass_answer(Question *P, char answern[]) {
    strcpy(P->answer, answern);
}

void Ass_Qnb(Question *P, int QNB) {
    P->Q_number = QNB;
}

void Ass_difficulty(Question *P, Difficulty difficultyn) {
    P->difficulty = difficultyn;
}

void Ass_adrq(Question *P, Question *Q) {
    P->next = Q;
}


Question* Nextq(Question *P) {
    return P->next;
}

int question_number(Question *P) {
    return P->Q_number;
}

char* DifficultyToString(Difficulty d) {
    switch (d) {
        case EASY: return "Easy";
        case MEDIUM: return "Medium";
        case HARD: return "Hard";
        default: return "Unknown";
    }
}

char *Answer(Question *P) {
    return P->answer;
}

char *GetOption(Question *P, int index) {
    static char invalid_msg[] = "Invalid Index";
    if (index >= 0 && index < 4) {
        return P->options[index];
    }
    return invalid_msg;
}
Difficulty get_difficulty(Question* q) {
    if (q != NULL) {
        return q->difficulty;  
    } else {
        return EASY;  
    }
}


char *Content(Question *P) {
    return P->content;
}

char *Domain(Question *P) {
    return P->domain;
}

void FreeQuestion(Question *P) {
    free(P);
}

//============================================================================================
// Function to allocate memory for a new Game
void AllocateGame(Game **g) {
    *g = (Game*)malloc(sizeof(Game));
}
void Ass_PlayerID(Game *G, int id) {
    G->player_id = id;
}
void Ass_GameLevel(Game *G, int level) {  
    G->game_level = level;
}

void Ass_AnsweredQuestion(Game *G, int index, AnsweredQuestion AQ) {
    if (index >= 0 && index < 15) {
        G->questions[index] = AQ;
    } 
}



void Ass_adrg(Game *G, Game *NextG) {
    G->next = NextG;
}

Game* Nextg(Game *G) {
    return G->next;
}
int Get_PlayerID(Game *G) {
    return G->player_id;
}

int  Get_GameLevel(Game *G) {
    return G->game_level;
}
AnsweredQuestion Get_AnsweredQuestion(Game *G, int index) {
    if (index >= 0 && index < 15) {
        return G->questions[index];
    }
    AnsweredQuestion empty = {0};  
    return empty;
}

void FreeGame(Game *G) {
    free(G);
}
int Get_scoreofgame(Game *G) {
    return G->scoreofthegame;
}
void Ass_scoreofgame(Game *G, int sco) {
    G->scoreofthegame = sco;
}

//====================================================================================
void Ass_Score(AnsweredQuestion *answered, int score) {
    answered->score_of_qst = score;
}

void Ass_IsFavorite(AnsweredQuestion *answered, bool is_fav) {
    answered->is_favorite_area = is_fav;
}

void Ass_GivenAnswer(AnsweredQuestion *answered, char answer[]) {
    strcpy(answered->answer, answer);
}
int Get_Score(AnsweredQuestion *answered) {
    return answered->score_of_qst;
}

bool Get_IsFavorite(AnsweredQuestion *answered) {
    return answered->is_favorite_area;
}

char* Get_GivenAnswer(AnsweredQuestion *answered) {
    return answered->answer;
}
void Ass_QstID(AnsweredQuestion *answered, int id) {
    answered->qst_id = id;
}
int Get_QstID(AnsweredQuestion *answered) {
    return answered->qst_id;
}


