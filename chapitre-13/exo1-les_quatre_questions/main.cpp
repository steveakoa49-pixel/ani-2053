#inclure <iostream>
#inclure <chaîne de caractères>
#inclure <vecteur>

utilisant espace de noms std;

int principal()
{
    intc1, c2, c3, c4;
    cin >> ws;

    étiquette de chaîne ;
    cin >> étiquette >> c1 >> c2 >> c3 >> c4;

    intn;
    cin >> n;

    intchezVous =0;
    intenDessous =0;
    inttotalMinutes =0;

    vecteur<chaîne> plusUneHeure;

    pour(inti =0; i < n; i++)
    {
        chaîne nom;
        chaîne arriver, lu, ailleurs, temoin;

        cin >> nom;
        cin >> étiquette >> arriver;
        cin >> étiquette >> lu;
        cin >> étiquette >> ailleurs;
        cin >> étiquette >> temoin;

        string etage;
        intquestions;
        intminutes;

        si(arriver =="NON")
        {
            étage ="CHEZ_VOUS";
            questions =1;
            minutes = c1;
        }
        sinon si(lu =="NON")
        {
            étage ="EN_DESSOUS";
            questions =2;
            minutes = c1 + c2;
        }
        sinon si(ailleurs =="ÉCHO")
        {
            étage ="EN_DESSOUS";
            questions =3;
            minutes = c1 + c2 + c3;
        }
        sinon
        {
            questions =4;
            minutes = c1 + c2 + c3 + c4;

            si(élément =="REPRODUCTION")
            {
                étage ="EN_DESSOUS";
            }
            sinon
            {
                étage ="CHEZ_VOUS";
            }
        }

        cout << nom <<" "<< étage <<" "
             << questions <<" "<< minutes <<"\n";

        si(etage =="CHEZ_VOUS")
        {
            chezVous++;
        }
        sinon
        {
            enDessous++;
        }

        totalMinutes += minutes;

        si(minutes >60)
        {
            plusUneHeurepush_back(nom);
        }
    }

    cout <<"CHEZ_VOUS"<< chezVous <<"\n";
    cout <<"EN_DESSOUS"<< enDessous <<"\n";
    cout <<"MINUTES"<< totalMinutes <<"\n";

    cout <<"PLUS_D_UNE_HEURE";

    si(plusUneHeurevide())
    {
        cout <<"AUCUN";
    }
    sinon
    {
        pour(constchaîne& nom : plusUneHeure)
        {
            cout <<" "<< nom;
        }
    }

    cout <<"\n";

    retour 0;
}