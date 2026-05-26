#include<iostream>
#include<cstdlib>
#include<ctime>
#include<cstdio>
#include<string>
#include<thread>
#include<fstream>
#include<chrono>

using namespace std;

const string RESET = "\033[0m";
const string NERO = "\033[30m";
const string ROSSO = "\033[31m";
const string VERDE = "\033[32m";
const string GIALLO = "\033[33m";
const string BLU = "\033[34m";
const string MAGENTA = "\033[35m";
const string CIANO = "\033[36m";
const string BIANCO = "\033[37m";
const string GRIGIO_SCURO = "\033[90m";
const string ROSSO_BRILLANTE = "\033[91m";
const string VERDE_BRILLANTE = "\033[92m";
const string GIALLO_BRILLANTE = "\033[93m";
const string BLU_BRILLANTE = "\033[94m";
const string MAGENTA_BRILLANTE = "\033[95m";
const string CIANO_BRILLANTE = "\033[96m";
const string BIANCO_BRILLANTE = "\033[97m";
const string MARRONE = "\033[38;5;94m";

const int HORSE_ROWS = 6;
const int ROWS = 32;
const int COL = 80; //larghezza schermo
const int fine = 40; //traguardo

const char* horse[] = { //array di stringhe per disegnare il cavallo
    "            .''",
    "  ._.-.___.' (`\\",
    " //(        ( `'",
    "'/ )\\ ).__. ) ",
    "' <' `\\ ._/'\\",
    "   `   \\     \\",

};

//VARIABILI GLOBALI

char screen[ROWS][COL];
int posizioni[4] = {0, 0, 0, 0};
bool winner = false;
int numCavalli = 0;
int winnerId = -1;

//MUTEX

mutex m;

void clearScreen();
void titleScreen();
void printMenu();
void track();
void puliziaMatrice();
void drawHorse(int posX, int posY);
void printScreen();
void race(int id);

int main() {
    srand(time(NULL));

    titleScreen();

    cout << endl;
    cout << "Premi invio per iniziare...\n";
    cout.flush();
    getchar();

    printMenu();
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        cout << "\033[2J\033[1;1H";
        cout.flush();
    #endif
}

void titleScreen() {
    clearScreen();

    cout << BLU_BRILLANTE;
    cout << "/======================================================================\\\n";
    cout << "|| _____ _            _   _                       ____  _     _       ||\n";
    cout << "|||_   _| |__   ___  | | | | ___  _ __ ___  ___  |  _ \\(_) __| | ___  ||\n";
    cout << "||  | | | '_ \\ / _ \\ | |_| |/ _ \\| '__/ __|/ _ \\ | |_) | |/ _` |/ _ \\ ||\n";
    cout << "||  | | | | | |  __/ |  _  | (_) | |  \\__ \\  __/ |  _ <| | (_| |  __/ ||\n";
    cout << "||  |_| |_| |_|\\___| |_| |_|\\___/|_|  |___/\\___| |_| \\_\\_|\\__,_|\\___| ||\n";
    cout << "\\======================================================================/\n";
    cout << RESET;

    cout << ROSSO_BRILLANTE;
    cout << " _____ _                        _   _____    _ _ _   _             \n";
    cout << "|_   _| |                      | | |  ___|  | (_) | (_)            \n";
    cout << "  | | | |__  _ __ ___  __ _  __| | | |__  __| |_| |_ _  ___  _ __  \n";
    cout << "  | | | '_ \\| '__/ _ \\/ _` |/ _` | |  __|/ _` | | __| |/ _ \\| '_ \\ \n";
    cout << "  | | | | | | | |  __/ (_| | (_| | | |__| (_| | | |_| | (_) | | | |\n";
    cout << "  \\_/ |_| |_|_|  \\___|\\__,_|\\__,_| \\____/\\__,_|_|\\__|_|\\___/|_| |_|\n";
    cout << RESET;

}

void printMenu() {
    clearScreen();

    int scelta;

    cout << BLU_BRILLANTE;
    cout << " __  __ _____ _   _ _   _ \n";
    cout << "|  \\/  | ____| \\ | | | | |\n";
    cout << "| |\\/| |  _| |  \\| | | | |\n";
    cout << "| |  | | |___| |\\  | |_| |\n";
    cout << "|_|  |_|_____|_| \\_|\\___/ \n";
    cout << RESET;
    
    cout << endl;

    cout << "1. Inizia la corsa dei cavalli" << endl;
    cout << "2. Visualizza le statistiche" << endl;
    cout << "0. Esci dal gioco" << endl;

    cout << "Scegli un'opzione: ";
    cin >> scelta;

    switch(scelta) {
        case 1: {
            //gioco
            cout << "Quanti cavalli vuoi fare gareggiare? (2 - 4): ";
            cin >> numCavalli;

            if (numCavalli < 2 || numCavalli > 4) {
                cout << "Numero di cavalli non valido. Verranno usati 2 cavalli.\n";
                numCavalli = 2;
            }

            cout << "\nVia! La gara sta per iniziare...\n";
            this_thread::sleep_for(chrono::seconds(2));
 
                
            thread threads[4];
            for (int i = 0; i < numCavalli; i++)
                threads[i] = thread(race, i);
 
                
            for (int i = 0; i < numCavalli; i++)
                threads[i].join();

            break;
        }
        case 2: {
            //stast
            break;
        }
        case 0: {
            cout << ROSSO_BRILLANTE << "Uscita in corso..." << RESET;
            break;
        }
        default: {
            cout << ROSSO_BRILLANTE << "Scelta non valida. Riprova" << RESET;
            break;
        }
    }

}

void track() {
    cout << MARRONE;
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
    cout << RESET;
}

void puliziaMatrice() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COL; c++) {
            screen[r][c] = ' ';
        }
    }
}

void drawHorse(int posX, int posY) {
    for (int row = 0; row < HORSE_ROWS; row++) {
        for (int col = 0; horse[row][col] != '\0'; col++) {
            //controlla che il cavallo non esca dalla matrice
            if (posX + col < COL && posY + row < ROWS) {
                screen[posY + row][posX + col] = horse[row][col];
            }
        }
    }
}

void printScreen() {
    clearScreen();

    for (int i = 0; i < numCavalli; i++) {
        cout << "Cavallo " << i + 1 << endl;

        for (int r = i * 8; r < i * 8 + HORSE_ROWS; r++) {
            for (int c = 0; c < COL; c++) {
                cout << screen[r][c];
            }
            cout << endl;
        }

        track();
    }
}

void race(int id) {
    while (posizioni[id] < fine && !winner) {
        int attesa = rand() % 5 + 1;
        this_thread::sleep_for(chrono::seconds(attesa));

        //SEZIONE CRITICA
        m.lock();
        posizioni[id]++;

        puliziaMatrice();
        for (int i = 0; i < numCavalli; i++)
            drawHorse(posizioni[i], i * 8);

        // controlla la vittoria PRIMA di stampare
        if (posizioni[id] >= fine && !winner) {
            winner = true;
            winnerId = id;
            printScreen();
            cout << "\n🏆 Il cavallo " << id + 1 << " ha vinto la gara!\n";
            m.unlock();
            return;
        }

        printScreen(); // stampa solo se nessuno ha vinto
        m.unlock();
    }
    
}