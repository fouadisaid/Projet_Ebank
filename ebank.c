#include"headers.h"

DATETIME getCurrentDateTime()
{
    DATETIME dt;

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    dt.jour    = tm.tm_mday;
    dt.mois    = tm.tm_mon + 1;
    dt.annee   = tm.tm_year + 1900;
    dt.heure   = tm.tm_hour;
    dt.minute  = tm.tm_min;
    dt.seconde = tm.tm_sec;

    return dt;
}

void afficherDateTime(DATETIME dt)
{
    printf("%d/%d/%d %c %02d:%02d:%02d\n",
           dt.jour,dt.mois,dt.annee,133,dt.heure,dt.minute,dt.seconde);
}

char *generateNumeroCompte()
{
    FILE* file = fopen(FILE_ACCOUNTS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_ACCOUNTS);
    int nb = (int)taille/sizeof(ACCOUNT);
    nb++;
    sprintf(numero, "CPT-%03d", nb);
    if (file != NULL) fclose(file);
    return numero;
}

char *generateNumeroOperation()
{
    FILE* file = fopen(FILE_OPERATIONS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_OPERATIONS);
    int nb = (int)taille/sizeof(OPERATION);
    nb++;
    sprintf(numero, "OP-%03d", nb);
    if (file != NULL) fclose(file);
    return numero;
}

char* generateNumeroClient()
{
    FILE* file = fopen(FILE_CUSTOMERS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_CUSTOMERS);
    int nb = (int)taille/sizeof(CUSTOMER);
    nb++;
    sprintf(numero, "CUST-%03d", nb);
    if (file != NULL) fclose(file);
    return numero;
}

void listerComptes()
{
    ACCOUNT acc;
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    if (f == NULL)
    {
        printf("Aucun compte enregistre.\n");
        return;
    }

    printf("\n===========================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-29s | %-8s |\n",
           "NUMERO",
           "DATE CREATION",
           "SOLDE",
           "PROPRIETAIRE",
           "STATUT");
    printf("===========================================================================================\n");

    rewind(f);
    while(fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        afficherCompte(acc);
    }
    printf("===========================================================================================\n");
    fclose(f);
}

ACCOUNT *rechercherCompteParNumero(char numeroCompte[])
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    ACCOUNT *acc = malloc(sizeof(ACCOUNT));

    if (f == NULL)
    {
        free(acc);
        return NULL;
    }

    rewind(f);
    while (fread(acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcasecmp(numeroCompte, acc->numero) == 0)
        {
            fclose(f);
            return acc;
        }
    }

    fclose(f);
    free(acc);
    return NULL;
}

int compteEstActif(char numeroCompte[])
{
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if (acc != NULL)
    {
        int actif = acc->actif;
        free(acc);
        return actif;
    }
    return 0;
}

void depot(char numeroCompte[], float amount)
{

    if (amount <= 0)
    {
        printf("Montant invalide. Le montant doit etre positif.\n");
        return;
    }

    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);

    if(acc == NULL)
    {
        printf("Compte %s introuvable.\n", numeroCompte);
        return;
    }

    if (acc->actif == 0)
    {
        printf("Operation impossible: Compte %s est ferme.\n", numeroCompte);
        free(acc);
        return;
    }

    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    if (f == NULL)
    {
        printf("Erreur d'ouverture du fichier comptes.\n");
        free(acc);
        return;
    }

    acc->balance += amount;

    rewind(f);
    ACCOUNT temp;
    while (fread(&temp, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(temp.numero, acc->numero) == 0)
        {
            fseek(f, -sizeof(ACCOUNT), SEEK_CUR);  // Reculer d'un enregistrement
            fwrite(acc, sizeof(ACCOUNT), 1, f);
            break;
        }
    }

    printf("Depot de %.2f effectue sur le compte %s.\n", amount, numeroCompte);
    printf("Nouveau solde: %.2f\n", acc->balance);

    OPERATION op;
    op.account = *acc;
    op.amount = amount;
    strcpy(op.numero, generateNumeroOperation());
    op.operationDate = getCurrentDateTime();
    strcpy(op.type, "DEPOT");
    saveOperationInFile(FILE_OPERATIONS, op);

    free(acc);
    fclose(f);
}

void retrait(char numeroCompte[], float montant)
{
    if (montant <= 0)
    {
        printf("Montant invalide. Le montant doit etre positif.\n");
        return;
    }

    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);

    if(acc == NULL)
    {
        printf("Compte %s introuvable.\n", numeroCompte);
        return;
    }

    if (acc->actif == 0)
    {
        printf("Operation impossible: Compte %s est ferme.\n", numeroCompte);
        free(acc);
        return;
    }

    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    if (f == NULL)
    {
        printf("Erreur d'ouverture du fichier comptes.\n");
        free(acc);
        return;
    }

    if(acc->balance < montant)
    {
        printf("Solde insuffisant. Solde actuel: %.2f\n", acc->balance);
        free(acc);
        fclose(f);
        return;
    }

    acc->balance -= montant;
    rewind(f);
    ACCOUNT temp;
    while (fread(&temp, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(temp.numero, acc->numero) == 0)
        {
            fseek(f, -sizeof(ACCOUNT), SEEK_CUR);  // Reculer d'un enregistrement
            fwrite(acc, sizeof(ACCOUNT), 1, f);
            break;
        }
    }

    printf("Retrait de %.2f effectue sur le compte %s.\n", montant, numeroCompte);
    printf("Nouveau solde: %.2f\n", acc->balance);

    OPERATION op;
    op.account = *acc;
    op.amount = montant;
    strcpy(op.numero, generateNumeroOperation());
    op.operationDate = getCurrentDateTime();
    strcpy(op.type, "RETRAIT");
    saveOperationInFile(FILE_OPERATIONS, op);

    free(acc);
    fclose(f);
}

void listerOperations()
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (f == NULL)
    {
        printf("Aucune operation enregistree.\n");
        return;
    }

    printf("\n================================================================================================================\n");
    printf("| %-10s | %-19s | %-10s | %-30s | %-17s | %-20s |\n",
           "NUMERO",
           "DATE OPERATION",
           "MONTANT",
           "CLIENT",
           "TYPE",
           "COMPTE");
    printf("================================================================================================================\n");

    rewind(f);
    while(fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        afficherOperation(op);
    }
    printf("================================================================================================================\n");
    fclose(f);
}

int nombreComptes()
{
    long taille = getFileSize(FILE_ACCOUNTS);
    return (int)taille/sizeof(ACCOUNT);
}

int quitterApplication()
{
    puts("   --------MERCI, La banque SAID FILS vous remercie de votre fidelite --------   ");
    return 0;
}

long getFileSize(char filename[])
{
    FILE *f = fopen(filename, "rb");
    long taille = 0;
    if (f == NULL)
    {
        return 0;
    }
    fseek(f, 0, SEEK_END);
    taille = ftell(f);
    fclose(f);
    return taille;
}

void saveAccountInFile(char filename[], ACCOUNT acc)
{
    FILE *f = fopen(filename, "ab");
    if (f != NULL)
    {
        fwrite(&acc, sizeof(ACCOUNT), 1, f);
        fclose(f);
    }
}

void saveOperationInFile(char filename[], OPERATION op)
{
    FILE *f = fopen(filename, "ab");
    if (f != NULL)
    {
        fwrite(&op, sizeof(OPERATION), 1, f);
        fclose(f);
    }
}

void afficherCompte(ACCOUNT acc)
{
    CUSTOMER *client = rechercherClientParNumero(acc.customerNumero);
    char nomComplet[50];

    if (client != NULL)
    {
        sprintf(nomComplet, "%s %s", client->prenom, client->nom);
        free(client);
    }
    else
    {
        strcpy(nomComplet, "CLIENT INCONNU");
    }

    printf("| %-10s | %02d/%02d/%04d %02d:%02d | %-12.2f | %-29s | %-8s |\n",
           acc.numero,
           acc.createdAt.jour,
           acc.createdAt.mois,
           acc.createdAt.annee,
           acc.createdAt.heure,
           acc.createdAt.minute,
           acc.balance,
           nomComplet,
           acc.actif ? "ACTIF" : "FERME");
}

void afficherOperation(OPERATION op)
{
    CUSTOMER *client = rechercherClientParNumero(op.account.customerNumero);
    char nomClient[50];

    if (client != NULL)
    {
        sprintf(nomClient, "%s %s", client->prenom, client->nom);
        free(client);
    }
    else
    {
        strcpy(nomClient, "CLIENT INCONNU");
    }

    printf("| %-10.10s | %02d/%02d/%04d %02d:%02d | %-10.2f | %-30s | %-17s | %-20s |\n",
           op.numero,
           op.operationDate.jour,
           op.operationDate.mois,
           op.operationDate.annee,
           op.operationDate.heure,
           op.operationDate.minute,
           op.amount,
           nomClient,
           op.type,
           op.account.numero);
}


//GESTION DES CLIENTS
int validerEtFormaterTelephone(char telephone[])
{
    char temp[20];
    int longueur = strlen(telephone);
    int i, debut = 0;
    int pos = 0;

    for (i = 0; i < longueur; i++)
    {
        if (isdigit(telephone[i]))
        {
            temp[pos++] = telephone[i];
        }
    }
    temp[pos] = '\0';
    longueur = pos;

    if (longueur == 12 && strncmp(temp, "221", 3) == 0)
    {
        debut = 3;
    }
    else if (longueur == 14 && strncmp(temp, "00221", 5) == 0)
    {
        debut = 5;
    }
    else if (longueur == 9)
    {
        debut = 0;
    }
    else
    {
        printf("Erreur: Le numero doit contenir 9 chiffres (avec ou sans indicatif)\n");
        return 0;
    }

    if (longueur - debut != 9)
    {
        printf("Erreur: Le numero doit avoir 9 chiffres apres l'indicatif\n");
        return 0;
    }

    char operateur[3] = {temp[debut], temp[debut+1], '\0'};

    if (strcmp(operateur, "70") != 0 && strcmp(operateur, "75") != 0 &&
            strcmp(operateur, "76") != 0 && strcmp(operateur, "77") != 0 &&
            strcmp(operateur, "78") != 0)
    {
        printf("Erreur: Le numero doit commencer par 70, 75, 76, 77 ou 78\n");
        return 0;
    }

    sprintf(telephone, "+221%s", temp + debut);

    return 1;
}

int telephoneExiste(char telephone[])
{
    FILE *f = fopen(FILE_CUSTOMERS, "rb");
    if (f == NULL) return 0;

    CUSTOMER c;
    rewind(f);
    while (fread(&c, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcmp(telephone, c.telephone) == 0)
        {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void sauvegarderClient(CUSTOMER c)
{
    FILE *f = fopen(FILE_CUSTOMERS, "ab");
    if (f != NULL)
    {
        fwrite(&c, sizeof(CUSTOMER), 1, f);
        fclose(f);
    }
}

void creerNouveauClient()
{
    CUSTOMER c;
    char telephone[20];

    printf("\n==== CREATION NOUVEAU CLIENT====\n");
    puts("");

    do
    {
        printf("Numero de telephone (unique) : ");
        scanf("%s", telephone);

        if (!validerEtFormaterTelephone(telephone))
        {
            printf("Format invalide. Reessayez.\n\n");
        }
        else if (telephoneExiste(telephone))
        {
            printf("Erreur: Ce numero de telephone existe deja!\n");
        }
        else
        {
            break;
        }

    }
    while (1);

    strcpy(c.telephone, telephone);

    printf("Nom : ");
    scanf("%s", c.nom);

    printf("Prenom : ");
    scanf("%s", c.prenom);

    strcpy(c.numero, generateNumeroClient());
    c.dateCreation = getCurrentDateTime();
    c.actif = 1;

    sauvegarderClient(c);

    printf("\nClient cree avec succes!\n");
    printf("Numero client : %s\n", c.numero);
    printf("Nom complet : %s %s\n", c.prenom, c.nom);
    printf("Telephone : %s\n", c.telephone);
}

CUSTOMER* rechercherClientParTelephone(char telephone[])
{
    FILE *f = fopen(FILE_CUSTOMERS, "rb");
    CUSTOMER *c = malloc(sizeof(CUSTOMER));
    char telephoneRecherche[20];

    if (f == NULL)
    {
        free(c);
        return NULL;
    }

    strcpy(telephoneRecherche, telephone);
    validerEtFormaterTelephone(telephoneRecherche);

    rewind(f);
    while (fread(c, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcmp(telephoneRecherche, c->telephone) == 0)
        {
            fclose(f);
            return c;
        }
    }

    fclose(f);
    free(c);
    return NULL;
}

CUSTOMER* rechercherClientParNumero(char numeroClient[])
{
    FILE *f = fopen(FILE_CUSTOMERS, "rb");
    CUSTOMER *c = malloc(sizeof(CUSTOMER));

    if (f == NULL)
    {
        free(c);
        return NULL;
    }

    rewind(f);
    while (fread(c, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcmp(numeroClient, c->numero) == 0)
        {
            fclose(f);
            return c;
        }
    }

    fclose(f);
    free(c);
    return NULL;
}

void listerClients()
{
    CUSTOMER c;
    FILE *f = fopen(FILE_CUSTOMERS, "rb");

    if (f == NULL)
    {
        printf("Aucun client enregistre.\n");
        return;
    }

    printf("\n================================================================================\n");
    printf("| %-10s | %-15s | %-15s | %-15s | %-10s |\n",
           "NUMERO", "NOM", "PRENOM", "TELEPHONE", "STATUT");
    printf("================================================================================\n");

    rewind(f);
    while (fread(&c, sizeof(CUSTOMER), 1, f) == 1)
    {
        printf("| %-10s | %-15s | %-15s | %-15s | %-10s |\n",
               c.numero,
               c.nom,
               c.prenom,
               c.telephone,
               c.actif ? "ACTIF" : "INACTIF");
    }

    printf("================================================================================\n");
    fclose(f);
}


//GESTION DES COMPTES
void creerCompte()
{
    int choix;
    char telephone[15];
    char nom[50], prenom[50];
    CUSTOMER *client = NULL;
    ACCOUNT compte;
    float montantInitial;

    do
    {
        printf("\n==== CREATION DE COMPTE ==== \n");
        puts("");
        printf("1. Nouveau client\n");
        printf("2. Client existant\n");
        printf("3. Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch(choix)
        {
        case 1:
            printf("\n--- Nouveau client ---\n");
            puts("");
            printf("Nom : ");
            scanf("%s", nom);
            printf("Prenom : ");
            scanf("%s", prenom);
            do
            {
                printf("Telephone : ");
                scanf("%s", telephone);

                if (!validerEtFormaterTelephone(telephone))
                {
                    printf("Format invalide.\n");
                }
                else if (telephoneExiste(telephone))
                {
                    printf("Ce numero existe deja.\n");
                }
                else
                {
                    break;
                }
            }
            while(1);

            do
            {
                printf("Montant initial (minimum 1000 F) : ");
                scanf("%f", &montantInitial);
                if (montantInitial < 1000)
                {
                    printf("Le montant minimum est de 1000 F.\n");
                }
            }
            while(montantInitial < 1000);

            CUSTOMER nouveauClient;
            strcpy(nouveauClient.telephone, telephone);
            strcpy(nouveauClient.nom, nom);
            strcpy(nouveauClient.prenom, prenom);
            strcpy(nouveauClient.numero, generateNumeroClient());
            nouveauClient.dateCreation = getCurrentDateTime();
            nouveauClient.actif = 1;

            sauvegarderClient(nouveauClient);

            compte.balance = montantInitial;
            compte.createdAt = getCurrentDateTime();
            strcpy(compte.numero, generateNumeroCompte());
            strcpy(compte.customerNumero, nouveauClient.numero);
            compte.actif = 1;

            saveAccountInFile(FILE_ACCOUNTS, compte);

            printf("\n Client et compte crees avec succes!\n");
            printf("   Client: %s %s (Tel: %s)\n", prenom, nom, telephone);
            printf("   Compte cree: %s\n", compte.numero);
            printf("   Solde initial: %.2f F\n", compte.balance);
            break;

        case 2:
            do
            {
                printf("Telephone du client existant : ");
                scanf("%s", telephone);

                if (!validerEtFormaterTelephone(telephone))
                {
                    printf("Format invalide. Reessayez.\n");
                }
                else
                {
                    break;
                }
            }
            while(1);

            client = rechercherClientParTelephone(telephone);
            if (client != NULL)
            {
                if (client->actif == 0)
                {
                    printf("Ce client est inactif. Reactivation...\n");
                    client->actif = 1;
                    FILE *f = fopen(FILE_CUSTOMERS, "rb+");
                    if (f != NULL)
                    {
                        CUSTOMER temp;
                        long pos = 0;
                        rewind(f);
                        while (fread(&temp, sizeof(CUSTOMER), 1, f) == 1)
                        {
                            if (strcmp(temp.numero, client->numero) == 0)
                            {
                                fseek(f, pos * sizeof(CUSTOMER), SEEK_SET);
                                fwrite(client, sizeof(CUSTOMER), 1, f);
                                break;
                            }
                            pos++;
                        }
                        fclose(f);
                    }
                }

                do
                {
                    printf("Montant initial (minimum 1000 F) : ");
                    scanf("%f", &montantInitial);
                    if (montantInitial < 1000)
                    {
                        printf("Le montant minimum est de 1000 F.\n");
                    }
                }
                while(montantInitial < 1000);

                compte.balance = montantInitial;
                compte.createdAt = getCurrentDateTime();
                strcpy(compte.numero, generateNumeroCompte());
                strcpy(compte.customerNumero, client->numero);
                compte.actif = 1;

                saveAccountInFile(FILE_ACCOUNTS, compte);

                printf("\nCompte cree avec succes pour le client %s %s\n",
                       client->prenom, client->nom);
                printf("   Numero de compte: %s\n", compte.numero);
                printf("   Solde initial: %.2f F\n", compte.balance);

                free(client);
            }
            else
            {
                printf("Client non trouve avec ce telephone.\n");
            }
            break;
        }

        if (choix != 3)
        {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
            getchar();
        }
        system("cls");

    }
    while(choix != 3);
}

void mettreAJourCompte(ACCOUNT acc)
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    if (f == NULL) return;

    ACCOUNT temp;
    long pos = 0;

    rewind(f);
    while (fread(&temp, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(temp.numero, acc.numero) == 0)
        {
            fseek(f, pos * sizeof(ACCOUNT), SEEK_SET);
            fwrite(&acc, sizeof(ACCOUNT), 1, f);
            break;
        }
        pos++;
    }
    fclose(f);
}


void listerComptesParClient()
{
    char telephone[20];
    char telephoneFormatte[20];
    CUSTOMER *client;
    ACCOUNT acc;
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    int trouve = 0;

    printf("\n=== RECHERCHE DES COMPTES D'UN CLIENT ===\n");
    puts("");
    printf("Telephone du client : ");
    scanf("%s", telephone);

    strcpy(telephoneFormatte, telephone);
    if (validerEtFormaterTelephone(telephoneFormatte))
    {
        client = rechercherClientParTelephone(telephoneFormatte);
    }
    else
    {
        client = rechercherClientParTelephone(telephone);
    }

    if (client == NULL)
    {
        printf("Client non trouve avec ce telephone.\n");
        return;
    }

    printf("\nCLIENT: %s %s\n", client->prenom, client->nom);
    printf("   Telephone: %s\n", client->telephone);
    printf("   Numero client: %s\n", client->numero);

    if (f == NULL)
    {
        printf("Aucun compte enregistre.\n");
        free(client);
        return;
    }

    printf("\n===================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-10s |\n",
           "NUMERO", "DATE CREATION", "SOLDE", "STATUT");
    printf("===================================================================================\n");

    rewind(f);
    while (fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(acc.customerNumero, client->numero) == 0)
        {
            printf("| %-10s | %02d/%02d/%04d %02d:%02d | %-12.2f | %-10s |\n",
                   acc.numero,
                   acc.createdAt.jour,
                   acc.createdAt.mois,
                   acc.createdAt.annee,
                   acc.createdAt.heure,
                   acc.createdAt.minute,
                   acc.balance,
                   acc.actif ? "ACTIF" : "FERME");
            trouve = 1;
        }
    }

    if (!trouve)
    {
        printf("| %62s |\n", "Aucun compte pour ce client");
    }

    printf("===================================================================================\n");
    fclose(f);
    free(client);
}


//GESTION DES OPERATIONS
void genererRapportPDF(char titre[], char contenu[], char nomClient[], int mode)
{
    struct pdf_info info =
    {
        .creator = "Banque SAID FILS",
        .producer = "Systeme de Gestion Bancaire",
        .title = "",
        .author = "SAID FILS",
        .subject = "Releve bancaire",
        .date = ""
    };

    strncpy(info.title, titre, sizeof(info.title) - 1);
    strncpy(info.date, "2026", sizeof(info.date) - 1);

    struct pdf_doc *pdf = pdf_create(PDF_A4_WIDTH, PDF_A4_HEIGHT, &info);
    if (pdf == NULL)
    {
        printf("Erreur: Impossible de creer le PDF\n");
        return;
    }

    pdf_append_page(pdf);
    struct pdf_object *page = pdf_get_page(pdf, 1);
    if (page == NULL)
    {
        printf("Erreur: Impossible de recuperer la page\n");
        pdf_destroy(pdf);
        return;
    }

    int y_position = PDF_A4_HEIGHT - 50;

    for (int i = 0; i < 60; i++)
        pdf_add_line(pdf, page, 0, y_position - i, PDF_A4_WIDTH, y_position - i, 1, PDF_BLUE);

    float text_width;
    pdf_get_font_text_width(pdf, "Times-Roman", "BANQUE SAID FILS", 28, &text_width);
    float x_center = (PDF_A4_WIDTH - text_width) / 2;
    pdf_add_text(pdf, page, "BANQUE SAID FILS", 28, x_center, y_position - 25, PDF_WHITE);
    y_position -= 70;

    //infos clients
    char info_client[100];
    sprintf(info_client, "Client: %s", nomClient);
    pdf_add_text(pdf, page, info_client, 12, 50, y_position, PDF_BLACK);
    y_position -= 25;

    pdf_add_text(pdf, page, titre, 16, 50, y_position, PDF_BLUE);
    y_position -= 25;

    char date_str[50];
    DATETIME now = getCurrentDateTime();
    sprintf(date_str, "Date d'edition: %02d/%02d/%04d %02d:%02d",
            now.jour, now.mois, now.annee, now.heure, now.minute);
    pdf_add_text(pdf, page, date_str, 10, 50, y_position, PDF_BLACK);
    y_position -= 25;

    pdf_add_line(pdf, page, 50, y_position, PDF_A4_WIDTH - 50, y_position, 1, PDF_BLUE);
    y_position -= 20;

    if (mode == 0)
    {
        char premier_ligne[200];
        char contenu_temp[5000];
        strcpy(contenu_temp, contenu);
        char *premiere = strtok(contenu_temp, "\n");

        if (premiere != NULL && strstr(premiere, "|") != NULL)
        {
            int nb_colonnes = 1;
            for (int i = 0; premiere[i]; i++)
                if (premiere[i] == '|') nb_colonnes++;

            if (nb_colonnes == 3)
            {
                // TABLEAU DES STATISTIQUES
                pdf_add_text(pdf, page, "N° Compte", 11, 70, y_position, PDF_BLUE);
                pdf_add_text(pdf, page, "Client", 11, 200, y_position, PDF_BLUE);
                pdf_add_text(pdf, page, "Operations", 11, 400, y_position, PDF_BLUE);
                y_position -= 20;

                pdf_add_line(pdf, page, 50, y_position, PDF_A4_WIDTH - 50, y_position, 1, PDF_BLACK);
                y_position -= 15;

                char contenu_copy[5000];
                strcpy(contenu_copy, contenu);
                char *ligne = strtok(contenu_copy, "\n");

                while (ligne != NULL && y_position > 80)
                {
                    char num_compte[20], nom_client[100], nb_ops_str[20];
                    int nb_ops;

                    if (sscanf(ligne, "%[^|]|%[^|]|%s", num_compte, nom_client, nb_ops_str) == 3)
                    {
                        nb_ops = atoi(nb_ops_str);

                        pdf_add_text(pdf, page, num_compte, 10, 70, y_position - 5, PDF_BLACK);
                        pdf_add_text(pdf, page, nom_client, 10, 200, y_position - 5, PDF_BLACK);

                        char ops_str[20];
                        sprintf(ops_str, "%d", nb_ops);
                        pdf_add_text(pdf, page, ops_str, 10, 400, y_position - 5, PDF_BLUE);
                    }
                    else if (strstr(ligne, "TOTAL") != NULL)
                    {
                        pdf_add_line(pdf, page, 50, y_position + 5, PDF_A4_WIDTH - 50, y_position + 5, 1, PDF_BLUE);
                        pdf_add_text(pdf, page, ligne, 11, 70, y_position - 5, PDF_RED);
                    }

                    y_position -= 20;
                    ligne = strtok(NULL, "\n");
                }
            }
            else
            {
                // TABLEAU DES OPERATIONS
                pdf_add_text(pdf, page, "Date", 11, 70, y_position, PDF_BLUE);
                pdf_add_text(pdf, page, "Operation", 11, 180, y_position, PDF_BLUE);
                pdf_add_text(pdf, page, "Montant", 11, 300, y_position, PDF_BLUE);
                pdf_add_text(pdf, page, "Type", 11, 420, y_position, PDF_BLUE);
                y_position -= 20;

                pdf_add_line(pdf, page, 50, y_position, PDF_A4_WIDTH - 50, y_position, 1, PDF_BLACK);
                y_position -= 15;

                char contenu_copy[5000];
                strcpy(contenu_copy, contenu);
                char *ligne = strtok(contenu_copy, "\n");

                while (ligne != NULL && y_position > 80)
                {
                    char date[20], type[20], num_op[20];
                    float montant;

                    if (sscanf(ligne, "%[^|]|%[^|]|%f|%s", num_op, date, &montant, type) >= 3)
                    {
                        pdf_add_text(pdf, page, date, 10, 70, y_position - 5, PDF_BLACK);
                        pdf_add_text(pdf, page, num_op, 10, 180, y_position - 5, PDF_BLACK);

                        char montant_format[20];
                        sprintf(montant_format, "%.2f F", montant);
                        pdf_add_text(pdf, page, montant_format, 10, 300, y_position - 5, PDF_BLACK);
                        uint32_t couleur_type = PDF_BLACK;

                        if (strstr(type, "DEPOT") != NULL)
                            couleur_type = PDF_GREEN;
                        else if (strstr(type, "RETRAIT") != NULL)
                            couleur_type = PDF_RED;

                        pdf_add_text(pdf, page, type, 10, 420, y_position - 5, couleur_type);
                    }

                    y_position -= 20;
                    ligne = strtok(NULL, "\n");
                }
            }
        }
    }
    else
    {
        char contenu_copy[5000];
        strcpy(contenu_copy, contenu);
        char *ligne = strtok(contenu_copy, "\n");

        while (ligne != NULL && y_position > 80)
        {
            pdf_add_text(pdf, page, ligne, 11, 60, y_position, PDF_BLACK);
            y_position -= 18;
            ligne = strtok(NULL, "\n");
        }
    }

    pdf_add_text(pdf, page, "Banque SAID FILS - Document genere automatiquement", 8, 50, 40, PDF_RGB(150,150,150));

    //save
    char filename[100];
    char nom_fichier_client[100];
    strcpy(nom_fichier_client, nomClient);
    for (int i = 0; nom_fichier_client[i]; i++)
        if (nom_fichier_client[i] == ' ') nom_fichier_client[i] = '_';

    if (mode == 0)
        sprintf(filename, "releve_%s.pdf", nom_fichier_client);
    else
        sprintf(filename, "statistiques_%s.pdf", nom_fichier_client);

    if (pdf_save(pdf, filename) == 0)
        printf("PDF genere avec succes: %s\n", filename);
    else
        printf("Erreur lors de la generation du PDF\n");

    pdf_destroy(pdf);
}

void listerOperationsParComptePDF()
{
    char numero[20];
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    char contenu[5000] = "";
    char ligne[200];
    int trouve = 0;

    printf("Numero du compte : ");
    scanf("%s", numero);

    ACCOUNT *acc = rechercherCompteParNumero(numero);
    if (acc == NULL)
    {
        printf("Compte %s introuvable.\n", numero);
        return;
    }

    CUSTOMER *client = rechercherClientParNumero(acc->customerNumero);
    char nomClient[100] = "";
    if (client != NULL)
    {
        sprintf(nomClient, "%s %s", client->prenom, client->nom);
        free(client);
    }
    else
    {
        strcpy(nomClient, "CLIENT INCONNU");
    }
    free(acc);

    if (f == NULL)
    {
        printf("Aucune operation enregistree.\n");
        return;
    }

    rewind(f);
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if (strcmp(op.account.numero, numero) == 0)
        {
            trouve = 1;
            sprintf(ligne, "%s|%02d/%02d/%04d %02d:%02d|%.2f|%s\n",
                    op.numero,
                    op.operationDate.jour,
                    op.operationDate.mois,
                    op.operationDate.annee,
                    op.operationDate.heure,
                    op.operationDate.minute,
                    op.amount,
                    op.type);
            strcat(contenu, ligne);
        }
    }

    if (trouve)
    {
        char titre[100];
        sprintf(titre, "Releve du compte %s", numero);
        genererRapportPDF(titre, contenu, nomClient, 0);  // mode 0 = tableau
    }
    else
    {
        printf("Aucune operation pour ce compte.\n");
    }

    fclose(f);
}

void listerOperationsParType()
{
    int choix;

    do
    {
        printf("\n=== OPERATIONS PAR TYPE ===\n");
        puts("");
        printf("1. Operations de depot\n");
        printf("2. Operations de retrait\n");
        printf("3. Retour au menu principale\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch(choix)
        {
        case 1:
            listerOperationsParTypeDetail("DEPOT");
            break;
        case 2:
            listerOperationsParTypeDetail("RETRAIT");
            break;
        }
    }
    while(choix != 3);
}

void listerOperationsParTypeDetail(char type[])
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    int trouve = 0;

    if (f == NULL)
    {
        printf("Aucune operation enregistree.\n");
        return;
    }

    printf("\n=== OPERATIONS DE TYPE %s ===\n", type);
    printf("\n=========================================================================================================\n");
    printf("| %-10s | %-19s | %-10s | %-30s | %-20s |\n",
           "NUMERO", "DATE", "MONTANT", "CLIENT", "COMPTE");
    printf("=========================================================================================================\n");

    rewind(f);
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if (strcasecmp(op.type, type) == 0)
        {
            CUSTOMER *client = rechercherClientParNumero(op.account.customerNumero);
            char nomClient[50];

            if (client != NULL)
            {
                sprintf(nomClient, "%s %s", client->prenom, client->nom);
                free(client);
            }
            else
            {
                strcpy(nomClient, "CLIENT INCONNU");
            }

            printf("| %-10s | %02d/%02d/%04d %02d:%02d | %-10.2f | %-30s | %-20s |\n",
                   op.numero,
                   op.operationDate.jour,
                   op.operationDate.mois,
                   op.operationDate.annee,
                   op.operationDate.heure,
                   op.operationDate.minute,
                   op.amount,
                   nomClient,
                   op.account.numero);
            trouve = 1;
        }
    }

    if (!trouve)
    {
        printf("| %118s |\n", "Aucune operation de ce type");
    }

    printf("=========================================================================================================\n");
    fclose(f);
}

long getNombreOperationsCompte(char numeroCompte[])
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    long count = 0;

    if (f == NULL) return 0;

    rewind(f);
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if (strcmp(op.account.numero, numeroCompte) == 0)
        {
            count++;
        }
    }

    fclose(f);
    return count;
}

long getNombreOperationsCompteParType(char numeroCompte[], char type[])
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    long count = 0;

    if (f == NULL) return 0;

    rewind(f);
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if (strcmp(op.account.numero, numeroCompte) == 0 &&
                strcasecmp(op.type, type) == 0)
        {
            count++;
        }
    }

    fclose(f);
    return count;
}

void nombreOperationsParComptePDF()
{
    ACCOUNT acc;
    FILE *f_acc = fopen(FILE_ACCOUNTS, "rb");
    char contenu[5000] = "";
    char ligne[200];
    long nbOps;
    long total_operations = 0;
    int nb_comptes = 0;

    if (f_acc == NULL)
    {
        printf("Aucun compte enregistre.\n");
        return;
    }


    rewind(f_acc);
    while (fread(&acc, sizeof(ACCOUNT), 1, f_acc) == 1)
    {
        nbOps = getNombreOperationsCompte(acc.numero);

        CUSTOMER *client = rechercherClientParNumero(acc.customerNumero);
        char nomClient[100];
        if (client != NULL)
        {
            sprintf(nomClient, "%s %s", client->prenom, client->nom);
            free(client);
        }
        else
        {
            strcpy(nomClient, "CLIENT INCONNU");
        }

        sprintf(ligne, "%s|%s|%ld\n", acc.numero, nomClient, nbOps);
        strcat(contenu, ligne);

        total_operations += nbOps;
        nb_comptes++;
    }
    fclose(f_acc);

    char total_ligne[200];
    sprintf(total_ligne, "TOTAL|%d comptes|%ld operations\n", nb_comptes, total_operations);
    strcat(contenu, total_ligne);

    genererRapportPDF("Statistiques par compte", contenu, "-", 0);
}

void nombreOperationsParCompteEtType()
{
    char numero[20];
    long nbDepots, nbRetraits;

    printf("Numero du compte : ");
    scanf("%s", numero);

    if (!compteEstActif(numero))
    {
        printf("Compte %s non trouve ou inactif.\n", numero);
        return;
    }

    nbDepots = getNombreOperationsCompteParType(numero, "DEPOT");
    nbRetraits = getNombreOperationsCompteParType(numero, "RETRAIT");

    printf("\n=== STATISTIQUES DU COMPTE %s ===\n", numero);
    puts("");
    printf("Nombre de depots : %ld\n", nbDepots);
    printf("Nombre de retraits : %ld\n", nbRetraits);
    printf("Total operations : %ld\n", nbDepots + nbRetraits);
}

void fermerCompte()
{
    char numero[20];
    ACCOUNT *acc;

    printf("\n=== FERMETURE DE COMPTE ===\n");
    puts("");
    printf("Numero du compte a fermer : ");
    scanf("%s", numero);

    acc = rechercherCompteParNumero(numero);
    if (acc != NULL)
    {
        if (acc->actif == 0)
        {
            printf("Operation impossible: Compte %s est deja ferme.\n", numero);
        }
        else
        {
            acc->actif = 0;
            mettreAJourCompte(*acc);
            printf("Compte %s ferme avec succes.\n", numero);

            OPERATION op;
            op.account = *acc;
            op.amount = 0;
            strcpy(op.numero, generateNumeroOperation());
            op.operationDate = getCurrentDateTime();
            strcpy(op.type, "FERMETURE");
            saveOperationInFile(FILE_OPERATIONS, op);
        }
        free(acc);
    }
    else
    {
        printf("Compte %s introuvable.\n", numero);
    }
}

void reactiverCompte()
{
    char numero[20];
    ACCOUNT *acc;

    printf("\n=== REACTIVATION DE COMPTE ===\n");
    puts("");
    printf("Numero du compte a reactiver : ");
    scanf("%s", numero);

    acc = rechercherCompteParNumero(numero);
    if (acc != NULL)
    {
        if (acc->actif == 1)
        {
            printf("Le compte %s est deja actif.\n", numero);
        }
        else
        {
            acc->actif = 1;
            mettreAJourCompte(*acc);
            printf("Compte %s reactive avec succes.\n", numero);

            OPERATION op;
            op.account = *acc;
            op.amount = 0;
            strcpy(op.numero, generateNumeroOperation());
            op.operationDate = getCurrentDateTime();
            strcpy(op.type, "REACTIVATION");
            saveOperationInFile(FILE_OPERATIONS, op);
        }
        free(acc);
    }
    else
    {
        printf("Compte %s introuvable.\n", numero);
    }
}
