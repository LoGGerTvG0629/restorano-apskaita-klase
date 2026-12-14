// Restorano mini apskaitos sistema - klase MenuItem ir dinaminis masyvas
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <cmath>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const double PVM = 0.21;          // 21 % PVM
const int MAX_PORCIJU = 100;      // didziausias porciju skaicius vienam patiekalui

// ---------- Klase MenuItem ----------

class MenuItem {
private:
    string menuItem;     // patiekalo pavadinimas
    double menuPrice;    // patiekalo kaina (2 skaitmenys po kablelio)

public:
    MenuItem();                                  // numatytasis konstruktorius
    MenuItem(string name, double price);         // konstruktorius su parametrais
    string getName() const;                      // grazina patiekalo pavadinima
    double getPrice() const;                     // grazina patiekalo kaina
    void setName(string name);                   // nustato patiekalo pavadinima
    void setPrice(double price);                 // nustato kaina (neteigiama kaina atmetama)
};

MenuItem::MenuItem()
{
    menuItem = "";
    menuPrice = 0;
}

MenuItem::MenuItem(string name, double price)
{
    menuItem = name;
    menuPrice = 0;
    setPrice(price);       // per setPrice, kad galiotu tas pats tikrinimas
}

string MenuItem::getName() const
{
    return menuItem;
}

double MenuItem::getPrice() const
{
    return menuPrice;
}

void MenuItem::setName(string name)
{
    menuItem = name;
}

void MenuItem::setPrice(double price)
{
    if (price > 0)         // neteigiama kaina atmetama - lieka sena reiksme
        menuPrice = price;
}

// ---------- Pagalbines funkcijos ----------

// Pasalina tarpus ir '\r' is eilutes pradzios ir pabaigos.
string apkarpyti(const string &s)
{
    int pr = 0;
    int pb = (int)s.length() - 1;
    while (pr <= pb && (s[pr] == ' ' || s[pr] == '\t' || s[pr] == '\r')) pr++;
    while (pb >= pr && (s[pb] == ' ' || s[pb] == '\t' || s[pb] == '\r')) pb--;
    return s.substr(pr, pb - pr + 1);
}

// Suskaiciuoja, kiek simboliu (ne baitu) yra UTF-8 tekste.
// Reikia, nes lietuviskos raides uzima po 2 baitus, o setw skaiciuoja baitus.
int simboliu_sk(const string &s)
{
    int kiek = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) kiek++;   // tesiamieji baitai (10xxxxxx) neskaiciuojami
    return kiek;
}

// Papildo teksta tarpais iki nurodyto plocio (simboliais).
string papildyti(const string &s, int plotis)
{
    int truksta = plotis - simboliu_sk(s);
    if (truksta < 0) truksta = 0;
    return s + string(truksta, ' ');
}

// Suapvalina suma iki centu.
double apvalinti(double x)
{
    return round(x * 100) / 100;
}

// Nuskaito sveikaji skaiciu is klaviaturos i reiksme (per nuoroda).
// Grazina false, jei ivestis baigesi. Jei ivesta ne skaicius, reiksme = -1.
bool ivesti_skaiciu(int &reiksme)
{
    string eilute;
    if (!getline(cin, eilute)) return false;
    stringstream ss(apkarpyti(eilute));
    char liekana;
    if (!(ss >> reiksme) || (ss >> liekana))
        reiksme = -1;
    return true;
}

// ---------- getData ----------

// Nuskaito meniu is failo, sukuria dinamini masyva su new[] ir ji uzpildo.
// menuList - nuoroda i rodykle: funkcija pakeicia rodykle main() funkcijoje.
// n - per nuoroda grazinamas patiekalu skaicius.
// Grazina true, jei visi duomenys teisingi. Klaidos atveju atmintis atlaisvinama.
bool getData(const string &failas, MenuItem *&menuList, int &n)
{
    menuList = nullptr;
    n = 0;

    ifstream fd(failas);
    if (!fd.is_open())
    {
        cout << "KLAIDA: nepavyko atverti meniu failo \"" << failas << "\".\n";
        return false;
    }

    // 1 praejimas: suskaiciuojame netuscias eilutes, kad zinotume masyvo dydi.
    string eilute;
    int eiluciu = 0;
    while (getline(fd, eilute))
        if (!apkarpyti(eilute).empty()) eiluciu++;

    if (eiluciu == 0)
    {
        cout << "KLAIDA: meniu failas tuscias.\n";
        return false;
    }

    menuList = new MenuItem[eiluciu];   // dinaminis masyvas

    // 2 praejimas: griztame i failo pradzia ir nuskaitome duomenis.
    fd.clear();
    fd.seekg(0);
    int nr = 0;
    while (getline(fd, eilute))
    {
        nr++;
        eilute = apkarpyti(eilute);
        if (eilute.empty()) continue;

        // Kaina yra po paskutinio kablelio, todel pavadinime kableliai netrukdo.
        size_t kablelis = eilute.rfind(',');
        string pavadinimas;
        double kaina = 0;
        bool gerai = false;
        if (kablelis != string::npos)
        {
            pavadinimas = apkarpyti(eilute.substr(0, kablelis));
            stringstream ss(eilute.substr(kablelis + 1));
            char liekana;
            gerai = !pavadinimas.empty() && (ss >> kaina) && !(ss >> liekana) && kaina > 0;
        }
        if (!gerai)
        {
            cout << "KLAIDA: " << nr << " meniu eilute netinkama: \"" << eilute << "\".\n"
                 << "Formatas: pavadinimas,kaina (kaina teigiama).\n";
            delete[] menuList;          // atlaisviname, kad nebutu nutekejimo
            menuList = nullptr;
            n = 0;
            return false;
        }

        menuList[n].setName(pavadinimas);
        menuList[n].setPrice(kaina);
        n++;
    }
    return true;
}

// ---------- showMenu ----------

// Isveda pusryciu meniu ir paaiskina, kaip pasirinkti patiekalus.
// menuList - rodykle i masyvo pradzia (const - funkcija jo nekeicia).
void showMenu(const MenuItem *menuList, int n)
{
    cout << "Sveiki atvykę į restoraną „Saulėtas rytas“\n\n";
    cout << "PUSRYČIŲ MENIU\n";
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; i++)
    {
        cout << setw(2) << i + 1 << ". " << papildyti(menuList[i].getName(), 38)
             << setw(6) << menuList[i].getPrice() << "€\n";
    }
    cout << "\nKaip užsisakyti:\n"
         << "  įveskite patiekalo numerį (1-" << n << "), tada porcijų skaičių.\n"
         << "  Tą patį patiekalą galima pasirinkti kelis kartus - porcijos susumuojamos.\n"
         << "  Įveskite 0, kai baigsite užsakymą.\n\n";
}

// ---------- Uzsakymo ivedimas ----------

// Leidzia pasirinkti patiekalus ir porcijas. porcijos[i] - kiek porciju uzsakyta i-ojo patiekalo.
// porcijos - rodykle i dinamini masyva, todel pakeitimai matomi main() funkcijoje.
// Neteisinga ivestis kartojama, uzsakymas tuo metu nekeiciamas.
void takeOrder(const MenuItem *menuList, int *porcijos, int n)
{
    while (true)
    {
        int nr;
        cout << "Patiekalo numeris (1-" << n << ", 0 - baigti): ";
        if (!ivesti_skaiciu(nr)) return;
        if (nr == 0) return;
        if (nr < 1 || nr > n)
        {
            cout << "Neteisingas patiekalo numeris. Leistina: nuo 1 iki " << n
                 << " arba 0 užsakymui baigti.\n";
            continue;
        }

        int kiek;
        while (true)
        {
            cout << "Porcijų skaičius patiekalui „" << menuList[nr - 1].getName()
                 << "“ (1-" << MAX_PORCIJU << "): ";
            if (!ivesti_skaiciu(kiek)) return;
            if (kiek >= 1 && kiek <= MAX_PORCIJU) break;
            cout << "Neteisingas porcijų skaičius. Leistina: nuo 1 iki " << MAX_PORCIJU << ".\n";
        }

        if (porcijos[nr - 1] + kiek > MAX_PORCIJU)
        {
            cout << "Iš viso vieno patiekalo galima užsakyti ne daugiau kaip " << MAX_PORCIJU
                 << " porcijų. Užsakymas nepakeistas.\n";
            continue;
        }
        porcijos[nr - 1] += kiek;
        cout << "Pridėta: " << kiek << " x " << menuList[nr - 1].getName()
             << " (iš viso " << porcijos[nr - 1] << ")\n";
    }
}

// ---------- printCheck ----------

// Apskaiciuoja tarpine suma, PVM ir galutine suma, isveda saskaita i ekrana
// ir iraso ta pacia saskaita i faila. Grazina true, jei failas irasytas.
bool printCheck(const MenuItem *menuList, const int *porcijos, int n, const string &failas)
{
    // Saskaita pirmiausia suformuojama vienoje vietoje, tada ta pati
    // isvedama i ekrana ir irasoma i faila - todel jos tikrai sutampa.
    stringstream saskaita;
    saskaita << fixed << setprecision(2);
    saskaita << "Sveiki atvykę į restoraną „Saulėtas rytas“\n\n";

    double tarpine = 0;
    for (int i = 0; i < n; i++)
    {
        if (porcijos[i] == 0) continue;
        double eilutes_suma = porcijos[i] * menuList[i].getPrice();
        tarpine += eilutes_suma;
        saskaita << left << setw(3) << porcijos[i] << right
                 << papildyti(menuList[i].getName(), 38) << setw(6) << eilutes_suma << "€\n";
    }

    double mokesciai = apvalinti(tarpine * PVM);
    double galutine = tarpine + mokesciai;

    saskaita << "\n"
             << papildyti("Tarpinė suma", 41) << setw(6) << tarpine << "€\n"
             << papildyti("Mokesčiai (21%)", 41) << setw(6) << mokesciai << "€\n"
             << papildyti("Galutinė suma", 41) << setw(6) << galutine << "€\n";

    cout << "\n" << saskaita.str();

    ofstream fr(failas);
    if (!fr.is_open())
    {
        cout << "\nKLAIDA: nepavyko atverti failo \"" << failas << "\" rašymui.\n";
        return false;
    }
    fr << saskaita.str();
    fr.close();
    if (fr.fail())
    {
        cout << "\nKLAIDA: nepavyko įrašyti sąskaitos į failą \"" << failas << "\".\n";
        return false;
    }
    cout << "\nSąskaita išsaugota faile " << failas << "\n";
    return true;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // kad Windows konsoleje rodytusi lietuviskos raides ir €
#endif

    MenuItem *menuList = nullptr;  // rodykle i dinamini patiekalu masyva
    int n = 0;                     // patiekalu skaicius

    if (!getData("menu.txt", menuList, n))
    {
        cout << "Programa baigiama.\n";
        return 1;
    }

    showMenu(menuList, n);

    int *porcijos = new int[n];    // dinaminis porciju masyvas
    for (int i = 0; i < n; i++)
        porcijos[i] = 0;

    takeOrder(menuList, porcijos, n);

    bool uzsakyta = false;
    for (int i = 0; i < n; i++)
        if (porcijos[i] > 0) uzsakyta = true;

    if (uzsakyta)
        printCheck(menuList, porcijos, n, "receipt.txt");
    else
        cout << "\nNepasirinktas nė vienas patiekalas - sąskaita neformuojama.\n";

    // Atlaisviname visa dinamine atminti
    delete[] porcijos;
    delete[] menuList;
    porcijos = nullptr;
    menuList = nullptr;

    return 0;
}
