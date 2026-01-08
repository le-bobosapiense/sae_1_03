#include <stdio.h>
#include <math.h> // Pour fabsf
// Constantes
#define MAX_PIQUETS 50
#define MIN_PIQUETS 3
#define MAX_POULES 100
// Codes pour la couleur
#define RED "\033[31m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

// --- SAISIE ENTIER ---
// Fonction saisir entier
// Prend en paramètres la chaine de charactere "message" qui est le message affiché lors que la saisie
// les entier "min" et "max" correspondent a la plage d'entier qui sont acceptés
int saisir_entier(char *message, int min, int max) {        // déclare la fonction saisir_entier, en prenant comme paramètre, message, min, max
    int valeur;
    int saisie_ok = 0; // Variable qui contrôle la boucle do/while

    do {
        printf("%s\n", message);
        int resultat_lecture = scanf("%d", &valeur); //le nombre de piquets et stocké dans la variable valeur et si elle est enregistrer la variable resultat_lecture renvoie 1

        //On test si la saisie est bien un entier, avec le code de renvoie de scanf
        if (resultat_lecture == 1) { // vérifi que scanf lit un entier en entrée
            if (valeur >= min && valeur <= max) {            //On test que l'entier soit bien compris entre min et max
                saisie_ok = 1; //Une fois les 2 tests passés la variable saisie_ok est a 1 et permet de sortir de la boucle
            }
            //si le test de la plage echoue : message d'erreur et on reste dans la boucle
            else {
                printf("Erreur :La valeur doit être comprise entre %d et %d.\n", min, max);
            }
        }
        else {            //si le test de la saisie = entier echoue alors message erreur + on vide les entrées pour recommencer
            printf("Erreur : Veuillez entrer un nombre entier.\n");
            int c;          
            do {
                c = getchar(); //getchar lit les caractères un par un depuis le clavier et le retourne en ASCII, et ensuite le fait disparaître du buffer: lire  = consommer
            } while (c != '\n' && c != EOF);// arret de la boucle quand c'est la fin de la chaine \n = nouvel ligne, 
            //EOF en ACSII = fin d'entrée 
        }
       
    } while (!saisie_ok); //boucle tourne jusqu'a la condition remplie, donc saisie_ok = 1

    return valeur; //renvoie la valeur qui vient d'etre saisie
}

// ---  FONCTION SAISIE COORDONNÉES  ---

//Saisit les coordonnées (x, y) pour chaque piquet et les stocke dans le tableau coords.
//Prends en param un tableau de flotant coords, pour les coordonées, et le nombre de piquets
void saisir_coordonnees(float coords[], int nb_piquets) {
    for (int i = 0; i < nb_piquets; i++) {    // Boucle for pour parcourir tous les piquets
        int saisie_valide = 0;
       
        // Boucle do/while pour valider la saisie de x et y du piquet actuel
        do {
            printf("Saisir les coordonnees du piquet %d\n", i);
            printf("x: ");
           
            // si scanf lit bien un floatant on as la condition validé = 1
            if (scanf("%f", &coords[i * 2]) == 1) {     //on met les coordonnée x a l'indice correspondant au piquet
                // 
                 printf("y: ");
                 // si scanf lit bien un floatant on as la condition validé = 1
                 if (scanf("%f", &coords[i * 2 + 1]) == 1) {  // on met la coordonnée y de l'indice du piquet
                    saisie_valide = 1; // Saisie ok seulement si x et y sont des nombres
                 }
            }
           
            if (!saisie_valide) {    // sin on as pas nos saisie qui sont des floatant
                printf("Erreur : Erreur de saisie. Veuillez entrer des nombres.\n");
                // "Nettoyage" meme fonctionement que dans la fonction saisie_entier
                int c;
                do {
                    c = getchar();
                } while (c != '\n' && c != EOF);
            }
        } while (!saisie_valide);
    }
}

// --- CALCUL DE L'AIRE ---
//Calcule l'aire d'un polygone donné par ses sommets (formule du lacet).
//Prends en param un tableau de flotant pour les coordonées et le nombre de piquets
float calculer_aire(float coords[], int nb_piquets) {
    float somme = 0.0f;
   
    // Formule : A = 0.5 * SOMME(xi * yi+1 - xi+1 * yi)
    for (int i = 0; i < nb_piquets; i++) {
        int j = (i + 1) % nb_piquets;
       
        float xi = coords[i * 2];
        float yi = coords[i * 2 + 1];
        float xj = coords[j * 2];
        float yj = coords[j * 2 + 1];

        somme += (xi * yj - xj * yi);
    }
    return fabsf(somme / 2.0f); // valeur absolue transforme les valeurs négatives en positif 
}


// --- CALCUL DE L'AIRE MINIMALE ---
//Calcule l'aire minimale requise (4.00 unites d'aire par poule).
//Prend le nombre de poules en parametre
float calculer_aire_minimale(int nb_poules) {
    return (float)nb_poules * 4.00f; // 4.00 m² par poule
}


// --- AFFICHAGE DU RESULTAT ---
//Affiche le statut de conformité (CONFORME/NON CONFORME) en couleur.
//Prend en parametre l'air de l'enclos et l'ai minimal pour respecter la norme
void afficher_resultat(float aire, float aire_min) {
    if (aire >= aire_min) {
        printf(GREEN "CONFORME" RESET); //Affiche Conforme en vert si la condition est remplie
    } else {
        printf(RED "NON CONFORME" RESET);//Affiche NON Conforme en rouge si cas contraire
    }
    printf(" - aire du parc : %.2f, surface minimale necessaire : %.2f\n", aire, aire_min);
    // affiche l'aire du parc et l'aire minimale pour respecter la norme
}

// ---FONCTION PRINCIPALE ---
int main() {
   
    //Nombre de piquets
    int nb_piquets = saisir_entier(
        "Saisir le nombre de piquets (compris entre 3 et 50)", // le texte ici est passé à la fonction : il devient la variable `message` à l'intérieur de `saisir_entier`
        MIN_PIQUETS, MAX_PIQUETS                               // MIN_PIQUETS et MAX_PIQUETS sont passés à la fonction : ils deviennent les variables `min` et `max` à l'intérieur de `saisir_entier`
    );

   
    // Declaration du tableau pour les coordonnées
    float coords[nb_piquets * 2]; // on multiplie par 2 car chaque piquet a deux coordonnées x,y 
   
    //Coordonnées (x, y)
    saisir_coordonnees(coords, nb_piquets);         // On passe le tableau `coords` et le nombre de piquets à la fonction.


    // Nombre de poules
    //On utilise la meme fonction, on change juste le message qui est en parametre
    int nb_poules = saisir_entier(      //utilise la même fonction que 
        "Saisir le nombre de poules (compris entre 0 et 100)",
        0, MAX_POULES
    );

    // Calcul de l'air et Affichage
    float aire_actuelle = calculer_aire(coords, nb_piquets);
    float aire_min_req = calculer_aire_minimale(nb_poules);

    //affiche la conformité a la norme
    afficher_resultat(aire_actuelle, aire_min_req);

    return 0;
}

