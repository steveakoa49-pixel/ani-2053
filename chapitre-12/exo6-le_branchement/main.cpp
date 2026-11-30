#include <iostream>
#include <string>
#include <vector>

struct Evt
{
    int s;
    std::string type;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string tag, mode;
    int I;
    std::string doc0;

    std::cin >> tag >> mode;
    std::cin >> tag >> I;
    std::cin >> tag >> doc0;

    std::vector<Evt> evts;
    std::string type;
    int s;
    while (std::cin >> s >> type)
    {
        evts.push_back({s, type});
    }

    std::string chemin = doc0;
    int v = 0;
    int a = 0;
    int E = 0;
    bool modifie = false;
    bool etoile = false;
    std::size_t idx = 0;
    int sMax = evts.back().s;

    for (int t = 0; t <= sMax; ++t)
    {
        // 1. Événements de la seconde t
        while (idx < evts.size() && evts[idx].s == t)
        {
            const Evt& e = evts[idx];

            if (e.type == "FIN")
            {
                std::cout << "FIN " << t << '\n';
                std::cout << "CHEMIN_COURANT " << chemin << '\n';
                std::cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
                std::cout << "DOCUMENT " << a << " SUR " << v << '\n';
                std::cout << "HORS_DOCUMENT " << (v - a) << '\n';
                return 0;
            }

            if (e.type == "CHANGE")
            {
                ++v;
                modifie = true;
                etoile = true;
            }
            else if (e.type == "CTRL_S")
            {
                std::cout << t << " MANUEL " << chemin << ' ' << v << '\n';
                if (chemin == doc0)
                {
                    a = v;
                }
                etoile = false;
                modifie = false;
                E = 0;
            }

            ++idx;
        }

        // 2. Tick de la seconde t (si t >= 1)
        if (t >= 1)
        {
            ++E;
            if (modifie && E >= I)
            {
                std::string cible = chemin + ".auto";
                std::cout << t << " AUTO " << cible << ' ' << v << '\n';
                if (mode == "NAIF")
                {
                    chemin = cible;
                    etoile = false;
                }
                modifie = false;
                E = 0;
            }
        }
    }

    return 0;
}