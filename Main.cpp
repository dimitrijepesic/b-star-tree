#include <iostream>
#include <fstream>
#include <algorithm>
#include <string>
#include <sstream>
#include <cmath>
#include <queue>
#include <stack>

using namespace std;
// random vrednost za max size statickih nizova u cvoru
#define MAX_SIZE 19

int m, maxkoren, maxcvor, mincvor;
const string basedir = "C:\\Users\\dimit\\OneDrive\\Desktop\\";

// --------------------------------------------- STRUKTURE I FUNKCIJE ZA INICIJALIZACIJU STRUKTURA ------------------------------------------------------------------------------------------

struct podaci {
    long long int sk;
    string ime, prezime, mejl;
};

// kljucpod mi sluzi da imam negde grupisano pk i sve ostale podatke (ime, prezime, mejl i sk)
struct kljucpod {
    long long int pk;
    podaci* dat;

    // operator < za poredjenje kljucpod struktura po pk
    bool operator<(const kljucpod& other) const {
        return pk < other.pk;
    }
};

// struktura cvora mi ima nizove za kljuceve i potomke, kao i ostale atribute da mi pomognu pri daljem radu
struct node {
    kljucpod info[MAX_SIZE];
    node* potomci[MAX_SIZE];
    int brKljuc;
    node* otac;
    bool list;
    bool koren;
};

node* root = nullptr;

// funkcija za inicijalizovanje nove instance podataka
podaci* noviPod(const string& ime, const string& prezime, const string& mejl, long long int sk) {
    podaci* pod = new podaci();
    pod->ime = ime;
    pod->prezime = prezime;
    pod->mejl = mejl;
    pod->sk = sk;
    return pod;
}

// ovo je inicijalizatorska funkcija za cvorove stabla, gde im prosledjujem bool da li su koren
node* novCvor(int m, bool korenn) {
    node* curr = new node();
    for (int i = 0; i < MAX_SIZE; i++) {
        curr->potomci[i] = nullptr;
    }
    curr->brKljuc = 0;
    curr->otac = nullptr;
    curr->list = true;
    curr->koren = korenn;
    return curr;
}

// struktura za povratak iz pretrage kljuca
struct par {
    node* cvor;
    int pozicija;
};

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- FUNKCIJE PRETRAGE PO STABLU ------------------------------------------------------------------------------------------

// pretraga kljuca u stablu
par pretragaKljuca(long long int k) {
    node* poc = root;
    while (poc != nullptr) {
        // prvo sekvencijalno prodjem kroz niz kljuceva da trazim poklapanje
        for (int i = 0; i < poc->brKljuc; i++) {
            if (poc->info[i].pk == k) {
                return { poc, i };
            }
        }
        // ako nisam nasao kljuc a u listu sam, nemam gde dalje
        if (poc->list == true) {
            return { poc, -1 };
        }
        // nalazim u kom se dalje potomku nalazim
        int ind = 0;
        while (ind < poc->brKljuc && poc->info[ind].pk < k) {
            ind++;
        }
        poc = poc->potomci[ind];
    }
    return { nullptr, -1 };
}

// funkcija za pretragu po primarnom kljucu
void pretragaPK() {
    long long int k;
    cout << "Unesite kljuc koji zelite naci u indeksu: ";
    cin >> k;
    par nov = pretragaKljuca(k);
    if (nov.pozicija != -1) {
        cout << "Kljuc je pronadjen!\nPodaci: " << nov.cvor->info[nov.pozicija].dat->ime << " "
            << nov.cvor->info[nov.pozicija].dat->prezime << " "
            << nov.cvor->info[nov.pozicija].dat->mejl << endl;
    }
    else {
        cout << "Kljuc nije pronadjen!" << endl;
    }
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
    // pretraga po imenu level-order obilaskom:
    queue<node*> cvorovi;
    cvorovi.push(root);
    while (!cvorovi.empty()) {
        node* current = cvorovi.front();
        cvorovi.pop();
        for (int i = 0; i < current->brKljuc; i++) {
            if (current->info[i].dat->ime == ime) {
                cout << current->info[i].dat->ime << " " << current->info[i].dat->prezime << " " << current->info[i].dat->mejl << " " << current->info[i].dat->sk << endl;
            }
        }
        for (int i = 0; i < MAX_SIZE; i++) {
            if (current->potomci[i] != nullptr) {
                cvorovi.push(current->potomci[i]);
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
    long long int kljuc;
    for (int i = 0; i < k; i++) {
        cin >> kljuc;
        par nov = pretragaKljuca(kljuc);
        if (nov.pozicija != -1) {
            cout << "Kljuc " << kljuc << " je pronadjen! Podaci: " << nov.cvor->info[nov.pozicija].dat->ime << " "
                << nov.cvor->info[nov.pozicija].dat->prezime << " "
                << nov.cvor->info[nov.pozicija].dat->mejl << endl;
        }
        else {
            cout << "Kljuc " << kljuc << " nije pronadjen!" << endl;
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- FUNKCIJE ZA UBACIVANJE CVORA I KLJUCA ------------------------------------------------------------------------------------------

// ova funkcija samo ubacuje cvor u potomke
void ubaciCvor(node* potomci[], int index, node* cvor) {
    if (index < 0 || index >= MAX_SIZE) {
        cerr << "Indeks van opsega!" << endl;
        return;
    }

    for (int i = MAX_SIZE - 1; i > index; i--) potomci[i] = potomci[i - 1];

    potomci[index] = cvor;
}

// ovo ubacuje kljuc u neki cvor po sortiranom poretku, ne proverava se jos nista
void ubaciKlj(node* cvor, kljucpod pod) {
    int i = cvor->brKljuc - 1;
    while (i >= 0 && cvor->info[i].pk > pod.pk) {
        cvor->info[i + 1] = cvor->info[i];
        i--;
    }
    cvor->info[i + 1] = pod;
    cvor->brKljuc++;
    cout << "Kljuc " << pod.pk << " uspesno ubacen!" << endl;
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- FUNKCIJE ZA PRELAMANJE I PRELIVANJE CVOROVA - UBACIVANJE ------------------------------------------------------------------------------------------

// funkcija koja specificno prelama samo koren kada se isti napuni
void prelomiKoren(node* trenutni, kljucpod noviKljuc) {

    // stavljam sve potomke u vektor, ako ih ima
    vector<node*> deca;
    int stariBrojDeca = 0;
    if (!trenutni->list) {
        stariBrojDeca = trenutni->brKljuc + 1;
        for (int j = 0; j < stariBrojDeca; j++) {
            if (trenutni->potomci[j] != nullptr)
                deca.push_back(trenutni->potomci[j]);
        }
    }

    // pravim dva cvora koja ce da budu sinovi korena nakon preloma
    node* cvor1 = novCvor(m, false);
    node* cvor2 = novCvor(m, false);
    cvor1->otac = trenutni;
    cvor2->otac = trenutni;

    // e sad obzirom da koren ima decu nije vise list
    trenutni->list = false;

    // ubacujem sve kljuceve u vektor i sortiram isti
    vector<kljucpod> keys;
    for (int i = 0; i < trenutni->brKljuc; ++i) {
        keys.push_back(trenutni->info[i]);
    }
    sort(keys.begin(), keys.end());

    int ukupnoKljuc = keys.size();

    // "praznim" koren tako sto ga punim praznim strukturama i nullpointerima
    fill(trenutni->info, trenutni->info + MAX_SIZE, kljucpod());
    fill(trenutni->potomci, trenutni->potomci + MAX_SIZE, nullptr);

    trenutni->brKljuc = 0;

    if (m == 3) {
        // u slucaju da je m 3 samo manuelno guram 3 kljuca gde im je mesto
        cvor1->info[0] = keys[0];
        cvor1->brKljuc = 1;

        trenutni->info[0] = keys[1];
        trenutni->brKljuc = 1;

        cvor2->info[0] = keys[2];
        cvor2->brKljuc = 1;
    }
    else {
        // u slucaju da je m vece od 3, po formuli racunam koliko gde ide
        int br = (int)ceil((2 * m - 1) / 3.0) - 1;
        for (int j = 0; j < br; j++) {
            cvor1->info[j] = keys[j];
            cvor1->brKljuc++;
        }
        trenutni->info[0] = keys[br];
        trenutni->brKljuc = 1;
        for (int j = br + 1; j < ukupnoKljuc; j++) {
            cvor2->info[j - (br + 1)] = keys[j];
            cvor2->brKljuc++;
        }
    }

    // ako onaj deca vektor nije prazan onda pola dece ide levom pola dece ide desnom cvoru
    if (!trenutni->list && deca.size() > 0) {
        // ne smem da zaboravim i da decu stavim da nisu vise listovi
        cvor1->list = false;
        cvor2->list = false;
        int n = deca.size();
        int leftCount = n / 2;
        for (int j = 0; j < leftCount; j++) {
            cvor1->potomci[j] = deca[j];
            if (deca[j]) deca[j]->otac = cvor1;
        }
        for (int j = leftCount; j < n; j++) {
            cvor2->potomci[j - leftCount] = deca[j];
            if (deca[j]) deca[j]->otac = cvor2;
        }
    }

    // na kraju updatujem i decu korena, ima 2 sina to su cvor1 i cvor2
    trenutni->potomci[0] = cvor1;
    trenutni->potomci[1] = cvor2;
}

void prelamanje2u3(node* levi, node* desni, kljucpod roditeljskiKlj) {
    
    // vektor za sve kljuceve
    vector<kljucpod> sviKlj;
    
    // izvlacimo kljuceve iz sva tri cvora i ubacujemo u vektor
    for (int i = 0; i < levi->brKljuc; i++) {
        sviKlj.push_back(levi->info[i]);
    }
    sviKlj.push_back(roditeljskiKlj);
    for (int i = 0; i < desni->brKljuc; i++) {
        sviKlj.push_back(desni->info[i]);
    }

    // isto tako sve potomke levog i desnog cvora cuvamo u vektoru
    vector<node*> deca;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (levi->potomci[i] != nullptr) {
            deca.push_back(levi->potomci[i]);
        }
    }
    for (int i = 0; i < MAX_SIZE; i++) {
        if (desni->potomci[i] != nullptr) {
            deca.push_back(desni->potomci[i]);
        }
    }

    // sortiramo kljuceve pomocu operatora koji smo definisali u okviru kljucpod
    sort(sviKlj.begin(), sviKlj.end());
    
    int brojac = sviKlj.size();

    // po formuli sad racunam koliko svaki cvor treba da ima kljuceva
    int L1 = (int)floor((2 * m - 2) / 3.0);
    int L2 = (int)floor((2 * m - 1) / 3.0);
    int L3 = (int)floor((2 * m) / 3.0);
    int ocekivani = L1 + L2 + L3 + 2;
    if (brojac != ocekivani) {
        cout << "upozorenje: broj spojenih kljuceva (" << brojac
            << ") ne odgovara ocekivanom (" << ocekivani << ")." << endl;
    }

    // resetujem levi i desni cvor jer cu ih i dalje koristiti
    fill(levi->potomci, levi->potomci + MAX_SIZE, nullptr);
    fill(levi->info, levi->info + MAX_SIZE, kljucpod());
    fill(desni->potomci, desni->potomci + MAX_SIZE, nullptr);
    fill(desni->info, desni->info + MAX_SIZE, kljucpod());

	// pravim treci cvor koji ce biti srednji cvor
    node* srednji = novCvor(m, levi->list);
    srednji->otac = levi->otac;
    srednji->brKljuc = 0;

    // levi dobija L1 kljuceva
    levi->brKljuc = 0;
    for (int i = 0; i < L1; i++) {
        levi->info[i] = sviKlj[i];
        levi->brKljuc++;
    }
    kljucpod sep1 = sviKlj[L1];

    // srednji dobija L2
    int j = 0;
    for (int i = L1 + 1; i < L1 + 1 + L2; i++) {
        srednji->info[j] = sviKlj[i];
        j++;
        srednji->brKljuc++;
    }
    kljucpod sep2 = sviKlj[L1 + L2 + 1];

    // desni dobija ostale
    desni->brKljuc = 0;
    j = 0;
    for (int i = L1 + L2 + 2; i < brojac; i++) {
        desni->info[j] = sviKlj[i];
        j++;
        desni->brKljuc++;
    }

	// takodje moramo i da preraspodelimo potomke za levi, srednji i desni cvor
    if (!deca.empty()) {
        // levi cvor treba da ima jednog potomka vise nego sto ima kljuceva, znaci L1+1
        levi->list = false; // moramo da updatujemo status lista za levi cvor ako smo mu dali decu
        int brLevi = L1 + 1;
        for (int i = 0; i < brLevi; i++) {
            levi->potomci[i] = deca[i];
            if (levi->potomci[i] != nullptr) {
                levi->potomci[i]->otac = levi;
            }
        }

        // srednji cvor, analogno, ima L2+1 potomaka
        srednji->list = false; // takodje ni on vise nije list
        int brSrednji = L2 + 1;
        for (int i = 0; i < brSrednji; i++) {
            srednji->potomci[i] = deca[i + L1 + 1];
            if (srednji->potomci[i] != nullptr) {
                srednji->potomci[i]->otac = srednji;
            }
        }


        // desni cvor, analogno, ima L3+1 potomaka
        desni->list = false; // takodje ni on vise nije list
        int brDesni = L3 + 1;
        for (int i = 0; i < brDesni; i++) {
            desni->potomci[i] = deca[i + L1 + L2 + 2];
            if (desni->potomci[i] != nullptr) {
                desni->potomci[i]->otac = desni;
            }
        }
    }

    // sad nam je ostalo da azuriramo roditelja
    node* roditelj = levi->otac;
    if (roditelj != nullptr) {
        int ind = -1;
        for (int i = 0; i < MAX_SIZE; i++) {
            if (roditelj->potomci[i] == levi) {
                ind = i;
                break;
            }
        }
        if (ind != -1) {
            // treba prvenstveno napraviti mesta za 2 nova separatora i za novog potomka
            for (int i = ind; i < roditelj->brKljuc - 1; i++) {
                roditelj->info[i] = roditelj->info[i + 1];
            }
            roditelj->brKljuc--;
            for (int i = roditelj->brKljuc + 1; i > ind + 2; i--) {
                roditelj->potomci[i] = roditelj->potomci[i - 1];
            }

			// sad kad smo napravili mesta, ubacujemo nove sep. kljuceve i potomke
            roditelj->potomci[ind] = levi;
            roditelj->potomci[ind + 1] = srednji;
            roditelj->potomci[ind + 2] = desni;

            ubaciKlj(roditelj, sep1);
            ubaciKlj(roditelj, sep2);
        }
    }
}

// prelivanje jednog kljuca preko roditelja u levi
void prelivanjeLevo(node* cvor, node* levi, node* roditelj, int indeks) {
    // dodajemo separator iz roditelja (na indeks-1) na kraj levog brata
    levi->info[levi->brKljuc] = roditelj->info[indeks - 1];
    levi->brKljuc++;
    levi->potomci[levi->brKljuc] = cvor->potomci[0];
    if (levi->potomci[levi->brKljuc] != nullptr) {
        levi->potomci[levi->brKljuc]->otac = levi;
    }
    // prvi kljuc iz cvor-a postaje novi separator
    kljucpod novi_sep = cvor->info[0];

    // shiftujemo ključeve i potomke u cvoru ulevo
    for (int i = 0; i < cvor->brKljuc - 1; i++) {
        cvor->info[i] = cvor->info[i + 1];
    }
    for (int i = 0; i < cvor->brKljuc; i++) {
        cvor->potomci[i] = cvor->potomci[i + 1];
    }
    cvor->info[cvor->brKljuc - 1] = kljucpod();
    cvor->potomci[cvor->brKljuc] = nullptr;
    cvor->brKljuc--;

    roditelj->info[indeks - 1] = novi_sep;
    cout << "prelivanje levo" << endl;

    // ovde dodatno gledam da updatujem atribut da li je neki od ovih cvorova list za svaki slucaj
    if (levi->potomci[0] != nullptr) levi->list = false;
    if (cvor->potomci[0] != nullptr) cvor->list = false;
    if (roditelj->potomci[0] != nullptr) roditelj->list = false;
}

// prelivanje jednog kljuca preko roditelja u desni
void prelivanjeDesno(node* cvor, node* desni, node* roditelj, int indeks) {
    // pomeramo ključeve u desnom bratu udesno da napravimo prostor
    for (int i = desni->brKljuc; i > 0; i--) {
        desni->info[i] = desni->info[i - 1];
    }
    for (int i = desni->brKljuc + 1; i > 0; i--) {
        desni->potomci[i] = desni->potomci[i - 1];
    }
    // roditeljski separator (na indeks) se prebacuje kao prvi ključ u desnom bratu
    desni->info[0] = roditelj->info[indeks];
    desni->potomci[0] = cvor->potomci[cvor->brKljuc - 1];
    if (desni->potomci[0] != nullptr) {
        desni->potomci[0]->otac = desni;
    }
    desni->brKljuc++;
    // zadnji kljuc iz cvor-a postaje novi separator
    kljucpod novi_sep = cvor->info[cvor->brKljuc - 1];

    cvor->info[cvor->brKljuc - 1] = kljucpod();
    cvor->potomci[cvor->brKljuc] = nullptr;
    cvor->brKljuc--;

    roditelj->info[indeks] = novi_sep;
    cout << "prelivanje desno" << endl;

    // ovde dodatno gledam da updatujem atribut da li je neki od ovih cvorova list za svaki slucaj
    if (desni->potomci[0] != nullptr) desni->list = false;
    if (cvor->potomci[0] != nullptr) cvor->list = false;
    if (roditelj->potomci[0] != nullptr) roditelj->list = false;
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- UBACIVANJE GLAVNO ------------------------------------------------------------------------------------------

// najbitnija funkcija za ubacivanje, proverava da li je cvor validan kroz nekoliko kriterijuma
void validatujCvor(node* cvor) {

    int br = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (cvor->info[i].pk != 0) br++;
    }
    cvor->brKljuc = br;

    // kriterijum maksimalnog broja kljuceva
    // dozvoljeni maksimalan broj kljuceva je (m - 1)
    if (cvor->koren==true) {
        if (m == 3 && cvor->brKljuc <= 2) return;
        else if (m>3 && cvor->brKljuc <= m) return;
    }
    else {
        if (cvor->brKljuc <= m - 1) return;
    }

    // ako je cvor koren, uradi split korena
    if (cvor == root) {
        prelomiKoren(root, cvor->info[m - 1]); 
        return;
    }

    // pronalazimo roditelja i poziciju cvor-a u roditeljovom nizu potomaka
    node* roditelj = cvor->otac;
    int indeks = -1;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (roditelj->potomci[i] == cvor) {
            indeks = i;
            break;
        }
    }

    // pokusavamo prelivanje levo
    if (indeks > 0 && roditelj->potomci[indeks - 1]->brKljuc < m - 1) {
        prelivanjeLevo(cvor, roditelj->potomci[indeks - 1], roditelj, indeks);
    }
    // inace pokusavamo prelivanje desno
    else if (indeks < MAX_SIZE - 1 && roditelj->potomci[indeks + 1] != nullptr &&
        roditelj->potomci[indeks + 1]->brKljuc < m - 1) {
        prelivanjeDesno(cvor, roditelj->potomci[indeks + 1], roditelj, indeks);
    }
    else {
        // ako ne mozemo da prelijemo ni levo ni desno, pozivamo prelamanje2u3
        if (indeks > 0)
            prelamanje2u3(roditelj->potomci[indeks - 1], cvor, roditelj->info[indeks - 1]);
        else if (indeks < MAX_SIZE - 1 && roditelj->potomci[indeks + 1] != nullptr)
            prelamanje2u3(cvor, roditelj->potomci[indeks + 1], roditelj->info[indeks]);
    }
}

void ubaci(kljucpod pod) {
    par rezultat = pretragaKljuca(pod.pk);
    if (rezultat.pozicija != -1) {
        cout << "kljuc vec postoji u stablu." << endl;
        return;
    }

	// ako smo dobili nullptr posle pretrage, to znaci nemamo ni root pa ga pravimo i postavljamo ga kao koren
    if (rezultat.cvor == nullptr) {
        root = novCvor(m, true); // true stavljamo da se zna da je root
        rezultat.cvor = root;
    }

    // sad stavljam u pronadjeni cvor svoj kljuc, ova funkcija samo gurne kljuc u niz
    ubaciKlj(rezultat.cvor, pod);

    // zatim validiraj cvor, a ako dodje do prelamanja, iterativno validiraj roditelje
    node* trenutni = rezultat.cvor;
    while (trenutni != nullptr) {
        validatujCvor(trenutni);
        trenutni = trenutni->otac;
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- FUNKCIJE ZA SAZIMANJE I SPAJANJE CVOROVA - BRISANJE ------------------------------------------------------------------------------------------

void spajanje2u1(node* levi, node* desni, node* roditelj, int separatorIdx) {
    
    // pravim vektor gde pokupljam sve kljuceve
    vector<kljucpod> sviKlj;

    // skupljam iz levog, desnog i kljuc koji ih odvaja iz roditelja
    for (int i = 0; i < levi->brKljuc; i++) {
        sviKlj.push_back(levi->info[i]);
    }
    sviKlj.push_back(roditelj->info[separatorIdx]);
    for (int i = 0; i < desni->brKljuc; i++) {
        sviKlj.push_back(desni->info[i]);
    }

    // ako imam slucajno i potomke, i njih pokupim
    vector<node*> deca;
    if (!levi->list) {
        for (int i = 0; i <= levi->brKljuc; i++) {
            if (levi->potomci[i]) deca.push_back(levi->potomci[i]);
        }
        for (int i = 0; i <= desni->brKljuc; i++) {
            if (desni->potomci[i]) deca.push_back(desni->potomci[i]);
        }
    }

    // resetujem levi cvor
    fill(levi->info, levi->info + MAX_SIZE, kljucpod());
    fill(levi->potomci, levi->potomci + MAX_SIZE, nullptr);

    // sve kljuceve stavljam u levi
    levi->brKljuc = 0;
    for (kljucpod kljuc : sviKlj) {
        levi->info[levi->brKljuc] = kljuc;
        levi->brKljuc++;
    }

    // ako imam neke potomke, svi idu u levi
    if (!deca.empty()) {
        for (int i = 0; i < deca.size(); i++) {
            levi->potomci[i] = deca[i];
            if (deca[i]) deca[i]->otac = levi;
        }
    }

    // brisem sep. kljuc iz roditelja
    for (int i = separatorIdx; i < roditelj->brKljuc - 1; i++) {
        roditelj->info[i] = roditelj->info[i + 1];
    }
    roditelj->info[roditelj->brKljuc - 1] = kljucpod();
    roditelj->brKljuc--;

    // nemam vise ni pokazivac na desnog sina
    int desniIdx = separatorIdx + 1;
    for (int i = desniIdx; i < MAX_SIZE - 1; i++) {
        roditelj->potomci[i] = roditelj->potomci[i + 1];
    }
    roditelj->potomci[MAX_SIZE - 1] = nullptr;

    if (root == roditelj) {
        if (roditelj->brKljuc == 0) {
            root = roditelj->potomci[0];
            roditelj->koren = false;
            roditelj->potomci[0]->koren = true;
            roditelj->potomci[0]->otac = nullptr;
			roditelj->potomci[0] = nullptr; 
            delete roditelj;
            return;
        }
    }

    // konacno, brisem desni cvor
    delete desni;

}

void sazimanje3u2(node* levi, node* srednji, node* desni, node* roditelj, int indeksLevi, int indeksSrednji) {
    
    // pravim vektor gde pokupljam sve kljuceve
    vector<kljucpod> sviKlj;

    // skupljam iz levog, srednjeg, desnog i kljuceve koji ih odvajaju iz roditelja
    for (int i = 0; i < levi->brKljuc; i++) {
        sviKlj.push_back(levi->info[i]);
    }
    sviKlj.push_back(roditelj->info[indeksLevi]);
    for (int i = 0; i < srednji->brKljuc; i++) {
        sviKlj.push_back(srednji->info[i]);
    }
    sviKlj.push_back(roditelj->info[indeksSrednji]);
    for (int i = 0; i < desni->brKljuc; i++) {
        sviKlj.push_back(desni->info[i]);
    }

    // ako imam neke potomke, i to pokupim
    vector<node*> deca;
    if (!levi->list) {
        for (int i = 0; i <= levi->brKljuc; i++) {
            if (levi->potomci[i] != nullptr) {
                deca.push_back(levi->potomci[i]);
            }
        }
        for (int i = 0; i <= srednji->brKljuc; i++) {
            if (srednji->potomci[i] != nullptr) {
                deca.push_back(srednji->potomci[i]);
            }
        }
        for (int i = 0; i <= desni->brKljuc; i++) {
            if (desni->potomci[i] != nullptr) {
                deca.push_back(desni->potomci[i]);
            }
        }
    }

    // sortiram opet iako treba da su po definiciji stabla uredjeni vec
    sort(sviKlj.begin(), sviKlj.end());
    int brKlj = sviKlj.size();

    // za broj kljuceva po stablu uzimam pola-pola
    int broj = (brKlj - 1) / 2;  // -1 jer jedan ide kao separator

	// resetujem levi i srednji cvor
    fill(levi->info, levi->info + MAX_SIZE, kljucpod());
    fill(levi->potomci, levi->potomci + MAX_SIZE, nullptr);
    fill(srednji->info, srednji->info + MAX_SIZE, kljucpod());
    fill(srednji->potomci, srednji->potomci + MAX_SIZE, nullptr);

    // ubacujem prvu polovinu u levi
    levi->brKljuc = 0;
    for (int i = 0; i < broj; i++) {
        levi->info[i] = sviKlj[i];
        levi->brKljuc++;
    }

    // ovaj ide gore u roditelja
    kljucpod noviSep = sviKlj[broj];

    // ostatak ide u srednji
    srednji->brKljuc = 0;
    for (int i = broj + 1; i < brKlj; i++) {
        srednji->info[srednji->brKljuc] = sviKlj[i];
        srednji->brKljuc++;
    }

	// preraspodeljujem potomke ako ih ima
    if (!deca.empty()) {

        // 
        levi->list = false;
        srednji->list = false;

        for (int i = 0; i <= broj && i < deca.size(); i++) {
            levi->potomci[i] = deca[i];
            if (deca[i] != nullptr) {
                deca[i]->otac = levi;
            }
        }
        int j = 0;
        for (int i = broj + 1; i < deca.size(); i++) {
            srednji->potomci[j] = deca[i];
            if (deca[i] != nullptr) {
                deca[i]->otac = srednji;
            }
            j++;
        }
    }

    // azuriramo oca tako sto mu uklanjamo dva separatora i dodajemo nov
    // uklanjamo separator sa indeksSrednji
    for (int i = indeksSrednji; i < roditelj->brKljuc - 1; i++) {
        roditelj->info[i] = roditelj->info[i + 1];
    }
    roditelj->info[roditelj->brKljuc - 1] = kljucpod();
    roditelj->brKljuc--;

    // postavljamo novi separator na mesto prvog
    roditelj->info[indeksLevi] = noviSep;

    // brisemo desni cvor iz potomaka
    int desniIndeks = -1;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (roditelj->potomci[i] == desni) {
            desniIndeks = i;
            break;
        }
    }

	// u nizu potomaka pomeramo sve desno od desnog cvora ulevo
    if (desniIndeks != -1) {
        for (int i = desniIndeks; i < MAX_SIZE - 1; i++) {
            roditelj->potomci[i] = roditelj->potomci[i + 1];
        }
        roditelj->potomci[MAX_SIZE - 1] = nullptr;
    }

    // Oslobađamo memoriju samog desnog čvora
    delete desni;
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- BRISANJE GLAVNO ------------------------------------------------------------------------------------------

// funkcija koja nadje najlevlji list
node* nadjiNajlevljiList(node* cvor) {
    if (!cvor) return nullptr;

    while (cvor->potomci[0] != nullptr) {
        cvor = cvor->potomci[0];
    }
    return cvor;
}

// validacija cvora pri brisanju, koristi se u while petlji kad se iterira do korena
void validatujCvorBrisanje(node* cvor) {

	if (cvor == nullptr) return;

    int br = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (cvor->info[i].pk != 0) br++;
    }
    cvor->brKljuc = br;

    // minimalan broj ključeva je ceil(2(m - 1)/3) - 1
    int minKeys = (int)ceil((2.0 * m - 1) / 3.0) - 1;
    if (cvor->brKljuc >= minKeys) return;

    // pronalazimo roditelja i poziciju cvor-a u roditeljovom nizu potomaka
    node* roditelj = cvor->otac;
    int indeks = -1;
    for (int i = 0; i < MAX_SIZE; i++) {
        if (roditelj->potomci[i] == cvor) {
            indeks = i;
            break;
        }
    }

    // prelivanje iz prvog levog brata
    if (indeks > 0
        && roditelj->potomci[indeks - 1]
        && roditelj->potomci[indeks - 1]->brKljuc > minKeys)
    {
        prelivanjeDesno(
            roditelj->potomci[indeks - 1],
            cvor,
            roditelj,
            indeks-1
        );
        return;
    }
    // prelivanje iz prvog desnog brata
    else if (indeks < MAX_SIZE - 1
        && roditelj->potomci[indeks + 1]
        && roditelj->potomci[indeks + 1]->brKljuc > minKeys)
    {
        prelivanjeLevo(
            roditelj->potomci[indeks + 1],
            cvor,
            roditelj,
            indeks
        );
        return;
    }
    // prelivanje iz drugog levog brata
    else if (indeks > 1
        && roditelj->potomci[indeks - 2]
        && roditelj->potomci[indeks - 2]->brKljuc > minKeys)
    {
        // prvo iz drugog levog u prvog levog
        prelivanjeDesno(
            roditelj->potomci[indeks - 2],
            roditelj->potomci[indeks - 1],
            roditelj,
            indeks - 2
        );
        // zatim iz prvog levog u nadjeni cvor
        prelivanjeDesno(
            roditelj->potomci[indeks - 1],
            cvor,
            roditelj,
            indeks - 1
        );
        return;
    }
    // prelivanje iz drugog desnog brata
    else if (indeks < MAX_SIZE - 2
        && roditelj->potomci[indeks + 2]
        && roditelj->potomci[indeks + 2]->brKljuc > minKeys)
    {
        // prvo iz drugog desnog u prvog desnog
        prelivanjeLevo(
            roditelj->potomci[indeks + 2],
            roditelj->potomci[indeks + 1],
            roditelj,
            indeks + 1
        );
        // zatim iz prvog desnog u nadjeni cvor
        prelivanjeLevo(
            roditelj->potomci[indeks + 1],
            cvor,
            roditelj,
            indeks
        );
        return;
    }

    bool izvrseno3u2 = false;
    int n = roditelj->brKljuc + 1;  // broj potencijalnih potomaka

    bool levi = (indeks > 0) && roditelj->potomci[indeks - 1];
    bool desni = (indeks + 1 < n) && roditelj->potomci[indeks + 1];

    if (levi && desni) {
        // ima levog i desnog brata
        sazimanje3u2(
            roditelj->potomci[indeks - 1],  // levi brat
            cvor,                           // trenutni
            roditelj->potomci[indeks + 1],  // desni brat
            roditelj,
            indeks - 1,                     // separator levi
            indeks                          // separator desni
        );
        izvrseno3u2 = true;
    }
    else if (!levi) {
        // nema levog brata, znaci gledamo dva desna
        if (indeks + 2 < n && roditelj->potomci[indeks + 2]) {
            sazimanje3u2(
                cvor,                          // trenutni
                roditelj->potomci[indeks + 1],// prvi desni brat
                roditelj->potomci[indeks + 2],// drugi desni brat
                roditelj,
                indeks,                        // separator tren prvi
                indeks + 1                     // separator prvi drugi
            );
            izvrseno3u2 = true;
        }
    }
    else if (!desni){
        // nema desni, znaci gledamo dva leva
        if (indeks - 2 >= 0 && roditelj->potomci[indeks - 2]) {
            sazimanje3u2(
                roditelj->potomci[indeks - 2],// drugi levi brat
                roditelj->potomci[indeks - 1],// prvi levi brat
                cvor,                         // trenutni
                roditelj,
                indeks - 2,                   // separator drugi prvi
                indeks - 1                    // separator prvi tren
            );
            izvrseno3u2 = true;
        }
    }

    // ako nema 3 potomka radi se klasicno B spajanje 2 u 1
    if (!izvrseno3u2) {
        if (indeks > 0 && roditelj->potomci[indeks - 1]) {
            // spajanje sa levim bratom
            spajanje2u1(
                roditelj->potomci[indeks - 1], 
                cvor, 
                roditelj, 
                indeks - 1
            );
        }
        else if (indeks < MAX_SIZE - 1 && roditelj->potomci[indeks + 1]) {
            // spajanje sa desnim bratom
            spajanje2u1(
                cvor,
                roditelj->potomci[indeks + 1],
                roditelj,
                indeks
            );
        }
        else {
            cout << "Upozorenje: Nije moguce izvrsiti ni spajanje!" << endl;
        }
    }

}

// glavna funkcija brisanja
void brisi(long long int pk) {


    if (!root) {
        cout << "Stablo je prazno." << endl;
        return;
    }

    // nadjemo kljuc koji brisemo
    par rezultat = pretragaKljuca(pk);
    if (rezultat.pozicija == -1) {
        cout << "Kljuc " << pk << " nije pronadjen!" << endl;
        return;
    }

    node* cvorBrisanja = rezultat.cvor;
    int pozicijaBrisanja = rezultat.pozicija;

    // ako ne brisemo iz lista, onda menjam sa sledbenikom iz lista pa tu brisem

    if (!cvorBrisanja->list) {
        // e sad ovde koristim funkciju za najlevlji list da bih nasao sledbenika
        node* naslednik = nadjiNajlevljiList(cvorBrisanja->potomci[pozicijaBrisanja + 1]);

        // zameni kljuceve
        kljucpod temp = cvorBrisanja->info[pozicijaBrisanja];
        cvorBrisanja->info[pozicijaBrisanja] = naslednik->info[0];
        naslednik->info[0] = temp;

        // postavlja se sada novi cvor brisanje iz lista
        cvorBrisanja = naslednik;
        pozicijaBrisanja = 0;
    }

    // sad brisem kljuc iz lista
    for (int i = pozicijaBrisanja; i < cvorBrisanja->brKljuc - 1; i++) {
        cvorBrisanja->info[i] = cvorBrisanja->info[i + 1];
    }
    cvorBrisanja->info[cvorBrisanja->brKljuc - 1] = kljucpod();
    cvorBrisanja->brKljuc--;

    cout << "Kljuc " << pk << " je obrisan!" << endl;

    node* cvorZaAzuriranje = cvorBrisanja;
    node* trenutni = cvorBrisanja;

    while (trenutni != nullptr && trenutni != root) {
        int minKeys = (int)ceil((2.0 * m - 1) / 3.0) - 1;

        // ako ima minimum kljuceva znaci da je dobar
        if (trenutni->brKljuc >= minKeys) {
            break;
        }

        // sacuvamo pokazivac na oca
        node* sledeci = trenutni->otac;

        // pozivamo funkciju koja proverava nas trenutni cvor
        validatujCvorBrisanje(trenutni);

        // prelazimo sa roditeljem na validaciju
        if (root != trenutni) trenutni = sledeci;
		else break; // ako je root, ne prelazimo na roditelja
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- PRAVLJENJE STABLA ------------------------------------------------------------------------------------------

// formiranje stabla iz niza kljuceva
node* formirajStablo(vector<kljucpod> niz) {
    for (int i = 0; i < niz.size(); i++) {
        ubaci(niz[i]);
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
    mincvor = ceil((2 * m - 1) / 3.0)-1;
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

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- FUNKCIJE IZ ZADATKA ------------------------------------------------------------------------------------------

// brisanje celog indeksa i oslobadjanje memorije
void obrisiIndeks() {
    if (root == nullptr) {
        cout << "Indeks je vec prazan." << endl;
        return;
    }

    // skupljam sve cvorove
    vector<node*> sviCvorovi;
    queue<node*> red;

    red.push(root);

    while (!red.empty()) {
        node* trenutni = red.front();
        red.pop();

        sviCvorovi.push_back(trenutni);

		// dodajem svu decu trenutnog cvora u red
        if (!trenutni->list) {
            for (int i = 0; i <= trenutni->brKljuc; ++i) {
                if (trenutni->potomci[i] != nullptr) {
                    red.push(trenutni->potomci[i]);
                }
            }
        }
    }

    // brisemo sve iz svakog cvora, tj sve sto je dinamicki alocirano
    for (node* cvor : sviCvorovi) {
        // brisemo podatke iznutra
        for (int i = 0; i < cvor->brKljuc; ++i) {
            if (cvor->info[i].dat != nullptr) {
                delete cvor->info[i].dat;
            }
        }
        // a onda brisemo i sam cvor
        delete cvor;
    }

    // na kraju root stavimo na nullptr
    root = nullptr;

    cout << "Indeks je uspesno unisten." << endl;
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
    par nov = pretragaKljuca(pk);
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
    ubaci(novpod);
    return root;
}

node* brisanjePK() {
    if (!root) {
        cout << "Stablo je prazno." << endl;
        return nullptr;
    }

    long long int pk;
    cout << "Unesite primarni kljuc koji zelite obrisati: ";
    cin >> pk;

    brisi(pk);  // Poziva novu funkciju
    return root;
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- ISPIS I PRIKAZ STABLA ------------------------------------------------------------------------------------------

// funkcija za izracunavanje visine stabla
int visina(node* root) {
    if (!root) return -1;

    int vis = 0;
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

    // nivoi stabla
    vector<vector<node*>> lvl(vis + 1);

    queue<pair<node*, int>> q;
    q.push({ root, 0 });

    while (!q.empty()) {
        node* curr = q.front().first;
        int nivo = q.front().second;
        q.pop();

        lvl[nivo].push_back(curr);

        for (int i = 0; i < MAX_SIZE; i++) {
            if (curr->potomci[i] != nullptr) {
                q.push({ curr->potomci[i], nivo + 1 });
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

        // ako su u pitanju listovi postavljamo fiksne vrednosti za razmak
        if (i == vis-1) {
            pocRaz = 2;         // pocetni razmak
            izmedjuCvorova = 4;  // razmak izmedju cvorova
        }

        cout << string(pocRaz, ' ');

        for (int j = 0; j < velNivo; j++) {
            node* curr = nivo[j];

            stringstream cvor;
            cvor << "[";
            for (int k = 0; k < curr->brKljuc; k++) {
                cvor << curr->info[k].pk;
                if (k < curr->brKljuc - 1) {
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


void azurirajListove() {
    if (!root) return;

    stack<node*> s;
    s.push(root);

    while (!s.empty()) {
        node* curr = s.top();
        s.pop();

        bool imaPotomaka = false;
        for (int i = 0; i < MAX_SIZE; ++i) {
            if (curr->potomci[i] != nullptr) {
                imaPotomaka = true;
                s.push(curr->potomci[i]);
            }
        }
        curr->list = !imaPotomaka;
        if (curr->otac != nullptr) curr->koren = false;
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- KORISNICKI INTERFEJS ------------------------------------------------------------------------------------------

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
        azurirajListove();
        novZapis();
        azurirajListove();
        break;
    case 5:
        azurirajListove();
        brisanjePK();
        azurirajListove();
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

// ---------------------------------------------------------------------------------------------------------------------------------------

// --------------------------------------------- MAIN ------------------------------------------------------------------------------------------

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
