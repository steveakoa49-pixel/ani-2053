#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Bilan
{
    std::string nom;
    int nbLignes = 0;
    int nbContacts = 0;
    int nbTouchees = 0;
    int risque = 0;
    std::string verdict;
    int ordre = 0;
};

static void finaliser(Bilan& b)
{
    b.risque = b.nbContacts + b.nbTouchees;
    b.verdict = (b.nbTouchees == 0) ? "AJOUT" : "MODIFICATION";
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Bilan> bilans;
    Bilan courant;
    bool dansPatch = false;
    bool fichierExistant = false;
    bool dansBloc = false;
    int ordre = 0;

    std::string ligne;

    while (std::getline(std::cin, ligne))
    {
        if (ligne.empty())
        {
            continue;
        }

        std::size_t sep = ligne.find(' ');
        std::string mot0 = (sep == std::string::npos)
                               ? ligne
                               : ligne.substr(0, sep);

        if (mot0 == "PATCH")
        {
            if (dansPatch)
            {
                finaliser(courant);
                bilans.push_back(courant);
            }

            courant = Bilan();
            courant.nom = (sep == std::string::npos)
                              ? ""
                              : ligne.substr(sep + 1);
            courant.ordre = ordre++;
            dansPatch = true;
            fichierExistant = false;
            dansBloc = false;
        }
        else if (mot0 == "FICHIER")
        {
            // FICHIER nom NEUF|EXISTANT
            std::size_t p1 = ligne.find(' ', sep + 1);
            std::string type = (p1 == std::string::npos)
                                   ? ""
                                   : ligne.substr(p1 + 1);
            fichierExistant = (type == "EXISTANT");
            dansBloc = false;
        }
        else if (dansPatch)
        {
            char c = ligne[0];

            if (c == '+' || c == '-')
            {
                ++courant.nbLignes;

                if (fichierExistant)
                {
                    if (!dansBloc)
                    {
                        ++courant.nbContacts;
                        dansBloc = true;
                    }

                    if (c == '-')
                    {
                        ++courant.nbTouchees;
                    }
                }
            }
            else if (c == '=')
            {
                dansBloc = false;
            }
        }
    }

    if (dansPatch)
    {
        finaliser(courant);
        bilans.push_back(courant);
    }

    if (bilans.empty())
    {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (const Bilan& b : bilans)
    {
        std::cout << b.nom
                  << " LIGNES " << b.nbLignes
                  << " CONTACTS " << b.nbContacts
                  << " TOUCHEES " << b.nbTouchees
                  << " RISQUE " << b.risque
                  << " VERDICT " << b.verdict
                  << '\n';
    }

    const Bilan* plusSur = &bilans[0];
    const Bilan* plusCourt = &bilans[0];

    for (const Bilan& b : bilans)
    {
        if (b.risque < plusSur->risque)
        {
            plusSur = &b;
        }
        if (b.nbLignes < plusCourt->nbLignes)
        {
            plusCourt = &b;
        }
    }

    std::cout << "LE_PLUS_SUR " << plusSur->nom << '\n';
    std::cout << "LE_PLUS_COURT " << plusCourt->nom << '\n';

    return 0;
}