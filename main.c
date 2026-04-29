#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include <ctype.h>

// Key Definitions
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13
#define KEY_ESC 27
#define KEY_SPACE 32

// Windows Colors
#define LIGHTCYAN 11
#define LIGHTGREEN 10
#define YELLOW 14
#define LIGHTRED 12
#define WHITE 15
#define DARKGRAY 8
#define DEFAULT_COLOR 7

// Data Structure
typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

Contact directory[200];
int contactCount = 0;
HANDLE hConsoleOut;

// --- UI UTILITY FUNCTIONS ---

void initConsole() {
    hConsoleOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTitle("Advanced Phonebook System");
}
// go to specigic coordinate of the display
void gotoxy(int x, int y) {
    COORD c = { (short)x, (short)y };
    SetConsoleCursorPosition(hConsoleOut, c);
}
// set the coour of the text
void setColor(int color) {
    SetConsoleTextAttribute(hConsoleOut, color);
}
//hide the cursor when keboard input
void hideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(hConsoleOut, &info);
}
//show cursor when text input
void showCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 20;
    info.bVisible = TRUE;
    SetConsoleCursorInfo(hConsoleOut, &info);
}
// draw the ui box at the centre of the screen 
void drawCenteredBox(int width, int height, int *left, int *top) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsoleOut, &csbi);
    int screenWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int screenHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    *left = (screenWidth - width) / 2;
    *top = (screenHeight - height) / 2;

    setColor(LIGHTGREEN);
    gotoxy(*left, *top); printf("%c", 201);
    for (int i = 1; i < width; i++) printf("%c", 205);
    printf("%c", 187);

    for (int i = 1; i < height; i++) {
        gotoxy(*left, *top + i); printf("%c", 186);
        gotoxy(*left + width, *top + i); printf("%c", 186);
    }

    gotoxy(*left, *top + height); printf("%c", 200);
    for (int i = 1; i < width; i++) printf("%c", 205);
    printf("%c", 188);
    setColor(DEFAULT_COLOR);
}
// loading screen ui bar 
void loadingScreen() {
    system("cls");
    int l, t;
    drawCenteredBox(50, 5, &l, &t);
    setColor(LIGHTCYAN);
    gotoxy(l + 15, t + 2); printf("SYSTEM INITIALIZING...");
    gotoxy(l + 5, t + 4);
    setColor(YELLOW);
    for (int i = 0; i < 40; i++) {
        printf("%c", 219);
        Sleep(15);
    }
}

// --- FILE HANDLING (TEXT MODE) ---

void saveToFile() {
    FILE *fp = fopen("contacts.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < contactCount; i++) {
        fprintf(fp, "%s\n%s\n%s\n", directory[i].name, directory[i].phone, directory[i].email);
    }
    fclose(fp);
}
// load data from the previous file saved
void loadFromFile() {
    FILE *fp = fopen("contacts.txt", "r");
    if (fp == NULL) return;
    contactCount = 0;
    while (fgets(directory[contactCount].name, 50, fp)) {
        directory[contactCount].name[strcspn(directory[contactCount].name, "\n")] = 0;
        fgets(directory[contactCount].phone, 20, fp);
        directory[contactCount].phone[strcspn(directory[contactCount].phone, "\n")] = 0;
        fgets(directory[contactCount].email, 50, fp);
        directory[contactCount].email[strcspn(directory[contactCount].email, "\n")] = 0;
        contactCount++;
    }
    fclose(fp);
}


// --- CORE FUNCTIONS ---

void viewDetails(int index) {
    loadingScreen();
    int l, t;
    system("cls");
    drawCenteredBox(50, 10, &l, &t);
    setColor(YELLOW);
    gotoxy(l + 15, t + 1); 
    printf("CONTACT DETAILS");
    
    setColor(WHITE);
    gotoxy(l + 5, t + 3); 
    printf("Name  : %s", directory[index].name);
    gotoxy(l + 5, t + 4); 
    printf("Phone : %s", directory[index].phone);
    gotoxy(l + 5, t + 5); 
    printf("Email : %s", directory[index].email);

    setColor(LIGHTRED);
    gotoxy(l + 5, t + 8); 
    printf("[D] Delete | [SPACE] Back");

    while(1) {
        int ch = _getch();
        if (ch == 'd' || ch == 'D') {
            for (int i = index; i < contactCount - 1; i++) directory[i] = directory[i+1];
            contactCount--;
            saveToFile(); 
            return;
        }
        if (ch == KEY_SPACE) return;
    }
}

void searchByName() {
    loadingScreen();
    int l, t;
    char query[50];
    system("cls");
    drawCenteredBox(60, 8, &l, &t);
    showCursor();
    setColor(LIGHTCYAN);
    gotoxy(l + 20, t + 1); printf("SEARCH CONTACT");
    setColor(WHITE);
    gotoxy(l + 5, t + 4); printf("Enter Name to Search: ");
    scanf(" %[^\n]", query);
    hideCursor();

    int found = -1;
    for (int i = 0; i < contactCount; i++) {
        char tempName[50], tempQuery[50];
        strcpy(tempName, directory[i].name);
        strcpy(tempQuery, query);
        for(int j = 0; tempName[j]; j++) tempName[j] = tolower(tempName[j]);
        for(int j = 0; tempQuery[j]; j++) tempQuery[j] = tolower(tempQuery[j]);

        if (strstr(tempName, tempQuery) != NULL) {
            found = i;
            break;
        }
    }

    if (found != -1) {
        viewDetails(found);
    } else {
        setColor(LIGHTRED);
        gotoxy(l + 15, t + 6); printf("No contact found with this name!");
        gotoxy(l + 10, t + 7); setColor(DARKGRAY); printf("Press any key to return...");
        _getch();
    }
}

void viewAll() {
    loadingScreen();
    int selected = 0;
    while(1) {
        system("cls");
        int l, t;
        drawCenteredBox(60, 20, &l, &t);
        hideCursor();
        
        setColor(LIGHTCYAN);
        gotoxy(l + 22, t + 1); printf("CONTACT LIST");
        gotoxy(l + 5, t + 3); printf("%-25s %-15s", "NAME", "PHONE");
        gotoxy(l + 5, t + 4); printf("--------------------------------------------");

        if (contactCount == 0) {
            gotoxy(l + 22, t + 10); printf("No Contacts Found");
        }

        for (int i = 0; i < contactCount; i++) {
            if (i == selected) {
                setColor(224); 
                gotoxy(l + 4, t + 5 + i);
                printf(" > %-25s %-15s ", directory[i].name, directory[i].phone);
            } else {
                setColor(WHITE);
                gotoxy(l + 6, t + 5 + i);
                printf("%-25s %-15s", directory[i].name, directory[i].phone);
            }
        }

        setColor(DARKGRAY);
        gotoxy(l + 5, t + 19); printf("[Arrows] Scroll | [Enter] View | [SPACE] Back");

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KEY_UP && selected > 0) selected--;
            else if (key == KEY_DOWN && selected < contactCount - 1) selected++;
        } 
        else if (key == KEY_ENTER && contactCount > 0) {
            viewDetails(selected);
            if (selected >= contactCount) selected = (contactCount > 0) ? contactCount - 1 : 0;
        } 
        else if (key == KEY_SPACE) break;
    }
}

void addContact() {
    loadingScreen();
    int l, t;
    system("cls");
    drawCenteredBox(60, 12, &l, &t);
    showCursor();
    setColor(YELLOW);
    gotoxy(l + 22, t + 1); 
    printf("NEW CONTACT");
    
    setColor(WHITE);
    Contact c;
    gotoxy(l + 5, t + 4); 
    printf("Name : ");
    scanf(" %[^\n]", c.name);
    gotoxy(l + 5, t + 6); 
    printf("Phone: ");
    scanf(" %[^\n]", c.phone);
    gotoxy(l + 5, t + 8); 
    printf("Email: ");
    scanf(" %[^\n]", c.email);

    directory[contactCount++] = c;
    saveToFile(); // fixed name

    setColor(LIGHTGREEN);
    gotoxy(l + 15, t + 10); 
    printf("Saved! Press SPACE to return.");
    hideCursor();
    while(_getch() != KEY_SPACE);
}

// --- MAIN MENU ---

void showMainMenu() {
    int selected = 0;
    char *options[] = {"View All Contacts", "Add New Contact", "Search by Name", "Exit System"};
    
    while(1) {
        system("cls");
        int l, t;
        drawCenteredBox(60, 15, &l, &t);
        hideCursor();

        setColor(LIGHTCYAN);
        gotoxy(l + 20, t + 2); 
        printf("PHONE MANAGEMENT");
        setColor(DARKGRAY);
        gotoxy(l + 10, t + 3); 
        printf("----------------------------------------");

        for (int i = 0; i < 4; i++) {
            if (i == selected) {
                setColor(224);
                gotoxy(l + 15, t + 6 + i); 
                printf(" >> %-20s ", options[i]);
            } 
            else {
                setColor(i == 3 ? LIGHTRED : WHITE);
                gotoxy(l + 17, t + 6 + i); 
                printf("   %-20s ", options[i]);
            }
        }

        setColor(DARKGRAY);
        gotoxy(l + 12, t + 13); 
        printf("[UP/DOWN] Move  [ENTER] Select");

        int key = _getch();
        if (key == 224) {
            key = _getch();
            if (key == KEY_UP) selected = (selected == 0) ? 3 : selected - 1;
            else if (key == KEY_DOWN) selected = (selected == 3) ? 0 : selected + 1;
        } 
        else if (key == KEY_ENTER) {
            if (selected == 0) {
                viewAll(); // show all the saved data of the user
            }
            else if (selected == 1) {
                addContact(); // add new contact data
            }
            else if (selected == 2) {
                searchByName(); // search by name (Upper and lowercase handling)
            }
            else if (selected == 3) {
                system("cls");//clear display 
                exit(0); // exit the system
            }
        }
    }
}

int main() {
    initConsole(); // clear the display
    loadFromFile(); // load all the previous dAta
    loadingScreen(); // loading screen ui bar 
    showMainMenu(); // show the menu box 
    return 0;
}