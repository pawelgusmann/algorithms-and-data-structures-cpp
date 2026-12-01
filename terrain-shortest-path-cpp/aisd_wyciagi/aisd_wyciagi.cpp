#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

struct Lift {
    int cel;
    int czas_trwania;
    int minuty_odjazu;
    Lift* next;
};

struct Status {
    int czas;
    int pozycja;
};

const int dx[4] = { 1, 0,  0,  -1 };
const int dy[4] = { 0,  1,  -1, 0 };

void status_Swap(Status* heap, int i, int j) {
    Status tmp = heap[i];
    heap[i] = heap[j];
    heap[j] = tmp;
}

void sortuj_w_gore(Status* heap, int miejsce) {
    while (miejsce != 0) {
        int rodzic = (miejsce - 1) / 2;

        if (heap[miejsce].czas < heap[rodzic].czas) {
            status_Swap(heap, miejsce, rodzic);
        }
        else {
            break;
        }
        miejsce = rodzic;
    }
}

void dodaj(Status* heap, int& heapsize, int czas, int pozycja) {
    heap[heapsize].czas = czas;
    heap[heapsize].pozycja = pozycja;

    sortuj_w_gore(heap, heapsize);

    heapsize++;
}

void sortuj_w_dol(Status* heap, int n, int i) {
    while (true) {
        int l = 2 * i + 1, r = 2 * i + 2, smallest = i;

        if (l < n && heap[l].czas < heap[smallest].czas)
            smallest = l;
        if (r < n && heap[r].czas < heap[smallest].czas)
            smallest = r;
        if (smallest == i)
            break;
        status_Swap(heap, i, smallest);
        i = smallest;
    }
}

Status usun(Status* heap, int& heapsize) {
    Status temp = heap[0];

    status_Swap(heap, 0, heapsize - 1);
    heapsize--;

    sortuj_w_dol(heap, heapsize, 0);

    return temp;
}

int dikstra(int start, int koniec, int szerokosc, int wysokosc, int liczba_wyc, Lift** wyciagi, int* gory) {
    int n = szerokosc * wysokosc;

    int* dystans = new int[n];

    for (int i = 0; i < n; i++) {
        dystans[i] = 2147483647;
    }

    Status* heap = new Status[n + liczba_wyc + 5];

    int heap_size = 0;
    dystans[start] = 0;

    dodaj(heap, heap_size, 0, start);

    while (heap_size > 0) {
        Status temp = usun(heap, heap_size);

        if (dystans[temp.pozycja] >= temp.czas) {
            if (temp.pozycja == koniec) {
                delete[] dystans;
                delete[] heap;
                return temp.czas;
            }

            int x = temp.pozycja % szerokosc;
            int y = temp.pozycja / szerokosc;

            for (int d = 0; d < 4; d++) {
                int nowy_x = x + dx[d];
                int nowy_y = y + dy[d];
                if (nowy_x >= 0 && nowy_x < szerokosc && nowy_y >= 0 && nowy_y < wysokosc) {
                    int punkt = nowy_y * szerokosc + nowy_x, dodatkowy_czas;

                    if (gory[punkt] > gory[temp.pozycja]) {
                        dodatkowy_czas = gory[punkt] - gory[temp.pozycja] + 1;
                    }
                    else {
                        dodatkowy_czas = 1;
                    }

                    if (dystans[punkt] > temp.czas + dodatkowy_czas) {
                        dystans[punkt] = temp.czas + dodatkowy_czas;
                        dodaj(heap, heap_size, dystans[punkt], punkt);
                    }
                }
            }

            for (Lift* w = wyciagi[temp.pozycja]; w; w = w->next) {
                int punkt = w->cel;
                int wait = (w->minuty_odjazu - (temp.czas % w->minuty_odjazu)) % w->minuty_odjazu;
                int nowy_czas = temp.czas + wait + w->czas_trwania;
                if (nowy_czas < dystans[punkt]) {
                    dystans[punkt] = nowy_czas;
                    dodaj(heap, heap_size, nowy_czas, punkt);
                }
            }
        }
    }

    delete[] dystans;
    delete[] heap;

    return -1;
}


int main()
{
    int szerokosc, wysokosc, x_start, y_start, x_meta, y_meta, liczba_wyc;
    scanf("%d %d %d %d %d %d %d", &szerokosc, &wysokosc, &x_start, &y_start, &x_meta, &y_meta, &liczba_wyc);

    int start = y_start * szerokosc + x_start;
    int koniec = y_meta * szerokosc + x_meta;

    int n = szerokosc * wysokosc;
    Lift** wyciagi = new Lift * [n];

    for (int i = 0; i < n; i++)
        wyciagi[i] = nullptr;

    for (int i = 0; i < liczba_wyc; i++) {
        int x_s, y_s, x_cel, y_cel, czas_trawnia, minuty_odjazu;

        scanf("%d %d %d %d %d %d", &x_s, &y_s, &x_cel, &y_cel, &czas_trawnia, &minuty_odjazu);

        int start_wyciagu = y_s * szerokosc + x_s;

        Lift* nowy = new Lift;
        nowy->cel = y_cel * szerokosc + x_cel;
        nowy->czas_trwania = czas_trawnia;
        nowy->minuty_odjazu = minuty_odjazu;
        nowy->next = nullptr;

        if (wyciagi[start_wyciagu] == nullptr) {
            wyciagi[start_wyciagu] = nowy;
        }
        else {
            Lift* temp = wyciagi[start_wyciagu];

            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = nowy;
        }
    }

    int* gory = new int[n];
    for (int i = 0; i < wysokosc; i++)
        for (int j = 0; j < szerokosc; j++)
            scanf("%d", &gory[i * szerokosc + j]);


    cout << dikstra(start, koniec, szerokosc, wysokosc, liczba_wyc, wyciagi, gory);


    for (int i = 0; i < n; i++) {
        Lift* temp = wyciagi[i];
        while (temp) {
            Lift* next = temp->next;
            delete temp;
            temp = next;
        }
    }

    delete[] gory;
    delete[] wyciagi;

    return 0;
}