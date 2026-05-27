#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h> // Include for isspace in loadData fix

/* ----------------- CONFIG ----------------- */
#define MAX_USERS 10
#define MAX_BANKS 12
#define MAX_ACCOUNTS 5
#define MAX_TRANSACTIONS 50
#define MAX_STOCKS 5
#define MAX_USER_STOCKS 10
#define MAX_SIPS 5
#define MAX_LINE 256

/* ----------------- STRUCTS ----------------- */
typedef struct {
    char text[100];             // transaction description (can contain spaces)
} Transaction;

typedef struct {
    char bankName[30];
    int pin;
    int accountNumber;          // 5-digit
    double balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int transactionCount;
} BankAccount;

typedef struct {
    char stockName[30];
    int quantity;
} UserStock;

// New struct for fixed SIP Schemes
typedef struct {
    char name[30];
    double monthlyAmount;
    // double growthRate; // Fixed at 3% per update for simplicity
} SIPScheme;

typedef struct {
    char sipName[30];
    double investedAmount; // The current value of the SIP
    int schemeIndex;       // Index to reference the scheme (for future deductions/details)
} UserSIP;

typedef struct {
    char username[30];
    char password[20];
    BankAccount accounts[MAX_ACCOUNTS];
    int accountCount;
    UserStock stocks[MAX_USER_STOCKS];
    int stockCount;
    UserSIP sips[MAX_SIPS];
    int sipCount;
} User;

/* ----------------- GLOBALS ----------------- */
User users[MAX_USERS];
int userCount = 0;
double stockPrices[MAX_STOCKS];

const char *availableStocks[MAX_STOCKS] = {"TCS","INFY","RELIANCE","HDFC","ICICI"};
const char *bankList[MAX_BANKS] = {
    "SBI","HDFC","ICICI","Axis","Kotak","PNB","BankOfBaroda","IndusInd","YesBank","Canara","Union","IDFC"
};

// Global list of fixed SIP Schemes (5 schemes)
#define MAX_SIP_SCHEMES 5
SIPScheme fixedSIPS[MAX_SIP_SCHEMES] = {
    {"HUL_Growth", 500.0,},
    {"Bajaj_Finance", 1000.0,},
    {"SmallCap_Focus", 750.0,},
    {"Tech_Opportunity", 1200.0,},
    {"Global_Bonds", 600.0,}
};

/* ----------------- DECLARATIONS ----------------- */
void saveData();
void loadData();
int generateAccountNumber();
void addTransaction(BankAccount *acc, const char *desc);
void updateStockPrices();
void updateSIPValues(User *u);
void signUp();
int loginPrompt();
void userMenu(int userIndex);
void bankMenu(User *u);
void createBankAccount(User *u);
int selectAccount(User *u);
void manageAccount(User *u, int accIndex);
void investmentMenu(User *u);
void stockMarket(User *u);
void sipMenu(User *u);

// Helper for trimming newline/whitespace
void trim_newline(char *s) {
    size_t L = strlen(s);
    while (L > 0 && isspace((unsigned char)s[L-1])) {
        s[--L] = '\0';
    }
}


/* ----------------- MAIN ----------------- */
int main() {
    srand((unsigned)time(NULL));
    loadData();

    while (1) {
        printf("\n---------------- Finance Fusion ----------------\n");
        printf("1. Sign Up (New User)\n");
        printf("2. Login (Existing User)\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        int ch;
        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            printf("Invalid input.\n");
            continue;
        }

        if (ch == 1) signUp();
        else if (ch == 2) {
            int idx = loginPrompt();
            if (idx >= 0) userMenu(idx);
        }
        else if (ch == 3) {
            saveData();
            printf("Goodbye!\n");
            return 0;
        } else {
            printf("Invalid choice.\n");
        }
    }
}

/* ----------------- USER / AUTH ----------------- */
// (signUp and loginPrompt are unchanged)
void signUp() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }
    User nu;
    printf("Enter username (no spaces): ");
    scanf("%29s", nu.username);
    printf("Enter password (no spaces): ");
    scanf("%19s", nu.password);
    nu.accountCount = 0;
    nu.stockCount = 0;
    nu.sipCount = 0;
    users[userCount++] = nu;
    saveData();
    printf("Sign up successful. You can now log in.\n");
}

int loginPrompt() {
    char uname[30], pwd[20];
    int i;
    printf("Username: ");
    scanf("%29s", uname);
    printf("Password: ");
    scanf("%19s", pwd);
    for (i = 0; i < userCount; ++i) {
        if (strcmp(users[i].username, uname) == 0 && strcmp(users[i].password, pwd) == 0) {
            printf("Login successful. Welcome %s!\n", uname);
            return i;
        }
    }
    printf("Invalid credentials.\n");
    return -1;
}

/* ----------------- USER MENU ----------------- */
// (userMenu is unchanged, only calls updated helpers)
void userMenu(int userIndex) {
    User *u = &users[userIndex];
    updateStockPrices();
    updateSIPValues(u);
    while (1) {
        printf("\n--- Main Menu for %s ---\n", u->username);
        printf("1. Bank Section\n");
        printf("2. Investment Section\n");
        printf("3. View Portfolio (Accounts / Investments)\n");
        printf("4. Logout\n");
        printf("Enter choice: ");
        int ch, i;
        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            printf("Invalid\n");
            continue;
        }
        if (ch == 1) bankMenu(u);
        else if (ch == 2) investmentMenu(u);
        else if (ch == 3) {
            printf("\n--- Portfolio ---\n");
            for (i=0;i<u->accountCount;i++){
                BankAccount *a = &u->accounts[i];
                printf("%d) %s A/C:%d Bal:%.2f\n", i+1, a->bankName, a->accountNumber, a->balance);
            }
            printf("\nStocks:\n");
            for ( i=0;i<u->stockCount;i++) printf("%s : %d\n", u->stocks[i].stockName, u->stocks[i].quantity);
            printf("\nSIPs (Current Value):\n");
            for (i=0;i<u->sipCount;i++) printf("%s (Scheme #%d) : %.2f\n", u->sips[i].sipName, u->sips[i].schemeIndex + 1, u->sips[i].investedAmount);
        }
        else if (ch == 4) { saveData(); printf("Logged out.\n"); return; }
        else printf("Invalid.\n");
    }
}

/* ----------------- BANK ----------------- */
// (Bank functions are essentially unchanged)
void bankMenu(User *u) {
    while (1) {
        printf("\n--- Bank Menu ---\n");
        printf("1. Create Bank Account\n");
        printf("2. Manage Existing Accounts\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        int ch;
        if (scanf("%d", &ch) != 1) {
            while(getchar()!='\n');
            printf("Invalid\n");
            continue;
        }
        if (ch == 1) createBankAccount(u);
        else if (ch == 2) {
            if (u->accountCount == 0) { printf("No accounts.\n"); continue; }
            int idx = selectAccount(u);
            if (idx >= 0) manageAccount(u, idx);
        }
        else if (ch == 3) { saveData(); return; }
        else printf("Invalid.\n");
    }
}

void createBankAccount(User *u) {
    if (u->accountCount >= MAX_ACCOUNTS) {
        printf("Max accounts reached.\n");
        return;
    }
    int i;
    printf("Select bank:\n");
    for (i=0;i<MAX_BANKS;i++) printf("%d. %s\n", i+1, bankList[i]);
    int choice; scanf("%d", &choice);
    if (choice<1 || choice>MAX_BANKS) { printf("Invalid bank.\n"); return; }
    BankAccount na;
    strncpy(na.bankName, bankList[choice-1], sizeof(na.bankName)-1);
    na.bankName[sizeof(na.bankName)-1] = '\0';
    printf("Set 4-digit PIN: "); scanf("%d", &na.pin);
    na.accountNumber = generateAccountNumber();
    na.balance = 0.0;
    na.transactionCount = 0;
    u->accounts[u->accountCount++] = na;
    printf("Account created: Bank %s A/C %d\n", na.bankName, na.accountNumber);

    double dep;
    printf("Enter initial deposit (0 for none): ");
    scanf("%lf", &dep);
    if (dep > 0) {
        u->accounts[u->accountCount - 1].balance += dep;
        char desc[100];
        snprintf(desc, sizeof(desc), "Initial deposit: %.2f", dep);
        addTransaction(&u->accounts[u->accountCount - 1], desc);
        printf("Deposited %.2f\n", dep);
    } else {
        printf("No initial deposit.\n");
    }
    saveData();
}

int selectAccount(User *u) {
	int i;
    printf("Select account:\n");
    for (i=0;i<u->accountCount;i++)
        printf("%d. %s A/C:%d Bal:%.2f\n", i+1, u->accounts[i].bankName, u->accounts[i].accountNumber, u->accounts[i].balance);
    int idx; scanf("%d",&idx);
    if (idx < 1 || idx > u->accountCount) { printf("Invalid choice.\n"); return -1; }
    return idx-1;
}

void manageAccount(User *u, int accIndex) {
    BankAccount *acc = &u->accounts[accIndex];
    while (1) {
        printf("\n--- Manage %s A/C:%d ---\n", acc->bankName, acc->accountNumber);
        printf("1. Deposit\n2. Withdraw\n3. Transaction History\n4. Back\n");
        int ch, t; scanf("%d",&ch);
        if (ch == 1) {
            double amt; printf("Amount to deposit: "); scanf("%lf",&amt);
            if (amt > 0) { acc->balance += amt; char d[120]; snprintf(d,sizeof(d),"Deposited: %.2f", amt); addTransaction(acc, d); printf("Deposited.\n"); }
            else printf("Invalid.\n");
        } else if (ch == 2) {
            double amt; printf("Amount to withdraw: "); scanf("%lf",&amt);
            if (amt <= 0) printf("Invalid amount.\n");
            else if (amt > acc->balance) printf("Insufficient balance.\n");
            else { acc->balance -= amt; char d[120]; snprintf(d,sizeof(d),"Withdrew: %.2f", amt); addTransaction(acc, d); printf("Withdrawn.\n"); }
        } else if (ch == 3) {
            printf("\n--- Transactions ---\nBalance: %.2f\n", acc->balance);
            if (acc->transactionCount == 0) printf("No transactions.\n");
            else for (t=0;t<acc->transactionCount;t++) printf("%d. %s\n", t+1, acc->transactions[t].text);
        } else if (ch == 4) { saveData(); return; }
        else printf("Invalid.\n");
    }
}

/* ----------------- INVESTMENTS ----------------- */
// (investmentMenu and stockMarket are unchanged)
void investmentMenu(User *u) {
    while (1) {
        printf("\n--- Investment Menu ---\n");
        printf("1. Stock Market\n2. SIP\n3. Back\n");
        int ch; scanf("%d",&ch);
        if (ch == 1) stockMarket(u);
        else if (ch == 2) sipMenu(u);
        else if (ch == 3) { saveData(); return; }
        else printf("Invalid.\n");
    }
}

void stockMarket(User *u) {
    updateStockPrices();
    int i;
    printf("\n--- Stock Market ---\n");
    for (i=0;i<MAX_STOCKS;i++) printf("%d. %s Price: %.2f\n", i+1, availableStocks[i], stockPrices[i]);

    printf("Do you want to buy? 1=Yes 0=No: ");
    int buy; scanf("%d",&buy);
    if (!buy) return;

    int s; printf("Choose stock (number): "); scanf("%d",&s);
    if (s<1 || s>MAX_STOCKS) { printf("Invalid stock.\n"); return; }
    if (u->accountCount == 0) { printf("No bank account to pay from.\n"); return; }
    int accIdx = selectAccount(u);
    if (accIdx < 0) return;
    BankAccount *acc = &u->accounts[accIdx];
    int pin; printf("Enter PIN for account: "); scanf("%d",&pin);
    if (pin != acc->pin) { printf("Wrong PIN.\n"); return; }

    int qty; printf("Enter quantity to buy: "); scanf("%d",&qty);
    if (qty <= 0) { printf("Invalid qty.\n"); return; }
    double cost = stockPrices[s-1] * qty;
    if (cost > acc->balance) { printf("Insufficient funds.\n"); return; }
    acc->balance -= cost;
    char td[120]; snprintf(td,sizeof(td),"Bought %d %s for %.2f", qty, availableStocks[s-1], cost);
    addTransaction(acc, td);

    int found = -1;
    for (i=0;i<u->stockCount;i++) if (strcmp(u->stocks[i].stockName, availableStocks[s-1])==0) { found = i; break; }
    if (found >= 0) u->stocks[found].quantity += qty;
    else {
        if (u->stockCount < MAX_USER_STOCKS) {
            strncpy(u->stocks[u->stockCount].stockName, availableStocks[s-1], 29);
            u->stocks[u->stockCount].stockName[29]='\0';
            u->stocks[u->stockCount].quantity = qty;
            u->stockCount++;
        } else printf("Stock holding limit reached.\n");
    }
    printf("Purchase complete.\n");
    saveData();
}

/* SIP - **MODIFIED** */
void sipMenu(User *u) {
    printf("\n1. Create SIP\n2. Withdraw SIP\n3. Back\nChoice: ");
    int ch, i; scanf("%d",&ch);
    
    if (ch == 1) {
        if (u->sipCount >= MAX_SIPS) { printf("Max SIPs reached (%d).\n", MAX_SIPS); return; }
        if (u->accountCount == 0) { printf("No bank account to debit from.\n"); return; }

        printf("\n--- Available SIP Schemes ---\n");
        for (i=0; i<MAX_SIP_SCHEMES; i++) {
            printf("%d. %s (Monthly: %.2f INR)\n", i+1, fixedSIPS[i].name, fixedSIPS[i].monthlyAmount);
        }
        
        int schemeChoice; printf("Select SIP scheme (number): "); scanf("%d",&schemeChoice);
        if (schemeChoice < 1 || schemeChoice > MAX_SIP_SCHEMES) { printf("Invalid scheme choice.\n"); return; }
        
        int schemeIdx = schemeChoice - 1;
        double amt = fixedSIPS[schemeIdx].monthlyAmount;
        
        // Check if user already has this specific SIP scheme
        for (i = 0; i < u->sipCount; i++) {
            if (u->sips[i].schemeIndex == schemeIdx) {
                printf("You already have the '%s' SIP.\n", fixedSIPS[schemeIdx].name);
                return;
            }
        }

        int accIdx = selectAccount(u);
        if (accIdx < 0) return;
        BankAccount *acc = &u->accounts[accIdx];
        int pin; printf("Enter PIN: "); scanf("%d",&pin);
        if (pin != acc->pin) { printf("Wrong PIN.\n"); return; }
        
        if (amt > acc->balance) { printf("Insufficient funds (requires %.2f).\n", amt); return; }
        
        // Deduct initial investment
        acc->balance -= amt;
        char td[120]; snprintf(td,sizeof(td),"Initial investment %.2f in SIP %s", amt, fixedSIPS[schemeIdx].name);
        addTransaction(acc, td);
        
        // Save new SIP
        strncpy(u->sips[u->sipCount].sipName, fixedSIPS[schemeIdx].name, 29); 
        u->sips[u->sipCount].sipName[29]='\0';
        u->sips[u->sipCount].investedAmount = amt; // Initial investment is the starting amount
        u->sips[u->sipCount].schemeIndex = schemeIdx;
        u->sipCount++;
        
        printf("SIP '%s' created and initial investment of %.2f deducted.\n", fixedSIPS[schemeIdx].name, amt);
        saveData();
        
    } else if (ch == 2) {
    	int i;
        if (u->sipCount == 0) { printf("No SIPs.\n"); return; }
        printf("SIPs:\n");
        for (i=0;i<u->sipCount;i++) printf("%d. %s : %.2f\n", i+1, u->sips[i].sipName, u->sips[i].investedAmount);
        int pick; printf("Select SIP to withdraw: "); scanf("%d",&pick);
        if (pick < 1 || pick > u->sipCount) { printf("Invalid.\n"); return; }
        int accIdx = selectAccount(u);
        if (accIdx < 0) return;
        BankAccount *acc = &u->accounts[accIdx];
        
        double withdrawalAmt = u->sips[pick-1].investedAmount;

        acc->balance += withdrawalAmt;
        char td[120]; snprintf(td,sizeof(td),"Withdrew %.2f from SIP %s", withdrawalAmt, u->sips[pick-1].sipName);
        addTransaction(acc, td);
        
        // Shift array to remove the withdrawn SIP
        int k;
        for ( k = pick-1; k < u->sipCount - 1; k++) u->sips[k] = u->sips[k+1];
        u->sipCount--;
        
        printf("SIP withdrawn and %.2f credited to selected account.\n", withdrawalAmt);
        saveData();
        
    } else return;
}

/* ----------------- HELPERS ----------------- */
// (addTransaction, generateAccountNumber, updateStockPrices are unchanged)
void addTransaction(BankAccount *acc, const char *desc) {
    if (acc->transactionCount >= MAX_TRANSACTIONS) {
        /* shift left */
        int i;
        for (i=1;i<acc->transactionCount;i++) acc->transactions[i-1] = acc->transactions[i];
        acc->transactionCount--;
    }
    // Add timestamp for better logging
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char stamp[20];
    strftime(stamp, sizeof(stamp), "[%H:%M]", tm);

    char full_desc[100];
    snprintf(full_desc, sizeof(full_desc), "%s %s", stamp, desc);

    strncpy(acc->transactions[acc->transactionCount].text, full_desc, sizeof(acc->transactions[acc->transactionCount].text)-1);
    acc->transactions[acc->transactionCount].text[sizeof(acc->transactions[acc->transactionCount].text)-1] = '\0';
    acc->transactionCount++;
}

int generateAccountNumber() {
    return 10000 + rand() % 90000;
}

void updateStockPrices() {
	int i;
    for (i=0;i<MAX_STOCKS;i++) {
        int base = 100 + rand()%101;
        int change = rand()%21 - 10;
        stockPrices[i] = (double)(base + change);
        if (stockPrices[i] < 1.0) stockPrices[i] = 1.0;
    }
}

// SIP growth logic now depends on scheme index
void updateSIPValues(User *u) {
    /* Simple 3% increase on each SIP (compounding) */
    int i;
    for (i=0;i<u->sipCount;i++) {
        // We can check the scheme index here for potential different rates,
        // but for now, it's a fixed 3% as per the request.
        u->sips[i].investedAmount *= 1.03; 
    }
    printf("\nSIP values updated by 3.0%%.\n");
}

/* ----------------- FILE I/O ----------------- */
/* File format (readable):
    userCount
    for each user:
      username password accountCount stockCount sipCount
      for each account:
        bankName accountNumber pin balance transactionCount
        then transactionCount lines (full line is transaction text)
      for each stock:
        stockName quantity
      for each sip:
        sipName investedAmount schemeIndex <--- ADDED schemeIndex
*/

void saveData() {
    FILE *f = fopen("userdata.txt","w");
    if (!f) { printf("Warning: cannot save data file.\n"); return; }
    fprintf(f, "%d\n", userCount);
    int u;
    for (u=0; u<userCount; u++) {
        User *user = &users[u];
        fprintf(f, "%s %s %d %d %d\n", user->username, user->password, user->accountCount, user->stockCount, user->sipCount);
        int a;
        for (a=0; a<user->accountCount; a++) {
            BankAccount *acc = &user->accounts[a];
            fprintf(f, "%s %d %d %.2f %d\n", acc->bankName, acc->accountNumber, acc->pin, acc->balance, acc->transactionCount);
            int t;
            for (t=0; t<acc->transactionCount; t++) {
                /* write full transaction line */
                fprintf(f, "%s\n", acc->transactions[t].text);
            }
        }
        int s;
        for (s=0; s<user->stockCount; s++) {
            fprintf(f, "%s %d\n", user->stocks[s].stockName, user->stocks[s].quantity);
        }
        int si;
        for (si=0; si<user->sipCount; si++) {
            // Save schemeIndex as well
            fprintf(f, "%s %.2f %d\n", user->sips[si].sipName, user->sips[si].investedAmount, user->sips[si].schemeIndex);
        }
    }
    fclose(f);
}

void loadData() {
    FILE *f = fopen("userdata.txt","r");
    if (!f) return; // no data yet
    char line[MAX_LINE];
    if (!fgets(line, sizeof(line), f)) { fclose(f); return; }
    userCount = atoi(line);
    int u;
    for (u=0; u<userCount && u < MAX_USERS; u++) {
        User *user = &users[u];
        if (!fgets(line, sizeof(line), f)) break;
        int ac, sc, sic;
        if (sscanf(line, "%29s %19s %d %d %d", user->username, user->password, &ac, &sc, &sic) != 5) {
            userCount = u; break;
        }
        user->accountCount = ac; user->stockCount = sc; user->sipCount = sic;
        int a;
        for (a=0; a<user->accountCount; a++) {
            if (!fgets(line, sizeof(line), f)) { userCount = u; return; }
            BankAccount *acc = &user->accounts[a];
            int tcount;
            if (sscanf(line, "%29s %d %d %lf %d", acc->bankName, &acc->accountNumber, &acc->pin, &acc->balance, &tcount) != 5) {
                userCount = u; return;
            }
            acc->transactionCount = tcount;
            int t;
            for (t=0;t<tcount;t++) {
                if (!fgets(line, sizeof(line), f)) { acc->transactionCount = t; break; }
                trim_newline(line); // Use helper function
                strncpy(acc->transactions[t].text, line, sizeof(acc->transactions[t].text)-1);
                acc->transactions[t].text[sizeof(acc->transactions[t].text)-1]='\0';
            }
        }
        int s;
        for (s=0; s<user->stockCount; s++) {
            if (!fgets(line, sizeof(line), f)) { user->stockCount = s; break; }
            if (sscanf(line, "%29s %d", user->stocks[s].stockName, &user->stocks[s].quantity) != 2) { user->stockCount = s; break; }
        }
        int si;
        for (si=0; si<user->sipCount; si++) {
            if (!fgets(line, sizeof(line), f)) { user->sipCount = si; break; }
            int schemeIdx;
            // Load schemeIndex as well
            if (sscanf(line, "%29s %lf %d", user->sips[si].sipName, &user->sips[si].investedAmount, &schemeIdx) != 3) { user->sipCount = si; break; }
            user->sips[si].schemeIndex = schemeIdx;
        }
    }
    fclose(f);
}
