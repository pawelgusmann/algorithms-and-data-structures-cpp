#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
using namespace std;

struct kolejny {
    int liczba;
    kolejny** next;
};

kolejny* utworz_wezel() {
    kolejny* w = new kolejny;
    w->next = nullptr;
    return w;
}

void utworz_dzieci(kolejny*& head, int k) {
    head->next = new kolejny * [k];
    for (int i = 0; i < k; i++)
        head->next[i] = nullptr;
}

void dodaj(kolejny*& head, int n, int k) {
    int liczba;
    scanf("%d", &liczba);

    if (!head) {
        head = utworz_wezel();
        head->liczba = liczba;
        return;
    }

    if (head->liczba == liczba) {
        printf("%d exist\n", liczba);
        return;
    }

    if (head->next == nullptr) {
        utworz_dzieci(head, n);
    }

    kolejny* temp = head;
    int div = (liczba / n);
    int reszta = (liczba % n);

    while (true) {
        if (temp->next == nullptr) {
            utworz_dzieci(temp, k);
        }

        if (!temp->next[reszta]) {
            temp->next[reszta] = utworz_wezel();
            temp = temp->next[reszta];
            temp->liczba = liczba;

            return;
        }

        temp = temp->next[reszta];

        if (temp->liczba == liczba) {
            printf("%d exist\n", liczba);
            return;
        }
        reszta = (div % k);
        div = (div / k);
    }
}

void szukaj(kolejny*& head, int n, int k) {
    int liczba;
    scanf("%d", &liczba);

    if (head == nullptr) {
        printf("%d not exist\n", liczba);
        return;
    }

    if (head->liczba == liczba) {
        printf("%d exist\n", liczba);
        return;
    }

    kolejny* temp = head;
    int div = (liczba / n);
    int reszta = (liczba % n);

    while (true) {
        if (!temp->next || temp->next[reszta] == nullptr) {
            printf("%d not exist\n", liczba);
            return;
        }

        temp = temp->next[reszta];

        if (temp->liczba == liczba) {
            printf("%d exist\n", liczba);
            return;
        }

        reszta = div % k;
        div = (div / k);
    }
}

bool dziecko(kolejny* head, int k) {
    if (!head->next) {
        return false;
    }

    for (int i = 0; i < k; ++i) {
        if (head->next[i]) {
            return true;
        }
    }
    return false;
}

void lewa(kolejny*& temp, int& x, int k) {
    for (int i = 0; i < k; i++) {
        if (temp->next[i] != nullptr) {
            if (dziecko(temp->next[i], k) == 1) {
                lewa(temp->next[i], x, k);
            }
            else {
                kolejny* lewy = temp->next[i];
                temp->next[i] = nullptr;
                x = lewy->liczba;
                delete[] lewy->next;
                delete lewy;
            }

            return;
        }
    }
}

void usun(kolejny*& head, int n, int k) {
    int liczba;
    scanf("%d", &liczba);

    if (head == nullptr) {
        printf("%d not exist\n", liczba);
        return;
    }

    if (head->liczba == liczba) {
        if (dziecko(head, n) == 1) {
            int x;
            lewa(head, x, k);
            head->liczba = x;
        }
        else {
            delete[] head->next;
            delete head;
            head = nullptr;
        }
        return;
    }


    int div = (liczba / n);
    int reszta = (liczba % n);
    kolejny* temp = head;

    while (true) {
        if (temp->next == nullptr || temp->next[reszta] == nullptr) {
            printf("%d not exist\n", liczba);
            return;
        }

        if (temp->next[reszta]->liczba == liczba) {
            if (dziecko(temp->next[reszta], k) == 1) {
                int x;
                lewa(temp->next[reszta], x, k);
                temp->next[reszta]->liczba = x;
            }
            else {
                delete[] temp->next[reszta]->next;
                delete temp->next[reszta];
                temp->next[reszta] = nullptr;
            }
            return;
        }

        temp = temp->next[reszta];

        reszta = div % k;
        div = (div / k);
    }
}

void zobacz(kolejny* head, int k) {
    if (head == nullptr) {
        return;
    }
    else {
        printf("%d ", head->liczba);
        for (int i = 0; i < k; i++) {
            if (!head->next) {
                return;
            }

            if (head->next[i] != nullptr) {
                zobacz(head->next[i], k);
            }
        }
    }
}

void print(kolejny* head, int n, int k) {
    if (head == nullptr) {
        return;
    }
    printf("%d ", head->liczba);


    for (int i = 0; i < n; i++) {
        if (head->next[i] != nullptr) {
            zobacz(head->next[i], k);
        }
    }
    printf("\n");
}

void usun_wezel(kolejny* head, int arity) {
    if (!head) {
        return;
    }

    if (head->next != nullptr) {
        for (int i = 0; i < arity; ++i)
            usun_wezel(head->next[i], arity);
        delete[] head->next;
    }
    delete head;
}

void usun_pamiec(kolejny*& head, int n, int k) {
    if (head == nullptr) {
        return;
    }

    if (head->next != nullptr) {
        for (int i = 0; i < n; ++i)
            usun_wezel(head->next[i], k);
        delete[] head->next;
    }
    delete head;
    head = nullptr;
}

int main() {
    int liczba_operacji, mini, maks, n, k;
    scanf("%d %d %d %d %d", &liczba_operacji, &mini, &maks, &n, &k);

    kolejny* head = nullptr;

    char operacja;

    for (int i = 0; i < liczba_operacji; i++) {
        scanf(" %c", &operacja);

        if (operacja == 'I') {
            dodaj(head, n, k);
        }
        else if (operacja == 'L') {
            szukaj(head, n, k);
        }
        else if (operacja == 'D') {
            usun(head, n, k);
        }
        else if (operacja == 'P') {
            print(head, n, k);
        }
    }

    usun_pamiec(head, n, k);

    return 0;
}