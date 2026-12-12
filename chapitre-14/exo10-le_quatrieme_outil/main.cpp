#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::pair<int, std::string>> lignes;

    int minute;
    std::string action;

    while (std::cin >> minute >> action)
    {
        lignes.push_back({minute, action});
        if (action == "FIN")
        {
            break;
        }
    }

    if (lignes.empty())
    {
        return 0;
    }

    // Calcul des durées
    std::unordered_map<std::string, long long> durees;
    long long sourceAvantCarte = 0;

    // Trouver la première CARTE (minute de première apparition)
    long long premiereCarte = -1;

    for (std::size_t i = 0; i + 1 < lignes.size(); ++i)
    {
        if (lignes[i].second == "CARTE")
        {
            premiereCarte = lignes[i].first;
            break;
        }
    }

    for (std::size_t i = 0; i + 1 < lignes.size(); ++i)
    {
        int duree = lignes[i + 1].first - lignes[i].first;
        const std::string& act = lignes[i].second;

        durees[act] += duree;

        if (act == "SOURCE")
        {
            bool avant;
            if (premiereCarte == -1)
            {
                avant = true;
            }
            else
            {
                avant = (lignes[i].first < premiereCarte);
            }

            if (avant)
            {
                sourceAvantCarte += duree;
            }
        }
    }

    // Premières apparitions des 4 pas
    std::vector<std::string> ordreAttendu = {
        "MESURE", "CARTE", "LISTE", "PROPOSITION"
    };

    std::unordered_map<std::string, int> premiereApparition;
    for (const auto& l : lignes)
    {
        if (l.second == "FIN")
        {
            continue;
        }
        if (premiereApparition.find(l.second) == premiereApparition.end())
        {
            premiereApparition[l.second] = l.first;
        }
    }

    int livrables = 0;
    std::vector<int> positions;
    for (const auto& pas : ordreAttendu)
    {
        auto it = premiereApparition.find(pas);
        if (it != premiereApparition.end())
        {
            ++livrables;
            positions.push_back(it->second);
        }
        else
        {
            positions.push_back(-1);
        }
    }

    bool ordreRespecte = true;
    int dernier = -1;
    for (int p : positions)
    {
        if (p == -1)
        {
            continue;
        }
        if (p < dernier)
        {
            ordreRespecte = false;
            break;
        }
        dernier = p;
    }

    int temps = lignes.back().first - lignes.front().first;

    // Verdict
    std::string verdict;
    if (livrables < 4)
    {
        verdict = "INCOMPLET";
    }
    else if (!ordreRespecte)
    {
        verdict = "DESORDRE";
    }
    else if (sourceAvantCarte > 0)
    {
        verdict = "SOURCE_TROP_TOT";
    }
    else if (temps > 120)
    {
        verdict = "HORS_TEMPS";
    }
    else
    {
        verdict = "METHODE_TENUE";
    }

    std::cout << "MESURE " << durees["MESURE"] << '\n';
    std::cout << "CARTE " << durees["CARTE"] << '\n';
    std::cout << "LISTE " << durees["LISTE"] << '\n';
    std::cout << "PROPOSITION " << durees["PROPOSITION"] << '\n';
    std::cout << "SOURCE " << durees["SOURCE"] << '\n';
    std::cout << "SOURCE_AVANT_CARTE " << sourceAvantCarte << '\n';
    std::cout << "LIVRABLES " << livrables << '\n';
    std::cout << "TEMPS " << temps << '\n';
    std::cout << "VERDICT " << verdict << '\n';

    return 0;
}