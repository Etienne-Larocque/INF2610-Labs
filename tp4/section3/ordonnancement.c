#include "ordonnancement.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* Helper fourni : affiche la liste des tâches. Ne pas modifier. */
static void afficher_taches(const char* nom, Tache* t, int n)
{
    printf("=== %s ===\n", nom);
    for (int i = 0; i < n; ++i)
    {
        printf("T%d: duree=%d, type=%d, periode=%d\n",
            t[i].id, t[i].duree, t[i].type, t[i].periode);
    }
}

void fcfs(Tache* t, int n)
{
    printf("\nFirst Come, First Served:\n");
    for (int i = 0; i < n; ++i)
    {
        printf("accomplit la tache %d durant %d cycles.\n", t[i].id, t[i].duree);
    }
}

void sjf(Tache* t, int n)
{
    printf("\nShortest Job First:\n");

    int ordre[MAX_TACHES];
    for (int i = 0; i < n; ++i) ordre[i] = i;

    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            if (t[ordre[j]].duree < t[ordre[i]].duree)
            {
                int temp = ordre[i];
                ordre[i] = ordre[j];
                ordre[j] = temp;
            }
        }
    }

    for (int i = 0; i < n; ++i)
    {
        printf("accomplit la tache %d durant %d cycles.\n", t[ordre[i]].id, t[ordre[i]].duree);
    }
}

void round_robin(Tache* t, int n, int q)
{
    printf("\nRound Robin:\n");

    int dureeRestante[MAX_TACHES];
    for (int i = 0; i < n; ++i) dureeRestante[i] = t[i].duree;

    while (true) {
        for (int i = 0; i < n; ++i)
        {
            if (dureeRestante[i] > 0)
            {
                int delai = (dureeRestante[i] < q) ? dureeRestante[i] : q;
                dureeRestante[i] -= delai;
                printf("accomplit la tache %d durant %d cycles.\n", t[i].id, delai);
            }
        }

        bool canQuit = true;
        for (int i = 0; i < n; ++i)
        {
            if (dureeRestante[i] > 0)
            {
                canQuit = false;
                break;
            }
        }
        if (canQuit) break;
    }
}

void fcfs_periodique(Tache* t, int n, int duree_max)
{
    printf("\nFirst Come First Served avec taches periodiques:\n");
    Tache taches[MAX_TACHES];
    memcpy(taches, t, n * sizeof(Tache));
    int longueur = n;


    int nextEcheance[MAX_TACHES];
    for (int i = 0; i < n; ++i) nextEcheance[i] = t[i].periode;

    int temps = 0;
    while (true)
    {
        // ----- Doing -----
        if (longueur > 0) {
            printf("accomplit la tache %d durant %d cycles.\n", taches[0].id, taches[0].duree);
            temps += taches[0].duree;
            for (int i = 1; i < longueur; ++i) taches[i - 1] = taches[i];
            longueur--;
        }
        else {
            printf("cycle sans activite.\n");
            temps += 1;
        }

        // ----- Quitting -----
        if (longueur == 0 && temps > duree_max) break;

        // ----- Periodicing -----
        for (int i = 0; i < n; ++i)
        {
            if (t[i].type == TACHE_PERIODIQUE && temps >= nextEcheance[i]) {
                bool found = false;
                for (int j = 0; j < longueur; ++j) {
                    if (taches[j].id == t[i].id) {
                        found = true;
                        break;
                    }
                }
                if (found) {
                    printf("la tache %d a rate l'echeance de t=%d.\n", t[i].id, nextEcheance[i]);
                }
                else {
                    taches[longueur] = t[i];
                    longueur++;
                }
                nextEcheance[i] += t[i].periode;
            }
        }

    }
}

void round_robin_periodique(Tache* t, int n, int quantum, int duree_max)
{
    printf("\nRound Robin avec taches periodiques:\n");

    int dureeRestante[MAX_TACHES];
    int nextEcheance[MAX_TACHES];
    for (int i = 0; i < n; ++i) {
        dureeRestante[i] = t[i].duree;
        nextEcheance[i] = t[i].periode;
    }

    int temps = 0;
    while (true) {
        bool active = false;

        // ----- Doing -----
        for (int i = 0; i < n; ++i)
        {
            if (dureeRestante[i] > 0)
            {
                int delai = (dureeRestante[i] < quantum) ? dureeRestante[i] : quantum;
                printf("accomplit la tache %d durant %d cycles.\n", t[i].id, delai);
                dureeRestante[i] -= delai;
                temps += delai;
                active = true;
            }
        }

        // ----- Quitting -----
        bool canQuit = temps > duree_max;
        for (int i = 0; i < n; ++i)
        {
            if (dureeRestante[i] > 0)
            {
                canQuit = false;
                break;
            }
        }
        if (canQuit) break;

        // ----- Periodicing -----
        for (int i = 0; i < n; ++i)
        {
            if (t[i].type == TACHE_PERIODIQUE && temps >= nextEcheance[i]) {
                if (dureeRestante[i] > 0) {
                    printf("la tache %d a rate l'echeance de t=%d.\n", t[i].id, nextEcheance[i]);
                }
                else {
                    dureeRestante[i] = t[i].duree;
                }
                nextEcheance[i] += t[i].periode;
            }
        }

        // ----- failsafeing -----
        if (!active) {
            printf("cycle sans activite.\n");
            temps += 1;
        }
    }
}

/* ---------------- main de démonstration (fourni, NE PAS MODIFIER) ---------------- */

int main(void)
{
    Tache t[4] = {
        {0, 5, 1, 0, TACHE_INTERACTIVE},
        {1, 12, 2, 0, TACHE_CPU},
        {2, 3, 1, 10, TACHE_PERIODIQUE},
        {3, 7, 3, 0, TACHE_CPU} };

    afficher_taches("Tâches initiales", t, 4);

    fcfs(t, 4);
    sjf(t, 4);
    round_robin(t, 4, 4);

    fcfs_periodique(t, 4, 40);
    round_robin_periodique(t, 4, 4, 40);

    return 0;
}