#include <iostream>
#include <string>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;

    int nbDescendre = 0;
    int nbContourner = 0;
    int nbChercher = 0;
    int nbHonnetes = 0;

    for (int i = 0; i < n; ++i)
    {
        std::string nom, cle;
        std::string droit, temoin, genre;
        std::string commentaire, reversible, retrait;
        int correction, livraison, fichiers;

        std::cin >> nom
                 >> cle >> droit
                 >> cle >> temoin
                 >> cle >> genre
                 >> cle >> correction
                 >> cle >> livraison
                 >> cle >> fichiers
                 >> cle >> commentaire
                 >> cle >> reversible
                 >> cle >> retrait;

        std::string decision;
        const char* qualite = nullptr;

        if (droit == "NON")
        {
            decision = "CONTOURNER";
        }
        else if (temoin == "NON")
        {
            decision = "CHERCHER";
        }
        else if (correction > livraison)
        {
            decision = "CONTOURNER_ET_TICKET";
        }
        else
        {
            decision = "DESCENDRE";
        }

        if (decision == "DESCENDRE")
        {
            ++nbDescendre;
        }
        else if (decision == "CHERCHER")
        {
            ++nbChercher;
        }
        else
        {
            ++nbContourner;

            if (commentaire == "NON")
            {
                qualite = "SILENCIEUX";
            }
            else if (fichiers > 1 || reversible == "NON")
            {
                qualite = "DEUXIEME_COUCHE";
            }
            else if (retrait == "NON")
            {
                qualite = "SANS_RETRAIT";
            }
            else
            {
                qualite = "HONNETE";
                ++nbHonnetes;
            }
        }

        std::cout << nom << ' ' << decision;

        if (qualite != nullptr)
        {
            std::cout << ' ' << qualite;
        }

        if (genre == "CONCEPTION" && decision != "CHERCHER")
        {
            std::cout << " ANNONCER";
        }

        std::cout << '\n';
    }

    std::cout << "DESCENDRE " << nbDescendre << '\n';
    std::cout << "CONTOURNER " << nbContourner << '\n';
    std::cout << "CHERCHER " << nbChercher << '\n';
    std::cout << "HONNETES " << nbHonnetes << '\n';

    return 0;
}