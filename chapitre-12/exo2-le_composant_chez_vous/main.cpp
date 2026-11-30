#include <iostream>
#include <string>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle;
    int intervalle;
    std::string chemin;

    std::cin >> cle >> intervalle >> cle >> chemin;

    int ecoule = 0;
    int instant = 0;
    bool modifie = false;
    bool disqueBon = true;

    int nbSecours = 0;
    int nbEchecs = 0;

    std::string cmd;

    auto tenterEcriture = [&](bool manuelle)
    {
        if (!disqueBon)
        {
            if (manuelle)
            {
                std::cout << instant << " MANUELLE_ECHEC\n";
            }
            else
            {
                std::cout << instant << " ECHEC\n";
            }
            ++nbEchecs;
            return;
        }

        if (manuelle)
        {
            std::cout << instant << " MANUELLE\n";
        }
        else
        {
            std::cout << instant << " SECOURS\n";
            ++nbSecours;
        }

        modifie = false;
        ecoule = 0;
    };

    while (std::cin >> cmd)
    {
        if (cmd == "TOUCH")
        {
            modifie = true;
        }
        else if (cmd == "TICK")
        {
            int d;
            std::cin >> d;

            if (d > 0)
            {
                ecoule += d;
                instant += d;
            }

            if (modifie && ecoule >= intervalle)
            {
                tenterEcriture(false);
            }
        }
        else if (cmd == "CTRL_S")
        {
            tenterEcriture(true);
        }
        else if (cmd == "DISQUE")
        {
            std::string etat;
            std::cin >> etat;
            disqueBon = (etat == "OK");
        }
    }

    std::cout << "SAUVEGARDES " << nbSecours << '\n';
    std::cout << "ECHECS " << nbEchecs << '\n';
    std::cout << "EN_ATTENTE " << (modifie ? "OUI" : "NON") << '\n';

    if (chemin == "-")
    {
        std::cout << "SECOURS_NOM planche-sans-nom.nkref.auto\n";
    }
    else
    {
        std::cout << "SECOURS_NOM " << chemin << ".auto\n";
    }

    return 0;
}