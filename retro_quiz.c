#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>   
#include <windows.h> 

// --- Nastroiki (Settings) ---
#define MAX_QUESTIONS       20
#define GAME_LENGTH         7   // Kolko vuprosa da ima v edna igra

// --- Cvetove (Colors) ---
#define COLOR_MAIN          "\x1b[1;32m" // Svetlo zeleno
#define COLOR_DIM           "\x1b[0;32m" // Tumno zeleno (za fon)
#define COLOR_ERROR         "\x1b[1;31m" // Cherveno
#define COLOR_WARN          "\x1b[1;33m" // Julto
#define COLOR_TEXT          "\x1b[1;37m" // Bqlo
#define COLOR_RESET         "\x1b[0m"
#define COLOR_INVERT        "\x1b[7m"    // Obrucha cveta za markirano

// --- Butoni (Key Codes) ---
#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_ENTER 13

// Strukturata za vseki vupros
typedef struct {
    char text[256];
    char answers[4][128];
    int correct_idx;     // Indeks na verniq otgovor (0-3)
} Question;

// Bazata danni s vuprosi.
// Hardcoded e, zashtoto e po-lesno otkolkoto da chetem failove.
Question all_questions[MAX_QUESTIONS] = {
    { "What does the 'C' in the CIA Triad stand for?", {"Control", "Confidentiality", "Computer", "Certification"}, 1 },
    { "Which attack involves overwhelming a server with traffic?", {"Phishing", "SQL Injection", "DDoS", "XSS"}, 2 },
    { "What is 'Phishing'?", {"Network scanning", "Deceptive emails to steal info", "Encrypting files", "Password guessing"}, 1 },
    { "What is a 'Zero-Day' vulnerability?", {"A flaw unknown to the vendor", "A virus that deletes itself", "A patch released on day 0", "A firewall rule"}, 0 },
    { "What is the purpose of a VPN?", {"Faster internet", "Secure, encrypted tunnel", "To clean viruses", "To host websites"}, 1 },
    { "Which password is the strongest?", {"Password123", "Admin2024", "Tr0ub4dor&3", "ilovecats"}, 2 },
    { "What is 'Social Engineering'?", {"Designing social apps", "Manipulating people for info", "Building server rooms", "Coding in Python"}, 1 },
    { "What is 'Ransomware'?", {"Free antivirus", "Hardware theft", "Malware requesting payment", "Spyware"}, 2 },
    { "What does 2FA stand for?", {"Two-Factor Authorization", "Two-Factor Authentication", "Two-Fast Algorithms", "To Fight Attackers"}, 1 },
    { "Which port is standard for HTTPS?", {"80", "21", "443", "22"}, 2 },
    { "What is a 'White Hat' hacker?", {"Malicious attacker", "Ethical security tester", "Govt spy", "Script kiddie"}, 1 },
    { "What does SQL Injection target?", {"The Firewall", "The Database", "RAM", "Network Switch"}, 1 },
    { "What is a 'Keylogger'?", {"Door unlocker", "Records keystrokes", "Password manager", "Key generator"}, 1 },
    { "What is the function of a Firewall?", {"Cooling the CPU", "Filtering network traffic", "WiFi booster", "Password storage"}, 1 },
    { "What is a 'Botnet'?", {"Network of infected PCs", "Robot factory", "Secure intranet", "Chat bot"}, 0 },
    { "What is 'Hashing'?", {"Reversing encryption", "One-way data transformation", "File compression", "IP masking"}, 1 },
    { "What is a 'Man-in-the-Middle' attack?", {"Intercepting comms", "Stealing a server", "Guessing passwords", "Router crash"}, 0 },
    { "What allows an attacker to hide root access?", {"Virus", "Trojan", "Rootkit", "Worm"}, 2 },
    { "What is 'Brute Forcing'?", {"Physical damage", "Trying all passwords", "Network overload", "SQL Injection"}, 1 },
    { "What does HTTPS ensure over HTTP?", {"Speed", "Encryption", "Lower Cost", "Better Graphics"}, 1 }
};

// Funkciya za izchistvane na ekrana
void clean_screen() {
    system("cls");
}

// Zvukovi efekti (da ne pishem Beep vseki put)
void play_sound(int success) {
    if(success) {
        Beep(1500, 100); // Visok ton
        Beep(2000, 150);
    } else {
        Beep(300, 400);  // Nise ton (Greshka)
    }
}

// Algoritum za razburkvane (Fisher-Yates)
// Polzvame pointeri za da promenim originalniq masiv
void shuffle_db(Question *db, int count) {
    for (int i = 0; i < count - 1; i++) {
        // Generirane na sluchain indeks
        int j = i + rand() / (RAND_MAX / (count - i) + 1);
        
        // Razmqna
        Question temp = db[j];
        db[j] = db[i];
        db[i] = temp;
    }
}

// Vizualizaciya na vuprosa i navigaciya
int run_quiz_screen(Question q, int index) {
    int cursor = 0;
    int key_input = 0;

    while (1) {
        clean_screen();
        
        // Header na igrata
        printf("  %s+----------------------------------------+%s\n", COLOR_DIM, COLOR_RESET);
        printf("  %s  SECURITY QUIZ // QUESTION %d of %d      %s\n", COLOR_MAIN, index, GAME_LENGTH, COLOR_RESET);
        printf("  %s+----------------------------------------+%s\n\n", COLOR_DIM, COLOR_RESET);

        // Samiyat vupros
        printf("  %s%s%s\n\n", COLOR_TEXT, q.text, COLOR_RESET);

        // Cikul za otgovorite
        for(int i = 0; i < 4; i++) {
            if (i == cursor) {
                // Ako e izbran, slagame background cvyat
                printf("    %s > %s %s \n", COLOR_INVERT, q.answers[i], COLOR_RESET);
            } else {
                printf("      %s %s\n", COLOR_DIM, q.answers[i], COLOR_RESET);
            }
        }
        
        // Promenihme teksta 
        printf("\n  %s[UP/DOWN: Select | ENTER: Confirm]%s", COLOR_DIM, COLOR_RESET);

        key_input = _getch(); 

        // 224 oznachava che e specialen buton (strelki)
        if (key_input == 224) { 
            key_input = _getch(); // Chetem vtoriq kod
            switch(key_input) {
                case KEY_UP: 
                    if(cursor > 0) cursor--; 
                    break;
                case KEY_DOWN: 
                    if(cursor < 3) cursor++; 
                    break;
            }
        } 
        else if (key_input == KEY_ENTER) {
            return cursor; // Vrushtame izbora na potrebitelq
        }
    }
}

// Ekran za kraen rezultat - Opravihme vizualizaciyata
int show_end_screen(int points, int max) {
    int cursor = 0;
    float percent = (float)points / max * 100;
    
    char *theme_color;
    char *rank_text;
    
    // Opredelyane na ranga spored rezultata
    if(percent == 100) {
        theme_color = COLOR_MAIN;
        rank_text = "CISO (Chief Information Security Officer)";
    } else if (percent >= 80) {
        theme_color = COLOR_DIM;
        rank_text = "SECURITY ANALYST";
    } else if (percent >= 50) {
        theme_color = COLOR_WARN;
        rank_text = "JUNIOR ADMIN";
    } else {
        theme_color = COLOR_ERROR;
        rank_text = "SYSTEM COMPROMISED";
    }

    while(1) {
        clean_screen();
        printf("\n");
        printf("  %s+========================================+%s\n", theme_color, COLOR_RESET);
        printf("  %s|        SYSTEM SECURITY AUDIT           |%s\n", theme_color, COLOR_RESET);
        printf("  %s+========================================+%s\n\n", theme_color, COLOR_RESET);

        printf("    SCORE DETECTED : %d / %d\n", points, max);
        printf("    INTEGRITY      : %.0f%%\n", percent);
        printf("    ASSIGNED RANK  : %s%s%s\n\n", theme_color, rank_text, COLOR_RESET);

        // Progress bar logika - napravih go po-dalug (20 bloka)
        printf("    ANALYSIS : [");
        
        // Tuk pravim po-detailna skala (20 bloka vmesto 10)
        int filled = (int)((percent / 100) * 20); 
        
        for(int i=0; i<20; i++) {
            if(i < filled) printf("%s#%s", theme_color, COLOR_RESET);
            else printf(".");
        }
        printf("]\n\n");

        printf("  %s------------------------------------------%s\n\n", COLOR_DIM, COLOR_RESET);

        // Menu za restart
        char *menu_items[] = {"RE-SCAN SYSTEM", "DISCONNECT"};
        
        for(int i = 0; i < 2; i++) {
            if (i == cursor) printf("      %s   %s   %s\n", COLOR_INVERT, menu_items[i], COLOR_RESET);
            else printf("          %s   \n", menu_items[i]);
        }

        int k = _getch();
        if (k == 224) { 
            k = _getch(); 
            if(k == KEY_UP && cursor > 0) cursor--;
            if(k == KEY_DOWN && cursor < 1) cursor++;
        } 
        else if (k == KEY_ENTER) {
            return (cursor == 0); // 1 = igraem pak, 0 = izhod
        }
    }
}

int main(void)
{
    // Sluchaino chislo sprqmo vremeto
    srand(time(NULL)); 
    
    // Kopirame bazata danni v lokalna promenliva za da q burkame
    Question current_game[MAX_QUESTIONS];
    memcpy(current_game, all_questions, sizeof(all_questions));

    int active = 1;

    while(active) {
        // Razburkvame predi vsqka nova igra
        shuffle_db(current_game, MAX_QUESTIONS);

        int total_score = 0;

        for (int i = 0; i < GAME_LENGTH; i++)
        {
            // +1 zashtoto indeksite zapochvat ot 0
            int user_choice = run_quiz_screen(current_game[i], i+1);

            clean_screen();
            printf("\n\n");
            
            // Proverka dali e varen otgovora
            if (user_choice == current_game[i].correct_idx) {
                total_score++;
                play_sound(1); // Zvuk za uspeh
                printf("  %sACCESS GRANTED [ OK ]%s\n", COLOR_MAIN, COLOR_RESET);
            } else {
                play_sound(0); // Zvuk za greshka
                printf("  %sACCESS DENIED [ FAIL ]%s\n", COLOR_ERROR, COLOR_RESET);
                printf("  Correct protocol: %s\n", current_game[i].answers[current_game[i].correct_idx]);
            }
            
            printf("\n  Press any key to continue...");
            _getch();
        }

        // Pokazvame rezultata i pitame za nova igra
        active = show_end_screen(total_score, GAME_LENGTH);
    }
    
    clean_screen();
    printf("System Halted.\n");
    return 0;
}