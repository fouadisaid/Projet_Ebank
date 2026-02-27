#include "ebank.h"
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define FILE_ACCOUNTS "accounts.txt"
#define FILE_OPERATIONS "operations.txt"
#define FILE_CUSTOMERS "customers.txt"
#include "pdfgen.h"
#define FILE_PDF_OUTPUT "operations_report.pdf"
#define MAX_TELEPHONE 15
#define MAX_NOM 50
#define MAX_PRENOM 50

#define CLEAR system("cls");
#define PAUSE system("pause");
