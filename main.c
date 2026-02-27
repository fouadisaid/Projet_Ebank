#include "headers.h"

int main(void)
{
    int choice, nb;
    char numero[20];
    float montant;

    do
    {   puts("");
        puts("-------------Bienvenue sur la banque SAID FILS-------------");
        puts("");
        puts("---------------MENU PRINCIPAL---------------");
        puts("");
        puts("[1] Creation d'un compte");
        puts("[2] Lister tout les comptes");
        puts("[3] Rechercher un compte");
        puts("[4] Depot");
        puts("[5] Retrait");
        puts("[6] Lister tout les operations");
        puts("[7] Nombre de comptes");
        puts("[8] Gestion clients (Lister, rechercher)");
        puts("[9] Liste des Operations par compte (PDF)");
        puts("[10] Liste des Operations par type");
        puts("[11] Nombre d'operations par compte (PDF)");
        puts("[12] Nombre d'operations par compte et par type");
        puts("[13] Gestion comptes (Fermer / reactiver un compte)");
        puts("[14] Quitter");
        puts("------------------------------------------------");

        do
        {
            puts("Faites un choix entre [1~14] !");
            scanf("%d",&choice);
        }
        while(choice<1 || choice>14);

        switch(choice)
        {
        case 1:
            creerCompte();
            CLEAR
            break;

        case 2:
            puts("Liste des comptes");
            listerComptes();
            PAUSE
            CLEAR
            break;

        case 3:
            fflush(stdin);
            puts("Donner le numero de compte a rechercher");
            gets(numero);
            ACCOUNT *account = rechercherCompteParNumero(numero);
            if(account != NULL)
            {
                puts("Compte Trouve");
                afficherCompte(*account);
                free(account);
            }
            else
            {
                puts("Compte introuvable");
            }
            PAUSE
            CLEAR
            break;

        case 4:
        {
            fflush(stdin);
            puts("Donner le numero de compte a deposer");
            gets(numero);

            ACCOUNT *compteDepot = rechercherCompteParNumero(numero);

            if(compteDepot == NULL)
            {
                printf("Le numero de compte %s est ivalide.\n", numero);
                PAUSE
                CLEAR
                break;
            }

            if(compteDepot->actif == 0)
            {
                printf("Operation impossible: Compte %s est ferme.\n", numero);
                free(compteDepot);
                PAUSE
                CLEAR
                break;
            }

            free(compteDepot);//libérer la mémoire

            do
            {
                puts("Donner le montant a deposer");
                scanf("%f", &montant);
            }
            while(montant <= 0);

            depot(numero, montant);
            PAUSE
            CLEAR
            break;
        }

        case 5:
        {
            fflush(stdin);
            puts("Donner le numero de compte a retirer");
            gets(numero);

            ACCOUNT *compteRetrait = rechercherCompteParNumero(numero);

            if(compteRetrait == NULL)
            {
                printf("Le numero de compte %s est invalide.\n", numero);
                PAUSE
                CLEAR
                break;
            }

            if(compteRetrait->actif == 0)
            {
                printf("Operation impossible: Compte %s est ferme.\n", numero);
                free(compteRetrait);
                PAUSE
                CLEAR
                break;
            }

            free(compteRetrait);

            do
            {
                puts("Donner le montant a retirer");
                scanf("%f", &montant);
            }
            while(montant <= 0);

            retrait(numero, montant);
            PAUSE
            CLEAR
            break;
        }

        case 6:
            puts("Liste des operations");
            listerOperations();
            PAUSE
            CLEAR
            break;

        case 7:
            nb = nombreComptes();
            if(nb != 0)
                printf("Nombre de comptes : %d\n", nb);
            else
                puts("Aucun compte");
            PAUSE
            CLEAR
            break;

        case 8:
        {
            int choixClient;
            do
            {
                puts("\n=== GESTION CLIENTS ===");
                puts("");
                puts("1. Lister tous les clients");
                puts("2. Rechercher un client");
                puts("3. Lister comptes d'un client");
                puts("4. Retour au menu principale");
                printf("Votre choix : ");
                scanf("%d", &choixClient);

                switch(choixClient)
                {
                case 1:
                    listerClients();
                    PAUSE
                    CLEAR
                    break;
                case 2:
                {
                    char tel[15];
                    CUSTOMER *c;
                    printf("Telephone du client : ");
                    scanf("%s", tel);
                    c = rechercherClientParTelephone(tel);
                    if (c != NULL)
                    {
                        printf("\nClient trouve:\n");
                        printf("Numero: %s\n", c->numero);
                        printf("Nom: %s %s\n", c->prenom, c->nom);
                        printf("Telephone: %s\n", c->telephone);
                        printf("Date creation: %02d/%02d/%04d\n",
                               c->dateCreation.jour,
                               c->dateCreation.mois,
                               c->dateCreation.annee);
                        free(c);
                    }
                    else
                    {
                        printf("Client non trouve.\n");
                    }
                    PAUSE
                    CLEAR
                }
                break;
                case 3:
                    listerComptesParClient();
                    PAUSE
                    CLEAR
                    break;
                }
                CLEAR
            }
            while(choixClient != 4);
        }
        break;

        case 9:
            listerOperationsParComptePDF();
            PAUSE
            CLEAR
            break;

        case 10:
            listerOperationsParType();
            CLEAR
            break;

        case 11:
            printf("\n--- Generation du rapport PDF ---\n");
            nombreOperationsParComptePDF();
            printf("\nRapport genere dans %s\n", FILE_PDF_OUTPUT);
            PAUSE
            CLEAR
            break;

        case 12:
            printf("\n--- Statistiques par compte et par type ---\n");
            nombreOperationsParCompteEtType();
            PAUSE
            CLEAR
            break;

        case 13:
        {
            int choixCompte;
            do
            {
                printf("\n=== GESTION DES COMPTES ===\n");
                puts("");
                printf("1. Fermer un compte\n");
                printf("2. Reactiver un compte\n");
                printf("3. Retour au menu principal\n");
                printf("Votre choix : ");
                scanf("%d", &choixCompte);

                switch(choixCompte)
                {
                case 1:
                    fermerCompte();
                    PAUSE
                    break;
                case 2:
                    reactiverCompte();
                    PAUSE
                    break;
                }
                CLEAR
            }
            while(choixCompte != 3);
        }
        break;

        case 14:
            quitterApplication();
            return 0;
        }
    }
    while(1);
}
