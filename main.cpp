#include <iostream>
#include <vector>

#include <fstream>

using namespace std;
double calculer_budget_max(double retenu,double pourcentage){
    return((retenu*pourcentage)/100);
}
void afficher_menu(){
    cout<<"1.Ajouter depense"<<endl;
    cout<<"2.Afficher rapport "<<endl;
    cout<<"3.Ajouter revenu "<<endl;
    cout<<"4.Reset les donnees"<<endl;
    cout<<"5.Exit"<<endl;
}
class Categorie{
public:
    string nom_cat;
    double budget_max,depense,pourcentage;
    Categorie(string nom_cat,double pourcentage ,double budget_max,double depense){
        this->nom_cat=nom_cat;
        this->budget_max=budget_max;
        this->depense=depense;
        this->pourcentage=pourcentage;
    }
    void mise_a_jour(double montant){
        this->budget_max+=(montant*pourcentage)/100;
    }
};
bool estAlphabetique(const string &s) {
    for (char c : s) {
        if (!isalpha(c)) {
            return false;
        }
    }
    return true;
}
bool estNombreDecimal(const string &s) {
    bool pointTrouve = false;

    for (char c : s) {
        if (c == '.') {
            if (pointTrouve) return false;
            pointTrouve = true;
        }
        else if (!isdigit(c)) {
            return false;
        }
    }
    return !s.empty();
}

void saveData(const string& nom, const string& prenom, double revenu, const vector<Categorie>& tab) {
    ofstream file("data.txt");
    file << nom << endl;
    file << prenom << endl;
    file << revenu << endl;

    file << tab.size() << endl;
    for (auto &c : tab) {
        file << c.nom_cat << " " << c.pourcentage << " " << c.budget_max << " " << c.depense << endl;
    }

    file.close();
}

bool loadData(string& nom, string& prenom, double& revenu, vector<Categorie>& tab) {
    ifstream file("data.txt");
    if (!file.good()) return false;

    file >> nom;
    file >> prenom;
    file >> revenu;

    int size;
    file >> size;

    tab.clear();
    for (int i = 0; i < size; i++) {
        string nom_cat;
        double pourcentage, budget_max, depense;
        file >> nom_cat >> pourcentage >> budget_max >> depense;
        Categorie c(nom_cat, pourcentage, budget_max, depense);
        tab.push_back(c);
    }

    file.close();
    return true;
}

void resetData() {
    remove("data.txt");  // supprime le fichier
    cout << "Les donnees ont été reinitialisees avec succes !" << endl;
}


int main()
{
    int CIN,choix0,choix01;
    string nom,prenom;
    double revenu,p,somme=0;
    vector <Categorie>tab;
    //double depense_total=0;
    cout<<"Bienvenu dans le Budget Manager"<<endl;
    //
    if (loadData(nom, prenom, revenu, tab)) {
    cout << "Donnees chargees avec succes !" << endl;
    cout << "Bonjour " << nom << " " << prenom << " !" << endl;
}
else {
    cout << "Premiere utilisation !" << endl;
    //
    do {
        cout << "Entrer votre nom : ";
        cin >> nom;
        if (!estAlphabetique(nom)) {
            cout << "Nom invalide ! Il doit contenir uniquement des lettres." << endl;
        }
    } while (!estAlphabetique(nom));
    do {
        cout << "Entrer votre prenom : ";
        cin >> prenom;
        if (!estAlphabetique(prenom)) {
            cout << "Prenom invalide ! Il doit contenir uniquement des lettres." << endl;
        }
    } while (!estAlphabetique(prenom));
    string revenu_str;

    do {
        cout << "Entrer votre revenu mensuel : ";
        cin >> revenu_str;
        if (!estNombreDecimal(revenu_str)) {
            cout << "Revenu invalide ! Entrez un nombre (ex : 1500 ou 1500.75)." << endl;
        }
    } while (!estNombreDecimal(revenu_str));
    revenu = stod(revenu_str);
   // vector <Categorie>tab;
    cout<<"Voulez vous mettre un montant pour vous economies :"<<endl;
    cout<<"1.oui"<<endl;
    cout<<"2.non"<<endl;
    cin>>choix0;
    if(choix0==1){
        cout<<"1.Ajouter un pourcentage personalise "<<endl;
        cout<<"2.Ajouter un pourcentage par defaut (10%)"<<endl;
        cin>>choix01;
        if(choix01==1){
            cout<<"Donner le pourcentage :"<<endl;
            cin>>p;
            Categorie c("Economies",p,calculer_budget_max(revenu,p),0);
            tab.push_back(c);
            somme+=p;
        }
        else if(choix01==2){
            Categorie c("Economies",10,calculer_budget_max(revenu,10),0);
            tab.push_back(c);
            somme+=10;
        }
        else{
            cout<<"choix invalide !!!!"<<endl;
        }
    }

    while(true){
        int choix1;
        cout<<"Voulez vous ajouter une categorie ?"<<endl;
        cout<<"1.oui"<<endl;
        cout<<"2.non"<<endl;
        cin>>choix1;
        if(choix1==2){
            break;
        }
        else if(choix1==1)
        {
            string nom_categorie;
            double budget_max , pourcentage;
            cout<<"Donner le nom de la categorie :"<<endl;
            cin>>nom_categorie;
            do{
                cout<<"Donner le pourcentage :"<<endl;
                cin>>pourcentage;
                if(somme+pourcentage>100){

                    cout<<"Attention le pourcentage ne doit pas depasser 100"<<endl;}
            }while(somme+pourcentage>100);
            somme+=pourcentage;
            budget_max=calculer_budget_max(revenu,pourcentage);
            Categorie c(nom_categorie,pourcentage,budget_max,0);
            tab.push_back(c);
        }
        else{
            cout<<"Choix invalide !!!"<<endl;
        }
    }
    saveData(nom, prenom, revenu, tab);
    }
    while(true){
        afficher_menu();
        int choix2;
        string s;
        double montant,montant_ajoute;
        cin>>choix2;
        if(choix2==1){
            string nom_depense;
            cout<<"Donner le nom de la categorie :"<<endl;
            cin>>nom_depense;
            cout<<"Donner le montant depense :"<<endl;
            cin>>montant;
            //depense_total+=montant;
            int i=0;
            while(i<tab.size()&&tab[i].nom_cat!=nom_depense){
                    i++;
            }
            if(i==tab.size()){
                cout<<"Categorie introuvable !"<<endl;
            }else{
                tab[i].depense+=montant;
                cout<<"Ajout avec succes "<<endl;
                if(tab[i].budget_max-tab[i].depense<=10&&tab[i].budget_max-tab[i].depense>0){
                    cout<<"Attention !!! il vous reste dans la categorie "<<tab[i].nom_cat<<" moins de 10DT"<<endl;
                }
                if(tab[i].budget_max-tab[i].depense==0){
                    cout<<"Vous avez utiliser le montant total associe a la categorie "<<tab[i].nom_cat<<endl;
                    }

                }
                if(tab[i].budget_max-tab[i].depense<0){
                    cout<<"Alert !!!!!!!!! vous avez depasse le budget associe a la categorie "<<tab[i].nom_cat<<endl;
                }
            }
        else if(choix2==2){
            double depense_total;
            for(int i=0;i<tab.size();i++){
                    depense_total=0;
                    for (int i = 0; i < tab.size(); i++) {
                        depense_total += tab[i].depense;
                    }
                    if(tab[i].budget_max-tab[i].depense==0){
                            cout<<"Vous avez utiliser le montant total associe a la categorie"<<endl;
                    }
                    else if(tab[i].budget_max-tab[i].depense<0){
                        cout<<"Vous avez depasse le budget associe a la categorie "<<tab[i].nom_cat<<endl;
                    }
                    else{
                        cout<<"Pour la categorie "<<tab[i].nom_cat<<" vous avez depense "<<tab[i].depense<<" et vous reste "<<tab[i].budget_max-tab[i].depense<<endl;
            }}
            cout<<"Globalement vous avez depense "<<depense_total<<"DT"<<endl;
            if(revenu-depense_total<=0){
                cout<<"Vous avez depense tout le budget !!"<<endl;
            }
            else{
                cout<<"c'est bien, vous avez gere correctement votre budget, il vous reste "<<revenu-depense_total<<endl;
            }
            }
        else if(choix2==3){
            cout<<"Donner le montant que vous voulez ajouter :"<<endl;
            cin>>montant_ajoute;
            revenu+=montant_ajoute;
            for(int j=0;j<tab.size();j++){
                tab[j].mise_a_jour(montant_ajoute);
            }
            cout<<"Ajout effectue avec succes "<<endl;
        }
        else if (choix2 == 4) {
            cout << " ATTENTION : Cette action va effacer toutes vos donnees !" << endl;
            cout << "Etes-vous sur ? (1 = oui, 2 = non) : ";
            int confirm;
            cin >> confirm;

            if (confirm == 1) {
                resetData();
                return 0;  // exit du programme
            } else {
                cout << "Reset annule." << endl;
            }
        }
        else if (choix2 == 5) {
            cout<<"Bye Bye Budget Manager "<<endl;
            saveData(nom, prenom, revenu, tab);
            break;
        }

        //
    }
}
