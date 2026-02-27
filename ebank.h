typedef struct
{
    int jour;
    int mois;
    int annee;
    int heure;
    int minute;
    int seconde;
} DATETIME;

typedef struct
{
    char numero[20];
    char nom[50];
    char prenom[50];
    char telephone[15];
    DATETIME dateCreation;
    int actif;
} CUSTOMER;

typedef struct
{
    char numero[45];
    char customerNumero[20];
    float balance;
    DATETIME createdAt;
    int actif;
} ACCOUNT;

typedef struct
{
    char numero[45];
    char type[50];
    float amount;
    ACCOUNT account;
    DATETIME operationDate;
} OPERATION;

DATETIME getCurrentDateTime();
void afficherDateTime(DATETIME dt);
char *generateNumeroCompte();
char *generateNumeroOperation();
void creerCompte();
void listerComptes();
ACCOUNT *rechercherCompteParNumero(char[]);
void depot(char[], float);
void retrait(char numeroCompte[], float montant);
void listerOperations();
int nombreComptes();
int quitterApplication();

long getFileSize(char[]);
void saveAccountInFile(char[], ACCOUNT);
void saveOperationInFile(char[], OPERATION);
void afficherCompte(ACCOUNT);
void afficherOperation(OPERATION);
char* generateNumeroClient();
int telephoneExiste(char telephone[]);
void creerNouveauClient();
CUSTOMER* rechercherClientParTelephone(char telephone[]);
CUSTOMER* rechercherClientParNumero(char numeroClient[]);
void listerClients();
void sauvegarderClient(CUSTOMER c);

void listerComptesParClient();
void listerOperationsParComptePDF();
void listerOperationsParType();
void nombreOperationsParComptePDF();
void nombreOperationsParCompteEtType();
void fermerCompte();
void reactiverCompte();
int compteEstActif(char numeroCompte[]);
void mettreAJourCompte(ACCOUNT acc);
void listerOperationsParTypeDetail(char type[]);
long getNombreOperationsCompte(char numeroCompte[]);
long getNombreOperationsCompteParType(char numeroCompte[], char type[]);
void genererRapportPDF(char titre[], char contenu[], char nomClient[], int mode);


