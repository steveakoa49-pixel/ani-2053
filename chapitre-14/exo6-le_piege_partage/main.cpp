#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

struct Correction
{
    std::string endroit;
    long long appelants;
};

struct Piege
{
    std::string etiquette;
    std::unordered_set<std::string> applications;
    int nbCommentaires = 0;
    int ordreApparition = 0;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    std::vector<Piege> pieges;
    std::unordered_map<std::string, std::size_t> indexPiege;

    for (int i = 0; i < n; ++i)
    {
        std::string application, lieu, etiquette;
        std::cin >> application >> lieu >> etiquette;

        auto it = indexPiege.find(etiquette);
        if (it == indexPiege.end())
        {
            Piege p;
            p.etiquette = etiquette;
            p.ordreApparition = static_cast<int>(pieges.size());
            indexPiege[etiquette] = pieges.size();
            pieges.push_back(p);
            it = indexPiege.find(etiquette);
        }

        Piege& p = pieges[it->second];
        p.applications.insert(application);
        ++p.nbCommentaires;
    }

    int m;
    std::cin >> m;

    std::unordered_map<std::string, std::vector<Correction>> corrections;

    for (int i = 0; i < m; ++i)
    {
        std::string etiquette, endroit;
        long long appelants;
        std::cin >> etiquette >> endroit >> appelants;
        corrections[etiquette].push_back({endroit, appelants});
    }

    int nbBibliotheque = 0;
    int nbLocaux = 0;
    long long commentairesEvites = 0;
    long long casseTotal = 0;

    for (const Piege& p : pieges)
    {
        int k = static_cast<int>(p.applications.size());

        if (k >= 2)
        {
            std::cout << p.etiquette << " BIBLIOTHEQUE " << k;
            ++nbBibliotheque;
            commentairesEvites += p.nbCommentaires;

            auto it = corrections.find(p.etiquette);
            if (it == corrections.end() || it->second.empty())
            {
                std::cout << " CORRIGER AUCUN\n";
            }
            else
            {
                const Correction* meilleure = nullptr;
                for (const Correction& c : it->second)
                {
                    if (meilleure == nullptr || c.appelants < meilleure->appelants)
                    {
                        meilleure = &c;
                    }
                }

                std::cout << " CORRIGER " << meilleure->endroit
                          << " CASSE " << meilleure->appelants << '\n';
                casseTotal += meilleure->appelants;
            }
        }
        else
        {
            std::cout << p.etiquette << " LOCAL " << k << '\n';
            ++nbLocaux;
        }
    }

    std::cout << "BIBLIOTHEQUE " << nbBibliotheque << '\n';
    std::cout << "LOCAUX " << nbLocaux << '\n';
    std::cout << "COMMENTAIRES_EVITES " << commentairesEvites << '\n';
    std::cout << "CASSE_TOTAL " << casseTotal << '\n';

    return 0;
}