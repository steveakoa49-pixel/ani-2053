#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Calcul
{
    std::string nom;
    int nbFois = 0;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::unordered_set<std::string> offres;
    std::vector<Calcul> calculs;
    std::unordered_map<std::string, std::size_t> indexCalcul;

    int nbAppels = 0;

    std::string premierMot;

    while (std::cin >> premierMot)
    {
        if (premierMot == "OFFRE")
        {
            std::string nom;
            std::cin >> nom;
            offres.insert(nom);
        }
        else
        {
            // premierMot = lieu
            std::string action, nom;
            std::cin >> action >> nom;

            if (action == "CALCULE")
            {
                auto it = indexCalcul.find(nom);
                if (it == indexCalcul.end())
                {
                    Calcul c;
                    c.nom = nom;
                    c.nbFois = 1;
                    indexCalcul[nom] = calculs.size();
                    calculs.push_back(c);
                }
                else
                {
                    ++calculs[it->second].nbFois;
                }
            }
            else
            {
                ++nbAppels;
            }
        }
    }

    int nbManques = 0;
    int nbDoublons = 0;
    int maxFois = 0;
    std::string premierManque;

    for (const Calcul& c : calculs)
    {
        if (offres.find(c.nom) != offres.end())
        {
            std::cout << c.nom << " DOUBLON " << c.nbFois << '\n';
            ++nbDoublons;
        }
        else
        {
            std::cout << c.nom << " MANQUE " << c.nbFois << '\n';
            ++nbManques;

            if (c.nbFois > maxFois)
            {
                maxFois = c.nbFois;
                premierManque = c.nom;
            }
        }
    }

    std::cout << "APPELS " << nbAppels << '\n';
    std::cout << "MANQUES " << nbManques << '\n';
    std::cout << "DOUBLONS " << nbDoublons << '\n';

    std::cout << "PREMIER_MANQUE ";
    if (premierManque.empty())
    {
        std::cout << "AUCUN\n";
    }
    else
    {
        std::cout << premierManque << '\n';
    }

    return 0;
}