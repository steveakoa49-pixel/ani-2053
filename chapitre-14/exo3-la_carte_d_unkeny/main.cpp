#include <iostream>
#include <string>
#include <map>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::map<std::string, int> dossiers;
    int racine = 0;
    int totalFichiers = 0;

    std::string chemin;

    while (std::cin >> chemin)
    {
        ++totalFichiers;

        std::size_t pos = chemin.find('/');
        if (pos == std::string::npos)
        {
            ++racine;
        }
        else
        {
            std::string dossier = chemin.substr(0, pos);
            ++dossiers[dossier];
        }
    }

    for (const auto& kv : dossiers)
    {
        std::cout << kv.first << ' ' << kv.second << '\n';
    }

    std::cout << "RACINE " << racine << '\n';
    std::cout << "DOSSIERS " << dossiers.size() << '\n';
    std::cout << "FICHIERS " << totalFichiers << '\n';

    std::string deborde = "AUCUN";

    if (dossiers.size() >= 2)
    {
        auto itMax = dossiers.begin();
        int maxFichiers = 0;
        bool egalite = false;

        for (auto it = dossiers.begin(); it != dossiers.end(); ++it)
        {
            if (it->second > maxFichiers)
            {
                maxFichiers = it->second;
                itMax = it;
                egalite = false;
            }
            else if (it->second == maxFichiers)
            {
                egalite = true;
            }
        }

        if (!egalite && maxFichiers >= 6)
        {
            bool troisFoisPlus = true;

            for (const auto& kv : dossiers)
            {
                if (kv.first == itMax->first)
                {
                    continue;
                }
                if (kv.second * 3 > maxFichiers)
                {
                    troisFoisPlus = false;
                    break;
                }
            }

            if (troisFoisPlus)
            {
                deborde = itMax->first;
            }
        }
    }

    std::cout << "DEBORDE " << deborde << '\n';

    return 0;
}