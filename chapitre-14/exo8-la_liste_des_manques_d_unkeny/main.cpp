#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

struct Manque
{
    std::string nom;
    std::string verdict;
};

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    int offerts = 0;
    int dettes = 0;
    int ecartes = 0;

    std::vector<Manque> manques;
    std::unordered_map<std::string, int> indexParVerdict;

    static const std::string ordreVerdicts[] = {
        "MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"
    };

    for (int i = 0; i < n; ++i)
    {
        std::string genre;
        std::cin >> genre;

        if (genre == "QUESTION")
        {
            std::string nom, reponse, valeur, cout;
            std::cin >> nom >> reponse >> valeur >> cout;

            if (reponse == "OUI")
            {
                ++offerts;
            }
            else
            {
                std::string verdict;
                if (valeur == "FORTE")
                {
                    verdict = (cout == "FAIBLE") ? "MAINTENANT" : "DECOUPER";
                }
                else
                {
                    verdict = (cout == "FAIBLE") ? "EN_PASSANT" : "JAMAIS";
                }
                manques.push_back({nom, verdict});
            }
        }
        else if (genre == "DETTE")
        {
            std::string nom;
            std::cin >> nom;
            ++dettes;
        }
        else
        {
            // REECRITURE, ENVIE, CHOIX
            std::string nom;
            std::cin >> nom;
            ++ecartes;
        }
    }

    // Affichage groupé par verdict, dans l'ordre imposé
    int nbManques = static_cast<int>(manques.size());
    bool aJamais = false;

    for (const auto& m : manques)
    {
        if (m.verdict == "JAMAIS")
        {
            aJamais = true;
        }
    }

    for (const std::string& v : ordreVerdicts)
    {
        for (const Manque& m : manques)
        {
            if (m.verdict == v)
            {
                std::cout << m.nom << ' ' << m.verdict << '\n';
            }
        }
    }

    std::cout << "OFFERTS " << offerts << '\n';
    std::cout << "MANQUES " << nbManques << '\n';
    std::cout << "DETTES " << dettes << '\n';
    std::cout << "ECARTES " << ecartes << '\n';

    std::cout << "LISTE ";
    if (nbManques == 0)
    {
        std::cout << "VIDE\n";
    }
    else if (nbManques >= 3 && !aJamais)
    {
        std::cout << "SANS_REFUS\n";
    }
    else
    {
        std::cout << "DECIDEE\n";
    }

    return 0;
}