# Najszybsza trasa w terenie
Program w C++ oblicza minimalny czas dotarcia do celu na mapie wysokości. Stosuje algorytm Dijkstry z własnym kopcem minimum. Uwzględnia koszt podejść, czas oczekiwania na wyciąg i czas przejazdu.
## Uruchomienie
Otwórz aisd_wyciagi.sln w Visual Studio z narzędziami C++. W konsoli podaj wymiary mapy, współrzędne startu i celu oraz liczbę wyciągów. Dalej podaj dane wyciągów (początek, koniec, czas przejazdu i odstęp między kursami), a na końcu wysokości pól.
2 2 0 0 1 1 1
0 0 1 1 1 5
0 0
0 0
Wynik to 1 minuta. Wyciąg odjeżdża ze startu w chwili 0.
