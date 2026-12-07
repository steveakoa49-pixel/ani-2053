#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Membre
{
    std::string nom;
    bool ecrit = false;
    bool lu = false;
    std::string premierLieuEcriture;
    std::vector<std::string> getters;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Membre> membres;
    std::unordered_map<std::string, std::size_t> indexMembre;
    std::unordered_set<std::string> appels;

    int ignores = 0;

    std::string ligne;

    while (std::getline(std::cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        std::size_t pos = ligne.find(' ');
        if (pos == std::string::npos)
        {
            continue;
        }

        std::string lieu = ligne.substr(0, pos);
        std::string reste = ligne.substr(pos + 1);

        // Détecter les lignes commentées
        if (reste.compare(0, 8, "COMMENTE") == 0)
        {
            ++ignores;
            continue;
        }

        // Extraire le genre (premier mot de reste)
        std::size_t sep = reste.find(' ');
        std::string genre = (sep == std::string::npos)
                                ? reste
                                : reste.substr(0, sep);
        std::string args = (sep == std::string::npos)
                               ? ""
                               : reste.substr(sep + 1);

        if (genre == "DECL")
        {
            std::string nom = args;
            if (indexMembre.find(nom) == indexMembre.end())
            {
                Membre m;
                m.nom = nom;
                indexMembre[nom] = membres.size();
                membres.push_back(m);
            }
        }
        else if (genre == "ECRIT")
        {
            std::string nom = args;
            auto it = indexMembre.find(nom);
            if (it != indexMembre.end())
            {
                Membre& m = membres[it->second];
                if (!m.ecrit)
                {
                    m.premierLieuEcriture = lieu;
                }
                m.ecrit = true;
            }
        }
        else if (genre == "LU")
        {
            std::string nom = args;
            auto it = indexMembre.find(nom);
            if (it != indexMembre.end())
            {
                membres[it->second].lu = true;
            }
        }
        else if (genre == "GETTER")
        {
            // args = "g m"
            std::size_t esp = args.find(' ');
            if (esp != std::string::npos)
            {
                std::string getter = args.substr(0, esp);
                std::string nomMembre = args.substr(esp + 1);
                auto it = indexMembre.find(nomMembre);
                if (it != indexMembre.end())
                {
                    membres[it->second].getters.push_back(getter);
                }
            }
        }
        else if (genre == "APPEL")
        {
            appels.insert(args);
        }
    }

    int morts = 0;

    for (const Membre& m : membres)
    {
        bool getterAppele = false;
        for (const std::string& g : m.getters)
        {
            if (appels.find(g) != appels.end())
            {
                getterAppele = true;
                break;
            }
        }

        if (!m.ecrit)
        {
            std::cout << m.nom << " JAMAIS_ECRIT\n";
        }
        else if (m.lu || getterAppele)
        {
            std::cout << m.nom << " VIVANT\n";
        }
        else
        {
            std::cout << m.nom << " MORT " << m.premierLieuEcriture << '\n';
            ++morts;
        }
    }

    std::cout << "MORTS " << morts << '\n';
    std::cout << "IGNORES " << ignores << '\n';

    return 0;
}