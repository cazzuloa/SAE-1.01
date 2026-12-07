//les bibliothèques du C++ ici
#include <iostream>
#include <vector>
#include <cctype>
#include <termios.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>

//les bibliothèques du C ici

//les bibliothèques maison ici
#include "myvect.h"
#include "mystring.h"
#include "affichage.h"
#include "constantes.h"
#include "jeu.h"
#include "labyrinthe.h"

using namespace std;

void cinematiqueLancement () {
    cout << "> INITIALISATION PROCTOR-7 ...";
    afficherTexteCouleur(kVert,  "[ OK ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> CHARGEMENT DU REGISTRE DES ADMIS ...";
    afficherTexteCouleur(kVert,  "[ OK ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> DETECTION D'UNE COPIE NON RENDUE ...";
    afficherTexteCouleur(kRouge,  "[ !! ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> INJECTION DU CANDIDAT DANS LE SUJET ...";
    afficherTexteCouleur(kVert,  "[ OK ]");
    this_thread::sleep_for(std::chrono::seconds(2));
    cout << "> SALLE DE TEST 01 ...";
    afficherTexteCouleur(kVert,  "[ PRETE ]");
    this_thread::sleep_for(std::chrono::seconds(2));
}

void afficherMenu() {
    cout << "";
}

void ppal() {
    lancerPartie();
}

int main() {
    ppal();
    // afficherMenu();
    // cinematiqueLancement();
    return 0;
}
