#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string motCle;
    int k;
    std::cin >> motCle >> k;

    std::unordered_set<std::string> protegees;
    protegees.reserve(static_cast<std::size_t>(k) * 2 + 1);
    for (int i = 0; i < k; ++i)
    {
        std::string p;
        std::cin >> p;
        protegees.insert(p);
    }

    int n;
    std::cin >> n;

    // Catégories de besoins
    static const std::unordered_set<std::string> glueNeeds = {
        "FENETRE", "SOURIS", "CLAVIER", "GPU"
    };
    static const std::unordered_set<std::string> decouperNeeds = {
        "DISQUE", "HORLOGE", "RESEAU"
    };

    int purs = 0;
    int aRevoir = 0;
    int filetsAPoser = 0;

    std::vector<std::string> nomsPrets;
    std::vector<std::string> lignesSortie;
    lignesSortie.reserve(static_cast<std::size_t>(n));

    for (int i = 0; i < n; ++i)
    {
        std::string nom;
        int b;
        std::cin >> nom >> b;

        bool besoinGlue = false;
        bool besoinDecouper = false;

        for (int j = 0; j < b; ++j)
        {
            std::string besoin;
            std::cin >> besoin;

            if (glueNeeds.find(besoin) != glueNeeds.end())
            {
                besoinGlue = true;
            }
            else if (decouperNeeds.find(besoin) != decouperNeeds.end())
            {
                besoinDecouper = true;
            }
        }

        int t;
        std::cin >> t;

        std::string touche = "INTACT";
        for (int j = 0; j < t; ++j)
        {
            std::string partie;
            std::cin >> partie;

            if (touche == "INTACT" &&
                protegees.find(partie) != protegees.end())
            {
                touche = "REVOIR " + partie;
            }
        }

        int e;
        std::cin >> e;

        const char* lieu;
        if (besoinGlue)
        {
            lieu = "GLUE";
        }
        else if (besoinDecouper)
        {
            lieu = "DECOUPER";
        }
        else
        {
            lieu = "FICHIER_PUR";
            ++purs;
        }

        const char* filet;
        if (e == 0)
        {
            filet = "FILET_D_ABORD";
            ++filetsAPoser;
        }
        else
        {
            filet = "FILET_EXISTANT";
        }

        if (touche != "INTACT")
        {
            ++aRevoir;
        }
        else if (e > 0)
        {
            nomsPrets.push_back(nom);
        }

        std::string ligne;
        ligne.reserve(nom.size() + 64);
        ligne += nom;
        ligne += ' ';
        ligne += lieu;
        ligne += ' ';
        ligne += touche;
        ligne += ' ';
        ligne += filet;
        lignesSortie.push_back(std::move(ligne));
    }

    for (const auto& ligne : lignesSortie)
    {
        std::cout << ligne << '\n';
    }

    std::cout << "PURS " << purs << '\n';
    std::cout << "A_REVOIR " << aRevoir << '\n';
    std::cout << "FILETS_A_POSER " << filetsAPoser << '\n';

    std::cout << "PRETS";
    if (nomsPrets.empty())
    {
        std::cout << " AUCUN";
    }
    else
    {
        for (const auto& nom : nomsPrets)
        {
            std::cout << ' ' << nom;
        }
    }
    std::cout << '\n';

    return 0;
}