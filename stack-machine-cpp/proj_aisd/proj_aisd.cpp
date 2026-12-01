#include <iostream>

using namespace std;

struct Lista {
	char znak;
	Lista* next;
};

struct Stos {
	Lista* lista;
	Stos* next;
};

void lista_push(Lista*& head, char znak) {
	Lista* nowy = new Lista;
	nowy->znak = znak;
	nowy->next = head;
	head = nowy;
}

void lista_push_liczba(Lista*& head, int liczba) {
	if (liczba < 10) {
		lista_push(head, liczba + '0');
		return;
	}

	lista_push_liczba(head, liczba / 10);

	lista_push(head, (liczba % 10) + '0');
}

void lista_pop(Lista*& head) {
	if (head == nullptr) {
		return;
	}
	Lista* temp = head;
	head = head->next;
	delete temp;
}

void stos_push(Stos*& head) {
	Stos* nowy = new Stos;
	Lista* lista = nullptr;
	nowy->lista = lista;
	nowy->next = head;
	head = nowy;
}

void stos_push_kopia(Stos*& head, Lista* lista) {
	Stos* nowy = new Stos;
	nowy->lista = lista;
	nowy->next = head;
	head = nowy;
}

void lista_delete(Lista*& head) {
	if (head == nullptr) {
		return;
	}

	lista_delete(head->next);
	delete head;
	head = nullptr;
}

void stos_pop(Stos*& head) {
	if (head != nullptr) {
		Stos* temp = head;
		head = head->next;
		lista_delete(temp->lista);
		delete temp;
	}
}

void wypisz_liste(Lista* head) {
	if (head == nullptr) {
		return;
	}
	cout << head->znak;
	wypisz_liste(head->next);
}

void wypisz_stos(Stos* head, int index) {
	if (head == nullptr) {
		return;
	}

	wypisz_stos(head->next, index + 1);

	cout << index << ": ";
	wypisz_liste(head->lista);
	cout << endl;
}

Lista* lista_kopiuj(Lista* orginal) {
	if (orginal == nullptr) {
		return nullptr;
	}

	Lista* kopia = new Lista;
	kopia->znak = orginal->znak;
	kopia->next = lista_kopiuj(orginal->next);
	return kopia;
}

Stos* znajdz_element_stosu(Stos* stos_head, int n) {
	if (stos_head == nullptr || n < 0) {
		return nullptr;
	}
	if (n == 0) {
		return stos_head;
	}

	return znajdz_element_stosu(stos_head->next, n - 1);
}

void stos_zamiana_gorne_elementy(Stos*& stos_head) {
	Stos* elem_gorny = stos_head;
	Stos* elem_nizej = stos_head->next;

	Lista* temp = elem_gorny->lista;
	elem_gorny->lista = elem_nizej->lista;
	elem_nizej->lista = temp;
}

bool sprawdz_minus(Lista* head) {
	if (head == nullptr) {
		return false;
	}
	if (head->znak == '-') {
		return true;
	}
	return sprawdz_minus(head->next);
}

int wynik_liczbowy(Lista* head, int czynnik) {
	if (head == nullptr || head->znak == '-') {
		return 0;
	}

	int suma = (head->znak - '0') * czynnik;

	return suma + wynik_liczbowy(head->next, czynnik * 10);
}

int zdejmij_liczbe(Stos*& stos_head) {
	int wynik = wynik_liczbowy(stos_head->lista, 1);
	if (sprawdz_minus(stos_head->lista) == 1) {
		wynik *= (-1);
	}

	return wynik;
}

void minusik(Lista*& head) {
	if (head == nullptr) {
		lista_push(head, '-');
		return;
	}
	else if (head->next == nullptr) {
		if (head->znak == '-') {
			delete head;
			head = nullptr;
		}
		else {
			Lista* nowy = new Lista;
			nowy->znak = '-';
			nowy->next = nullptr;
			head->next = nowy;
		}
		return;
	}
	minusik(head->next);
}

void wartosc_bezwzgledna(Lista*& head) {
	if (head == nullptr) {
		return;
	}

	if (head->next == nullptr) {
		if (head->znak == '-') {
			delete head;
			head = nullptr;
		}
		return;
	}
	wartosc_bezwzgledna(head->next);
}

void polacz_listy(Lista*& head, Lista* temp) {
	if (head == nullptr) {
		head = temp;
		return;
	}

	if (head->next == nullptr) {
		head->next = temp;
		return;
	}

	polacz_listy(head->next, temp);
}

int dlugosc_listy(Lista* head) {
	if (head == nullptr) {
		return 0;
	}
	return 1 + dlugosc_listy(head->next);
}

void porownaj_liczby(Lista* A, Lista* B, int& sprawdzacz) {
	if (A == nullptr or B == nullptr) {
		return;
	}

	if (A->znak > B->znak) {
		sprawdzacz = 1;
	}
	else if (A->znak < B->znak) {
		sprawdzacz = -1;
	}

	porownaj_liczby(A->next, B->next, sprawdzacz);
}

void usun_zero(Lista*& temp) {
	if (temp == nullptr || temp->next == nullptr) {
		return;
	}

	usun_zero(temp->next);

	if (temp->next->next == nullptr || temp->next->next->znak == '-') {
		if (temp->next->znak == '0') {
			Lista* tmp = temp->next;
			temp->next = temp->next->next;
			delete tmp;
		}
	}
}

// 1 = A > B | 0 = A = B | -1 = A < B
int porownaj(Lista* A_org, Lista* B_org) {
	Lista* A = lista_kopiuj(A_org);
	Lista* B = lista_kopiuj(B_org);

	usun_zero(A);
	usun_zero(B);

	bool minusA = sprawdz_minus(A);
	bool minusB = sprawdz_minus(B);
	int dlugoscA = dlugosc_listy(A);
	int dlugoscB = dlugosc_listy(B);
	int sprawdzacz = 0;

	wartosc_bezwzgledna(A);
	wartosc_bezwzgledna(B);

	if ((A == nullptr && B == nullptr) ||
		(A != nullptr && A->znak == '0' && A->next == nullptr && B != nullptr && B->znak == '0' && B->next == nullptr)) {
		lista_delete(A);
		lista_delete(B);
		return 0;
	}

	if (minusA == 0 and minusB == 0) {
		if (dlugoscA > dlugoscB) {
			lista_delete(A);
			lista_delete(B);
			return 1;
		}
		else if (dlugoscA < dlugoscB) {
			lista_delete(A);
			lista_delete(B);
			return -1;
		}
		else {
			porownaj_liczby(A, B, sprawdzacz);
			lista_delete(A);
			lista_delete(B);
			return sprawdzacz;
		}
	}
	else if (minusA == 1 and minusB == 0) {
		lista_delete(A);
		lista_delete(B);
		return -1;
	}
	else if (minusA == 0 and minusB == 1) {
		lista_delete(A);
		lista_delete(B);
		return 1;
	}
	else if (minusA == 1 and minusB == 1) {
		if (dlugoscA > dlugoscB) {
			lista_delete(A);
			lista_delete(B);
			return -1;
		}
		else if (dlugoscA < dlugoscB) {
			lista_delete(A);
			lista_delete(B);
			return 1;
		}
		else {
			porownaj_liczby(A, B, sprawdzacz);
			lista_delete(A);
			lista_delete(B);
			return sprawdzacz * (-1);
		}
	}
	return 0;
}

void podaj(Lista*& head) {
	if (head == nullptr) {
		return;
	}
	if (head->znak == '0') {
		head->znak = '9';
		podaj(head->next);
	}
	else {
		head->znak = head->znak - 1;
	}
}

void odejmij(Lista*& A, Lista* B, Lista*& wynik) {
	if (A == nullptr) {
		return;
	}

	if (B != nullptr) {
		if (A->znak >= B->znak) {
			lista_push_liczba(wynik, (A->znak - '0') - (B->znak - '0'));
		}
		else {
			podaj(A->next);
			lista_push_liczba(wynik, (A->znak - '0') + 10 - (B->znak - '0'));
		}
		odejmij(A->next, B->next, wynik);
	}
	else {
		lista_push_liczba(wynik, (A->znak - '0'));
		odejmij(A->next, B, wynik);
	}
}

void dodaj(Lista*& A, Lista* B, Lista*& wynik, int przeniesienie) {
	if ((A == nullptr && B == nullptr) ||
		(A != nullptr && B != nullptr && A->znak == '-' && B->znak == '-')) {
		if (przeniesienie != 0) {
			lista_push_liczba(wynik, przeniesienie);
		}
		return;
	}

	if (A == nullptr) {
		int suma = (B->znak - '0') + przeniesienie;
		lista_push_liczba(wynik, suma % 10);
		dodaj(A, B->next, wynik, suma / 10);
	}
	else if (B == nullptr) {
		int suma = (A->znak - '0') + przeniesienie;
		lista_push_liczba(wynik, suma % 10);
		dodaj(A->next, B, wynik, suma / 10);
	}
	else {
		int suma = (A->znak - '0') + (B->znak - '0') + przeniesienie;
		lista_push_liczba(wynik, suma % 10);
		dodaj(A->next, B->next, wynik, suma / 10);
	}
}

void odwracanie(Lista* head, Lista*& wynik_odwr) {
	if (head == nullptr) {
		return;
	}
	lista_push(wynik_odwr, head->znak);
	odwracanie(head->next, wynik_odwr);
}

void dodawanie(Stos*& head) {
	Lista* A = head->lista;
	Lista* B = head->next->lista;
	Lista* wynik = nullptr;

	bool minusA = sprawdz_minus(A);
	bool minusB = sprawdz_minus(B);
	wartosc_bezwzgledna(A);
	wartosc_bezwzgledna(B);
	bool minus = 0;

	if (minusA == 0 and minusB == 0) {
		dodaj(A, B, wynik, 0);
	}
	else if (minusA == 1 and minusB == 1) {
		dodaj(A, B, wynik, 0);
		minus = 1;
	}
	else {
		int temp = porownaj(A, B);

		if (temp == 0) {
			lista_push(wynik, '0');
		}
		else if (minusA == 1 and minusB == 0) {
			if (temp == 1) {
				odejmij(A, B, wynik);
				minus = 1;
			}
			else {
				odejmij(B, A, wynik);
			}
		}
		else if (minusA == 0 and minusB == 1) {
			if (temp == 1) {
				odejmij(A, B, wynik);
			}
			else {
				odejmij(B, A, wynik);
				minus = 1;
			}
		}
	}

	stos_pop(head);
	stos_pop(head);

	Lista* wynik_odwr = nullptr;
	odwracanie(wynik, wynik_odwr);

	if (minus == 1) {
		minusik(wynik_odwr);
	}
	usun_zero(wynik_odwr);
	stos_push_kopia(head, wynik_odwr);

	lista_delete(wynik);
}

void delete_stos(Stos*& head) {
	if (head == nullptr) {
		return;
	}
	stos_pop(head);
	delete_stos(head);
}

int main() {
	char program[20000];
	char temp;
	cin >> program;

	Stos* stos_head = nullptr;

	int i = 0;

	while (program[i] != '\0') {
		if (program[i] == '\'') {
			stos_push(stos_head);
		}
		else if (program[i] == ',') {
			stos_pop(stos_head);
		}
		else if (program[i] == ':') {
			Lista* lista = lista_kopiuj(stos_head->lista);
			stos_push_kopia(stos_head, lista);
		}
		else if (program[i] == ';') {
			stos_zamiana_gorne_elementy(stos_head);
		}
		else if (program[i] == '@') {
			int index = zdejmij_liczbe(stos_head);
			stos_pop(stos_head);
			Stos* element = znajdz_element_stosu(stos_head, index);

			if (element != nullptr) {
				Lista* lista = lista_kopiuj(element->lista);
				stos_push_kopia(stos_head, lista);
			}
		}
		else if (program[i] == '&') {
			wypisz_stos(stos_head, 0);
		}
		else if (program[i] == '.') {
			cin >> temp;
			lista_push(stos_head->lista, temp);
		}
		else if (program[i] == '>') {
			cout << stos_head->lista->znak;
			stos_pop(stos_head);
		}
		else if (program[i] == '-') {
			minusik(stos_head->lista);
		}
		else if (program[i] == '^') {
			wartosc_bezwzgledna(stos_head->lista);
		}
		else if (program[i] == ']') {
			int temp = zdejmij_liczbe(stos_head);
			stos_pop(stos_head);
			stos_push(stos_head);
			lista_push(stos_head->lista, char(temp));
		}
		else if (program[i] == '[') {
			char temp = stos_head->lista->znak;
			stos_pop(stos_head);
			stos_push(stos_head);

			int liczba = int(temp);

			lista_push_liczba(stos_head->lista, liczba);
		}
		else if (program[i] == '$') {
			char znak = stos_head->lista->znak;
			lista_pop(stos_head->lista);
			stos_push(stos_head);
			lista_push(stos_head->lista, znak);
		}
		else if (program[i] == '#') {
			Lista* temp = lista_kopiuj(stos_head->lista);
			stos_pop(stos_head);

			polacz_listy(stos_head->lista, temp);
		}
		else if (program[i] == '<') {
			int temp = porownaj(stos_head->lista, stos_head->next->lista);
			stos_pop(stos_head);
			stos_pop(stos_head);
			stos_push(stos_head);

			if (temp == 1) {
				lista_push(stos_head->lista, '1');
			}
			else {
				lista_push(stos_head->lista, '0');
			}
		}
		else if (program[i] == '=') {
			int temp = porownaj(stos_head->lista, stos_head->next->lista);
			stos_pop(stos_head);
			stos_pop(stos_head);
			stos_push(stos_head);

			if (temp == 0) {
				lista_push(stos_head->lista, '1');
			}
			else {
				lista_push(stos_head->lista, '0');
			}
		}
		else if (program[i] == '!') {
			if ((stos_head->lista == nullptr) || (stos_head->lista->next == nullptr && stos_head->lista->znak == '0')) {
				stos_pop(stos_head);
				stos_push(stos_head);
				lista_push(stos_head->lista, '1');
			}
			else {
				stos_pop(stos_head);
				stos_push(stos_head);
				lista_push(stos_head->lista, '0');
			}
		}
		else if (program[i] == '~') {
			stos_push(stos_head);
			lista_push_liczba(stos_head->lista, i);
		}
		else if (program[i] == '?') {
			int T = zdejmij_liczbe(stos_head);

			stos_pop(stos_head);

			if (stos_head != nullptr && stos_head->lista != nullptr && (stos_head->lista->znak != '0' || stos_head->lista->next != nullptr)) {
				i = T - 1;
			}

			stos_pop(stos_head);
		}
		else if (program[i] == '+') {
			dodawanie(stos_head);
		}
		else {
			lista_push(stos_head->lista, program[i]);
		}

		i++;
	}

	delete_stos(stos_head);

	return 0;
}
