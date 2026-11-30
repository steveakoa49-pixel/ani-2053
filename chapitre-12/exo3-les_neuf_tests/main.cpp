#include <iostream>
#include <string>
#include <vector>
#include <bitset>
#include <unordered_map>
#include <sstream>

// Index des fautes dans le bitset
enum
{
    F_SANS_SALETE = 0,
    F_DEPUIS_MODIF,
    F_SAVED_GARDE_TEMPS,
    F_SAVED_GARDE_SALETE,
    F_STRICT,
    F_ZERO_IGNORE,
    F_NEGATIF_COMPTE,
    F_SECOURS_FIXE,
    F_SECOURS_EST_DOC,
    F_SANS_NOM_VIDE,
    F_NB
};

using FauteSet = std::bitset<F_NB>;

struct Etat
{
    int intervalle;
    int ecoule = 0;
    bool modifie = false;
};

static void touch(Etat& e, const FauteSet& f)
{
    e.modifie = true;
    if (f[F_DEPUIS_MODIF])
    {
        e.ecoule = 0;
    }
}

static bool tick(Etat& e, const FauteSet& f, int d)
{
    if (f[F_ZERO_IGNORE] && d <= 0)
    {
        return false;
    }

    if (d > 0 || (d < 0 && f[F_NEGATIF_COMPTE]))
    {
        e.ecoule += d;
    }

    bool atteint;
    if (f[F_STRICT])
    {
        atteint = e.ecoule > e.intervalle;
    }
    else
    {
        atteint = e.ecoule >= e.intervalle;
    }

    if (f[F_SANS_SALETE])
    {
        return atteint;
    }
    return e.modifie && atteint;
}

static void saved(Etat& e, const FauteSet& f)
{
    if (!f[F_SAVED_GARDE_SALETE])
    {
        e.modifie = false;
    }
    if (!f[F_SAVED_GARDE_TEMPS])
    {
        e.ecoule = 0;
    }
}

static std::string nomSecours(const std::string& doc, const FauteSet& f)
{
    if (f[F_SECOURS_FIXE])
    {
        return "secours.nkref.auto";
    }
    if (f[F_SECOURS_EST_DOC])
    {
        return doc;
    }
    if (doc.empty())
    {
        if (f[F_SANS_NOM_VIDE])
        {
            return "";
        }
        return "planche-sans-nom.nkref.auto";
    }
    return doc + ".auto";
}

static bool test1(const FauteSet& f)
{
    Etat e{60};
    for (int i = 0; i < 3600; ++i)
    {
        if (tick(e, f, 1))
        {
            return false;
        }
    }
    return true;
}

static bool test2et3(const FauteSet& f, bool& ok2, bool& ok3)
{
    Etat e{60};
    touch(e, f);
    ok2 = true;
    for (int i = 0; i < 59; ++i)
    {
        if (tick(e, f, 1))
        {
            ok2 = false;
            break;
        }
    }
    ok3 = tick(e, f, 1);
    return ok2 && ok3;
}

static void test4et5(const FauteSet& f, bool& ok4, bool& ok5)
{
    Etat e{60};
    touch(e, f);
    for (int i = 0; i < 60; ++i)
    {
        tick(e, f, 1);
    }
    saved(e, f);

    ok4 = true;
    for (int i = 0; i < 120; ++i)
    {
        if (tick(e, f, 1))
        {
            ok4 = false;
            break;
        }
    }

    touch(e, f);
    ok5 = tick(e, f, 0);
}

static bool test6(const FauteSet& f)
{
    Etat e{10};
    touch(e, f);
    saved(e, f);
    for (int i = 0; i < 100; ++i)
    {
        if (tick(e, f, 1))
        {
            return false;
        }
    }
    return true;
}

static bool test7(const FauteSet& f)
{
    const std::string doc = "D:/planches/personnages.nkref";
    return nomSecours(doc, f) != doc;
}

static bool test8(const FauteSet& f)
{
    const std::string doc = "D:/planches/personnages.nkref";
    const std::string r = nomSecours(doc, f);
    return r.compare(0, doc.size(), doc) == 0;
}

static bool test9(const FauteSet& f)
{
    return !nomSecours("", f).empty();
}

static std::vector<int> executerTout(const FauteSet& f)
{
    std::vector<int> echecs;

    if (!test1(f))
    {
        echecs.push_back(1);
    }

    bool ok2 = true, ok3 = true;
    test2et3(f, ok2, ok3);
    if (!ok2)
    {
        echecs.push_back(2);
    }
    if (!ok3)
    {
        echecs.push_back(3);
    }

    bool ok4 = true, ok5 = true;
    test4et5(f, ok4, ok5);
    if (!ok4)
    {
        echecs.push_back(4);
    }
    if (!ok5)
    {
        echecs.push_back(5);
    }

    if (!test6(f))
    {
        echecs.push_back(6);
    }
    if (!test7(f))
    {
        echecs.push_back(7);
    }
    if (!test8(f))
    {
        echecs.push_back(8);
    }
    if (!test9(f))
    {
        echecs.push_back(9);
    }

    return echecs;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    static const std::unordered_map<std::string, int> table = {
        {"SANS_SALETE", F_SANS_SALETE},
        {"DEPUIS_MODIF", F_DEPUIS_MODIF},
        {"SAVED_GARDE_TEMPS", F_SAVED_GARDE_TEMPS},
        {"SAVED_GARDE_SALETE", F_SAVED_GARDE_SALETE},
        {"STRICT", F_STRICT},
        {"ZERO_IGNORE", F_ZERO_IGNORE},
        {"NEGATIF_COMPTE", F_NEGATIF_COMPTE},
        {"SECOURS_FIXE", F_SECOURS_FIXE},
        {"SECOURS_EST_DOC", F_SECOURS_EST_DOC},
        {"SANS_NOM_VIDE", F_SANS_NOM_VIDE},
    };

    int detectes = 0;
    int nonDetectes = 0;
    std::vector<std::string> anglesMorts;

    std::string ligne;
    while (std::getline(std::cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        std::istringstream flux(ligne);
        std::string nom;
        flux >> nom;

        FauteSet fs;
        bool aFaute = false;
        std::string faute;
        while (flux >> faute)
        {
            if (faute == "AUCUN")
            {
                continue;
            }
            auto it = table.find(faute);
            if (it != table.end())
            {
                fs.set(it->second);
                aFaute = true;
            }
        }

        std::vector<int> echecs = executerTout(fs);

        if (echecs.empty())
        {
            std::cout << nom << " PASSE\n";
        }
        else
        {
            std::cout << nom << " ECHOUE";
            for (int num : echecs)
            {
                std::cout << ' ' << num;
            }
            std::cout << '\n';
        }

        if (aFaute)
        {
            if (echecs.empty())
            {
                ++nonDetectes;
                anglesMorts.push_back(nom);
            }
            else
            {
                ++detectes;
            }
        }
    }

    std::cout << "DETECTES " << detectes << '\n';
    std::cout << "NON_DETECTES " << nonDetectes << '\n';

    std::cout << "ANGLE_MORT";
    if (anglesMorts.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (const auto& n : anglesMorts)
        {
            std::cout << ' ' << n;
        }
    }
    std::cout << '\n';

    return 0;
}