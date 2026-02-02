#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>
#include <sstream>
#include <vector>
#include <cmath>
#include <queue>

using namespace std;
#define N 10

int m, maxkoren, maxcvor, mincvor;
const string basedir = "C:\\Users\\dimit\\OneDrive\\Desktop\\";

struct podaci {
    long long int sk;
    string ime, prezime, mejl;
};

struct kljucpod {
    long long int pk;
    podaci* dat;

    // operator< za poređenje kljucpod struktura po pk
    bool operator<(const kljucpod& other) const {
        return pk < other.pk;
    }
};

struct node {
    vector<kljucpod> info;
    vector<node*> potomci;
    node* otac;
    bool list;
    bool koren;
};

node* root = nullptr;

podaci* noviPod(const string& ime, const string& prezime, const string& mejl, long long int sk) {
    podaci* pod = new podaci();
    pod->ime = ime;
    pod->prezime = prezime;
    pod->mejl = mejl;
    pod->sk = sk;
    return pod;
}

node* novCvor(int m, bool koren_flag) {
    node* curr = new node();
    if (koren_flag == true && m > 3)
        curr->info.reserve(m);
    else
        curr->info.reserve(m - 1);
    curr->potomci.resize(m, nullptr);
    curr->otac = nullptr;
    curr->list = true;
    curr->koren = koren_flag; // ispravljeno postavljanje koren flag-a
    return curr;
}

// struktura za povratak iz pretrage kljuca
struct cetiripar {
    node* cvor;
    int pozicija;
    int a, b;
};

// pretraga kljuca u stablu
cetiripar pretragaKljuca(long long int k) {
    node* poc = root;
    int Ka = -1, Kb = -1;
    while (poc != nullptr) {
        for (int i = 0; i < poc->info.size(); i++) {
            if (poc->info[i].pk < k) Ka = i;
            if (poc->info[i].pk > k && Kb == -1) {
                Kb = i;
                break;
            }
            if (poc->info[i].pk == k) {
                return { poc, i, Ka, Kb };
            }
        }
        if (poc->list == true) {
            return { poc, -1, Ka, Kb };
        }
        int ind;
        if (Ka == -1) {
            ind = 0;
        }
        else if (Kb != -1) {
            ind = Kb;
        }
        else {
            ind = poc->info.size();
        }
        if (poc->potomci[ind] == nullptr) {
            return { poc, -1, Ka, Kb };
        }
        poc = poc->potomci[ind];
        Ka = -1;
        Kb = -1;
    }
    // ovo ne bi trebalo da se desi ako je stablo ok napravljeno
    return { nullptr, -1, Ka, Kb };
}


// funkcija za pretragu po primarnom kljucu
void pretragaPK() {
    long long int k;
    cout << "Unesite kljuc koji zelite naci u indeksu: ";
    cin >> k;
    cetiripar nov = pretragaKljuca(k);
    if (nov.pozicija != -1) {
        cout << "Kljuc je pronadjen!\nPodaci: " << nov.cvor->info[nov.pozicija].dat->ime << " "
            << nov.cvor->info[nov.pozicija].dat->prezime << " "
            << nov.cvor->info[nov.pozicija].dat->mejl << endl;
    }
    else {
        cout << "Kljuc nije pronadjen!" << endl;
    }
}

// ispis menija
int menu() {
    int a;
    do {
        cout << "Izaberite broj da biste nastavili:\n";
        cout << "1. Stvaranje indeksa" << endl;
        cout << "2. Unistavanje indeksa" << endl;
        cout << "3. Ispis indeksa" << endl;
        cout << "4. Dodavanje novog zapisa u tabelu" << endl;
        cout << "5. Brisanje zapisa iz tabele" << endl;
        cout << "6. Pretrazivanje jednog podatka po PK" << endl;
        cout << "7. Pretrazivanje podataka po imenu" << endl;
        cout << "8. Pretrazivanje k podataka" << endl;
        cout << "9. Zavrsi program" << endl;
        cin >> a;
    } while (a < 1 || a > 9);
    return a;
}

void prelamanje(node* nov_cvor) {
    cout << "ne";
}

void prelomiCvor(node* tr, kljucpod pod) {
    // napravimo dva nova cvora
    node* cvor1 = novCvor(m, false);
    node* cvor2 = novCvor(m, false);
    cvor1->otac = tr;
    cvor2->otac = tr;
    tr->list = false;

    // skupimo sve kljuceve i sort
    vector<kljucpod> niz = tr->info;
    niz.push_back(pod);
    sort(niz.begin(), niz.end());
    tr->info.clear();

    if (m == 3) {
        // poseban slucaj za m = 3
        cvor1->info.push_back(niz[0]);
        tr->info.push_back(niz[1]);
        cvor2->info.push_back(niz[2]);
    }
    else {
        // opsti slucaj za m izmedju 4 i 10
        int br = ceil((2 * m - 1) / 3.0) - 1;
        for (int i = 0; i < br; i++) {
            cvor1->info.push_back(niz[i]);
        }
        tr->info.push_back(niz[br]);
        for (int i = br + 1; i < niz.size(); i++) {
            cvor2->info.push_back(niz[i]);
        }
    }

    // povezujemo potomke
    tr->potomci[0] = cvor1;
    tr->potomci[1] = cvor2;
}

// funkcija za ubacivanje kljuca u stablo
void ubaciKljuc(kljucpod pod) {
    cetiripar nov = pretragaKljuca(pod.pk);
    if (nov.pozicija == -1) {
        if (nov.cvor == nullptr && root == nullptr) {
            // ubacujemo prvi pk u koren, formira se koren i ubacujemo odmah pk
            root = novCvor(m, true);
            root->info.push_back({ pod.pk, pod.dat });
        }
        else if (nov.cvor == root) {
            // specijalni slucaj kada je m = 3 i ima samo jedan ključ u korenu,
            // kao i opšti slucaj od 4 do 10 gde koren nije pun
            if ((m == 3 && nov.cvor->info.size() < 2) || (m > 3 && nov.cvor->info.size() < 2 * ceil((2 * m - 2) / 3.0))) {
                nov.cvor->info.push_back({ pod.pk, pod.dat });
                sort(nov.cvor->info.begin(), nov.cvor->info.end());
            }
            else {
                // koren je pun i onda moramo da prelomimo na 2 podstabla
                prelomiCvor(root, pod);
            }
        }
        else if (nov.cvor != nullptr) { // gledamo u list koji nije koren
            if (nov.cvor->info.size() < m - 1) { // normalno ubacivanje u list koji nema max elemenata
                nov.cvor->info.push_back({ pod.pk, pod.dat });
                sort(nov.cvor->info.begin(), nov.cvor->info.end());
            }
            else { // ako ima max elemenata, radimo prelivanje
                node* otac = nov.cvor->otac;
                int ind = -1;
                for (int i = 0; i < otac->potomci.size(); i++) {
                    if (otac->potomci[i] == nov.cvor) {
                        ind = i;
                        break;
                    }
                }
                if (ind == -1) {
                    cout << "Greska: Nije pronadjen indeks potomka." << endl;
                    return;
                }
                // prva situacija - skroz levi cvor
                if (ind == 0 && otac->potomci.size() > 1) {
                    if (otac->potomci[1] != nullptr) {
                        // ovde radim prelivanje u desnog brata
                        node* desnibrat = otac->potomci[ind + 1];
                        if (desnibrat->info.size() < m - 1) {
                            vector<kljucpod> prelivanje;
                            prelivanje.insert(prelivanje.end(), nov.cvor->info.begin(), nov.cvor->info.end());
                            prelivanje.push_back({ pod.pk, pod.dat });
                            prelivanje.push_back(otac->info[ind]);
                            prelivanje.insert(prelivanje.end(), desnibrat->info.begin(), desnibrat->info.end());
                            sort(prelivanje.begin(), prelivanje.end());
                            int mid = (prelivanje.size() - 1) / 2;
                            otac->info[ind] = prelivanje[mid];
                            nov.cvor->info.clear();
                            desnibrat->info.clear();
                            for (int i = 0; i < mid; i++) {
                                nov.cvor->info.push_back(prelivanje[i]);
                            }
                            for (int i = mid + 1; i < prelivanje.size(); i++) {
                                desnibrat->info.push_back(prelivanje[i]);
                            }
                        }
                        else {
                            prelamanje(nov.cvor);
                        }
                    }
                    else {
                        prelamanje(nov.cvor);
                    }
                }
                // druga situacija - skroz desni cvor
                else if (ind == otac->potomci.size() - 1) {
                    if (otac->potomci[otac->potomci.size() - 2] != nullptr) {
                        // ovde radim prelivanje u levog brata
                        node* levibrat = otac->potomci[ind - 1];
                        if (levibrat->info.size() < m - 1) {
                            vector<kljucpod> prelivanje;
                            prelivanje.insert(prelivanje.end(), levibrat->info.begin(), levibrat->info.end());
                            prelivanje.push_back(otac->info[ind - 1]);
                            prelivanje.insert(prelivanje.end(), nov.cvor->info.begin(), nov.cvor->info.end());
                            prelivanje.push_back({ pod.pk, pod.dat });
                            sort(prelivanje.begin(), prelivanje.end());
                            int mid = (prelivanje.size() - 1) / 2;
                            otac->info[ind - 1] = prelivanje[mid];
                            levibrat->info.clear();
                            nov.cvor->info.clear();
                            for (int i = 0; i < mid; i++) {
                                levibrat->info.push_back(prelivanje[i]);
                            }
                            for (int i = mid + 1; i < prelivanje.size(); i++) {
                                nov.cvor->info.push_back(prelivanje[i]);
                            }
                        }
                        else {
                            prelamanje(nov.cvor);
                        }
                    }
                    else {
                        prelamanje(nov.cvor);
                    }
                }
                // treca situacija - srednji cvorovi (izmedju skroz desnog i skroz levog)
                else if (ind < otac->potomci.size() - 1 && ind > 0) {
                    if (otac->potomci[ind + 1] != nullptr && otac->potomci[ind + 1]->info.size() < m - 1) { // prvo proverim desnog brata
                        // ako moze prelijem u njega
                        node* desnibrat = otac->potomci[ind + 1];
                        vector<kljucpod> prelivanje;
                        prelivanje.insert(prelivanje.end(), nov.cvor->info.begin(), nov.cvor->info.end());
                        prelivanje.push_back({ pod.pk, pod.dat });
                        prelivanje.push_back(otac->info[ind]);
                        prelivanje.insert(prelivanje.end(), desnibrat->info.begin(), desnibrat->info.end());
                        sort(prelivanje.begin(), prelivanje.end());
                        int mid = (prelivanje.size() - 1) / 2;
                        otac->info[ind] = prelivanje[mid];
                        nov.cvor->info.clear();
                        desnibrat->info.clear();
                        for (int i = 0; i < mid; i++) {
                            nov.cvor->info.push_back(prelivanje[i]);
                        }
                        for (int i = mid + 1; i < prelivanje.size(); i++) {
                            desnibrat->info.push_back(prelivanje[i]);
                        }
                    }
                    else if (otac->potomci[ind - 1] != nullptr && otac->potomci[ind - 1]->info.size() < m - 1) { // onda proverim levog brata
                        // ako moze prelijem u njega
                        node* levibrat = otac->potomci[ind - 1];
                        vector<kljucpod> prelivanje;
                        prelivanje.insert(prelivanje.end(), levibrat->info.begin(), levibrat->info.end());
                        prelivanje.push_back(otac->info[ind - 1]);
                        prelivanje.insert(prelivanje.end(), nov.cvor->info.begin(), nov.cvor->info.end());
                        prelivanje.push_back({ pod.pk, pod.dat });
                        sort(prelivanje.begin(), prelivanje.end());
                        int mid = (prelivanje.size() - 1) / 2;
                        otac->info[ind - 1] = prelivanje[mid];
                        levibrat->info.clear();
                        nov.cvor->info.clear();
                        for (int i = 0; i < mid; i++) {
                            levibrat->info.push_back(prelivanje[i]);
                        }
                        for (int i = mid + 1; i < prelivanje.size(); i++) {
                            nov.cvor->info.push_back(prelivanje[i]);
                        }
                    }
                    else { // na kraju moram prelamanje jer nece nista drugo
                        prelamanje(nov.cvor);
                    }
                }
                else {
                    prelamanje(nov.cvor);
                }
            }
        }
    }
    else {
        cout << "Kljuc vec postoji u stablu." << endl;
    }
}

// formiranje stabla iz niza kljuceva
node* formirajStablo(vector<kljucpod> niz) {
    for (int i = 0; i < niz.size(); i++) {
        ubaciKljuc(niz[i]);
    }
    return root;
}

// ucitavanje podataka iz fajla i formiranje stabla
node* formFajl(string fajl) {
    string fajl1 = basedir + fajl;
    ifstream file(fajl1);

    if (!file.is_open()) {
        cerr << "Fajl se ne moze otvoriti!" << endl;
        return nullptr;
    }

    vector<kljucpod> niz;
    string line;

    while (getline(file, line)) {
        istringstream ss(line);
        long long int pk, sk;
        string ime, prezime, mejl;
        char delim;

        ss >> pk >> delim;
        getline(ss, ime, '|');
        getline(ss, prezime, '|');
        getline(ss, mejl, '|');
        ss >> sk;

        podaci* pod = noviPod(ime, prezime, mejl, sk);
        niz.push_back({ pk, pod });
    }
    file.close();
    root = formirajStablo(niz);
    cout << "Uspesno kreirano stablo!\n";
    return root;
}

// stvaranje novog indeksa
node* novIndeks() {
    cout << "Dobrodosli. Unesite parametar m: ";
    cin >> m;
    while (m > 10 || m < 3) {
        cout << "m je van opsega! Unesite ponovo: ";
        cin >> m;
    }
    maxkoren = 2 * floor((2 * m - 2) / 3.0);
    mincvor = ceil((2 * m - 1) / 3.0);
    maxcvor = m - 1;
    system("pause");
    system("cls");
    cout << "Da li unosite sa standardnog ulaza ili iz datoteke?" << endl;
    cout << "1. Sa standardnog ulaza\n2. Iz datoteke\n";
    int izb;
    cin >> izb;
    cin.ignore();
    if (izb == 1) {
        string input;
        cout << "Unesite primarni kljuc, ime, prezime, mejl i strani kljuc (razdvojeno razmacima). Prazan unos za kraj:\n";
        vector<kljucpod> niz;
        while (true) {
            getline(cin, input);
            if (input.empty()) break;

            istringstream ss(input);
            long long int pk, sk;
            string ime, prezime, mejl;

            if (!(ss >> pk >> ime >> prezime >> mejl >> sk)) {
                cout << "Neispravan unos, pokusajte ponovo." << endl;
                continue;
            }

            podaci* pod = noviPod(ime, prezime, mejl, sk);
            niz.push_back({ pk, pod });
        }
        formirajStablo(niz);
    }
    else if (izb == 2) {
        string fajl;
        cout << "Unesite ime datoteke: ";
        cin >> fajl;
        formFajl(fajl);
    }
    return root;
}

// brisanje celog indeksa i oslobadjanje memorije
void obrisiIndeks() {
    // ako je vec prazan ne radi nista
    if (!root) return;

    queue<node*> q;
    q.push(root);

    // level-order obilazak i brisanje cvorova
    while (!q.empty()) {
        node* current = q.front();
        q.pop();

        // brisanje podataka u cvoru
        for (auto& kljuc : current->info) {
            delete kljuc.dat;
        }

        for (node* potomak : current->potomci) {
            if (potomak != nullptr) {
                q.push(potomak);
            }
        }
        // brisemo trenutan cvor
        delete current;
    }

    root = nullptr;
    cout << "Indeks je uspesno obrisan." << endl;
}

// dodavanje novog zapisa u stablo
node* novZapis() {
    if (!root) { // provera da li je indeks kreiran
        cout << "Indeks nije kreiran!" << endl;
        return nullptr;
    }
    long long int pk, sk;
    cout << "Unesite primarni kljuc: ";
    cin >> pk;
    cetiripar nov = pretragaKljuca(pk);
    if (nov.pozicija != -1) {
        cout << "Zapis sa tim kljucem vec postoji!" << endl;
        return nullptr;
    }
    // unos podataka koje posle samo ubacujem u stablo
    string ime, prezime, mejl;
    cout << "Unesite ime, prezime i mejl (razdvojeno razmakom): ";
    cin >> ime >> prezime >> mejl;
    cout << "Unesite strani kljuc: ";
    cin >> sk;

    podaci* pod = noviPod(ime, prezime, mejl, sk);
    kljucpod novpod = { pk, pod };
    ubaciKljuc(novpod);
    return root;
}

// pretraga po imenu
void pretragaIme() {
    if (root == nullptr) {
        cout << "Stablo je prazno." << endl;
        return;
    }
    cout << "Izabrali ste pretragu svih podataka po imenu. Unesite ime: ";
    string ime;
    cin >> ime;
    // pretraga po imenu level-orderom:
    queue<node*> cvorovi;
    cvorovi.push(root);
    while (!cvorovi.empty()) {
        node* current = cvorovi.front();
        cvorovi.pop();
        for (kljucpod kljuc : current->info) {
            if (kljuc.dat->ime == ime) {
                cout << kljuc.dat->ime << " " << kljuc.dat->prezime << " " << kljuc.dat->mejl << " " << kljuc.dat->sk << endl;
            }
        }
        for (node* potomak : current->potomci) {
            if (potomak != nullptr) {
                cvorovi.push(potomak);
            }
        }
    }
}

// pretraga k podataka po kljucu
void pretragaK() {
    if (root == nullptr) {
        cout << "Stablo je prazno." << endl;
        return;
    }
    int k;
    cout << "Unesite k: ";
    cin >> k;
    cout << "Unesite k kljuceva: ";
    vector<int> kljucevi;
    for (int i = 0; i < k; i++) {
        int kljuc;
        cin >> kljuc;
        kljucevi.push_back(kljuc);
    }
    for (int kljuc : kljucevi) {
        cetiripar nov = pretragaKljuca(kljuc);
        if (nov.pozicija != -1) {
            cout << "Kljuc " << kljuc << " je pronadjen! Podaci: " << nov.cvor->info[nov.pozicija].dat->ime << " "
                << nov.cvor->info[nov.pozicija].dat->prezime << " "
                << nov.cvor->info[nov.pozicija].dat->mejl << endl;
        }
        else {
            cout << "Kljuc nije pronadjen!" << endl;
        }
    }
}

// funkcija za izracunavanje visine stabla
int visina(node* root) {
    if (!root) return -1;

    int vis = -1;
    node* curr = root;

    while (curr != nullptr && !curr->list) {
        curr = curr->potomci[0];
        vis++;
    }
    return vis + 1;
}

// PREPISANO SA PREZENTACIJE I PREPRAVLJENO DA RADI ZA B* STABLA !!!
void ispisIndeksa(node* root) {
    if (!root) {
        cout << "Stablo je prazno." << endl;
        return;
    }

    int vis = visina(root);

    vector<vector<node*>> lvl(vis + 1);

    queue<pair<node*, int>> q;
    q.push({ root, 0 });

    while (!q.empty()) {
        node* curr = q.front().first;
        int nivo = q.front().second;
        q.pop();

        lvl[nivo].push_back(curr);

        for (node* dete : curr->potomci) {
            if (dete != nullptr) {
                q.push({ dete, nivo + 1 });
            }
        }
    }

    int maxNivo = 0;
    for (const auto& nivo : lvl) {
        int sirina = nivo.size();
        if (sirina > maxNivo) {
            maxNivo = sirina;
        }
    }

    for (int i = 0; i <= vis; i++) {
        const auto& nivo = lvl[i];
        int velNivo = nivo.size();

        int ukupRaz = (maxNivo - velNivo) * 4;
        int izmedjuCvorova = velNivo > 1 ? ukupRaz / (velNivo - 1) : 0;
        int pocRaz = ukupRaz / 2;

        cout << string(pocRaz, ' ');

        for (int j = 0; j < velNivo; j++) {
            node* curr = nivo[j];

            stringstream cvor;
            cvor << "[";
            for (size_t k = 0; k < curr->info.size(); k++) {
                cvor << curr->info[k].pk;
                if (k < curr->info.size() - 1) {
                    cvor << ", ";
                }
            }
            cvor << "]";

            cout << cvor.str();

            if (j < velNivo - 1) {
                cout << string(izmedjuCvorova, ' ');
            }
        }
        cout << endl << endl;
    }
}

node* brisanjePK() {
    if (!root) {
        cout << "Stablo je prazno." << endl;
        return nullptr;
    }
    long long int pk;
    cout << "Unesite primarni kljuc koji zelite obrisati: ";
    cin >> pk;
    cetiripar nov = pretragaKljuca(pk);
    if (nov.pozicija == -1) {
        cout << "Kljuc nije pronadjen!" << endl;
        return nullptr;
    }
    if (nov.cvor->info.size() < mincvor) {
        cout << "Ne moze da se brise !!\n";
    }
    if (nov.cvor->list == true) nov.cvor->info.erase(nov.cvor->info.begin() + nov.pozicija);
    return root;
}


// glavna funkcija gde biram sta radim
void swFunkcija(int n) {
    switch (n) {
    case 1:
        novIndeks();
        break;
    case 2:
        obrisiIndeks();
        break;
    case 3:
        ispisIndeksa(root);
        break;
    case 4:
        novZapis();
        break;
    case 5:
        brisanjePK();
        break;
    case 6:
        pretragaPK();
        break;
    case 7:
        pretragaIme();
        break;
    case 8:
        pretragaK();
        break;
    case 9:
        obrisiIndeks();
        cout << "Kraj programa.\n";
        break;
    }
}

int main() {
    cout << "Dobrodosli u tabelu CUSTOMER!" << endl;
    system("pause");
    system("cls");
    int n;
    do {
        n = menu();
        swFunkcija(n);
        system("pause");
        system("cls");
    } while (n != 9);
    return 0;
}