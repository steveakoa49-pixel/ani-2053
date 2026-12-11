#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> membres;
    std::unordered_set<std::string> setMembres;

    std::vector<std::string> promesses;
    std::unordered_set<std::string> setPromesses;

    std::unordered_set<std::string> appelants;

    long long corpsEvites = 0;

    std::string genre;

    while (std::cin >> genre)
    {
        if (genre == "MEMBRE")
        {
            std::string nom;
            std::cin >> nom;
            if (setMembres.find(nom) == setMembres.end())
            {
                setMembres.insert(nom);
                membres.push_back(nom);
            }
        }
        else if (genre == "METHODE")
        {
            std::string nom, acces;
            std::cin >> nom >> acces;
            if (acces == "PUBLIQUE"
                && setPromesses.find(nom) == setPromesses.end())
            {
                setPromesses.insert(nom);
                promesses.push_back(nom);
            }
        }
        else if (genre == "CORPS")
        {
            std::string nom;
            long long lignes;
            std::cin >> nom >> lignes;
            corpsEvites += lignes;
        }
        else if (genre == "APPEL")
        {
            std::string chemin;
            std::cin >> chemin;
            appelants.insert(chemin);
        }
    }

    // POSSEDE
    std::cout << "POSSEDE " << membres.size();
    for (const auto& m : membres)
    {
        std::cout << ' ' << m;
    }
    std::cout << '\n';

    // APPELE_PAR
    std::cout << "APPELE_PAR ";
    if (appelants.empty())
    {
        std::cout << "PERSONNE\n";
    }
    else
    {
        bool moteur = false;
        std::unordered_set<std::string> applications;
        bool tousApplications = true;

        for (const auto& c : appelants)
        {
            if (c.compare(0, 7, "Engine/") == 0
                || c.compare(0, 7, "Kernel/") == 0)
            {
                moteur = true;
            }
            else if (c.compare(0, 13, "Applications/") == 0)
            {
                std::size_t debut = 13;
                std::size_t fin = c.find('/', debut);
                if (fin == std::string::npos)
                {
                    tousApplications = false;
                }
                else
                {
                    applications.insert(c.substr(debut, fin - debut));
                }
            }
            else
            {
                tousApplications = false;
            }
        }

        if (moteur)
        {
            std::cout << "MOTEUR\n";
        }
        else if (tousApplications && applications.size() == 1)
        {
            std::cout << "UNE_APPLICATION " << *applications.begin() << '\n';
        }
        else
        {
            std::cout << "APPLICATIONS " << applications.size() << '\n';
        }
    }

    // APPELANTS
    std::cout << "APPELANTS " << appelants.size() << '\n';

    // PROMET
    std::cout << "PROMET " << promesses.size();
    for (const auto& p : promesses)
    {
        std::cout << ' ' << p;
    }
    std::cout << '\n';

    // CORPS_EVITES
    std::cout << "CORPS_EVITES " << corpsEvites << '\n';

    // VERDICT
    std::cout << "VERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << '\n';

    return 0;
}