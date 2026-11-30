#include <iostream>
#include <string>
#include <vector>
#include <utility>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string cle, mode;
    int intervalle;
    std::string docDepart;

    std::cin >> cle >> mode;
    std::cin >> cle >> intervalle;
    std::cin >> cle >> docDepart;

    std::vector<std::pair<int, std::string>> evts;
    std::string quoi;
    int s;
    while (std::cin >> s >> quoi)
    {
        evts.push_back({s, quoi});
    }

    std::string chemin = docDepart;
    int totalChangements = 0;
    int changementsDoc = 0;
    int ecoule = 0;
    bool modifie = false;
    bool etoile = false;
    int instantCourant = 0;

    auto ecrireSecours = [&](int instant)
    {
        std::string cible = chemin + ".auto";
        std::cout << instant << " AUTO " << cible << ' ' << totalChangements << '\n';
        if (mode == "NAIF")
        {
            chemin = cible;
            etoile = false;
        }
        modifie = false;
        ecoule = 0;
    };

    auto ecrireManuel = [&](int instant)
    {
        std::cout << instant << " MANUEL " << chemin << ' ' << totalChangements << '\n';
        if (chemin == docDepart)
        {
            changementsDoc = totalChangements;
        }
        etoile = false;
        modifie = false;
        ecoule = 0;
    };

    for (const auto& ev : evts)
    {
        int cible = ev.first;
        const std::string& type = ev.second;

        // Avancer le temps de instantCourant à cible
        // en déclenchant les secours si nécessaire
        while (instantCourant < cible)
        {
            if (modifie && ecoule >= intervalle)
            {
                // Le secours aurait dû se déclencher à l'instant
                // où ecoule a atteint intervalle
                ecrireSecours(instantCourant);
            }

            // Calculer combien de secondes on peut avancer avant
            // soit la cible, soit le prochain déclenchement
            int reste;
            if (modifie)
            {
                reste = intervalle - ecoule; // secondes avant secours
                if (reste <= 0)
                {
                    reste = 1;
                }
            }
            else
            {
                reste = cible - instantCourant;
            }

            int avance = cible - instantCourant;
            if (modifie && reste < avance)
            {
                avance = reste;
            }

            if (instantCourant + avance < cible && modifie && ecoule + avance >= intervalle)
            {
                // On atteint l'intervalle avant la cible
                avance = intervalle - ecoule;
                if (avance <= 0)
                {
                    avance = 1;
                }
            }

            instantCourant += avance;
            if (instantCourant >= 1)
            {
                ecoule += avance;
            }

            if (modifie && ecoule >= intervalle && instantCourant < cible)
            {
                ecrireSecours(instantCourant);
            }
        }

        instantCourant = cible;

        if (type == "FIN")
        {
            std::cout << "FIN " << cible << '\n';
            std::cout << "CHEMIN_COURANT " << chemin << '\n';
            std::cout << "ETOILE " << (etoile ? "OUI" : "NON") << '\n';
            std::cout << "DOCUMENT " << changementsDoc << " SUR " << totalChangements << '\n';
            std::cout << "HORS_DOCUMENT " << (totalChangements - changementsDoc) << '\n';
            return 0;
        }

        if (type == "CHANGE")
        {
            ++totalChangements;
            modifie = true;
            etoile = true;
        }
        else if (type == "CTRL_S")
        {
            ecrireManuel(cible);
        }

        // Tick de la seconde de l'événement
        if (cible >= 1)
        {
            ++ecoule;
            if (modifie && ecoule >= intervalle)
            {
                ecrireSecours(cible);
            }
        }
    }

    return 0;
}