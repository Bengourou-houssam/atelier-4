#include<iostream>
#include<string>
#include<vector>
using namespace std ;

class Ressource{
    protected:
    int id;
    string titre;
    string auteur;
    int annee;
    public:
       Ressource(int id,string titre, string auteur, int annee){
        this->id = id;
        this->titre = titre;
        this->auteur = auteur;
        this->annee = annee;
       }

    virtual void afficherInfos(){
        cout<<"id :"<<id<<endl;
        cout<<"titre :"<<titre<<endl;
        cout<<"auteur :"<<auteur<<endl;
        cout<<"anne :"<<annee<<endl;
    }
    virtual void telecharger() {
        cout<<"le "<<titre<<" est telecharger!"<<endl;
    }
    int getid()const{
        return id ;
    }
    string gettitre()const{
        return titre ;
    }
    string getauteur()const{
        return auteur ;
    }
    int getannee()const{
        return annee ;
    }

    bool operator ==(Ressource& r){
        return this->id == r.id;
    }

    virtual ~Ressource() {

    }

};
class Telechargeable{
    public:
    void telecharger(){
        cout<<"telehargment via telechargeable.."<<endl;
    }
    void afficherMessage(){
        cout<<"cette ressource peut etre telecharger."<<endl;
    }
};



class Livre : public Ressource , public Telechargeable {
    private:
    int nbpages;
    public:
    Livre(int id,string titre, string auteur, int annee, int nbpages): Ressource(id, titre, auteur, annee){
        this->nbpages = nbpages;
       }

       void afficherInfos(){
        cout<<"[Livre]";
        Ressource::afficherInfos();
        cout<<"Nombre de pages :"<<nbpages<<endl;
       }
       void telecharger(){
        cout<<"le livre "<<titre<<" est telecharger!"<<endl;
       }

};
class Video : public Ressource ,public Telechargeable{
    private:
    double duree;

    public:
    Video(int id,string titre, string auteur, int annee, double duree): Ressource(id, titre, auteur, annee){
        this->duree = duree;
       }

       void afficherInfos(){
        cout<<"[Video]";
        Ressource::afficherInfos();
        cout<<"la duree de video :"<<duree<<endl;
       }
       void telecharger(){
        cout<<"la video "<<titre<<" est telecharger!"<<endl;
       }

};
class Magazine : public Ressource ,public Telechargeable {
    private:
    int numero;
    public:
    Magazine(int id,string titre, string auteur, int annee, int numero): Ressource(id, titre, auteur, annee){
        this->numero = numero;
       }

       void afficherInfos(){
        cout<<"[Magazine]";
        Ressource::afficherInfos();
        cout<<"Numero :"<<numero<<endl;
       }
       void telecharger(){
        cout<<"la Magazine "<<titre<<" est telecharger!"<<endl;
       }

};

class Mediatheque{
    private:
    vector<Ressource* > ressources ;
    public:
    void ajouterResssource(Ressource* r){
        ressources.push_back(r);
    }
    void afficherToutes(){
        cout << "\n--- Liste des ressources ---\n";
        for (auto r : ressources)
            r->afficherInfos();
    }
    void rechercher(string titre) {
        cout << "\nRecherche par titre : " << titre << endl;
        for (auto r : ressources)
            if (r->gettitre() == titre)
                r->afficherInfos();
    }
    void rechercher(int annee) const {
        cout << "\nRecherche par année : " << annee << endl;
        for (auto r : ressources)
            if (r->getannee() == annee)
                r->afficherInfos();
    }
    void rechercher(string auteur, int annee) const {
        cout << "\nRecherche par auteur et année : " << auteur << ", " << annee << endl;
        for (auto r : ressources)
            if (r->getauteur() == auteur && r->getannee() == annee)
                r->afficherInfos();
    }




};



int main(){
    Mediatheque m;

    Livre* l1 = new Livre(1, "Les Misérables", "Victor Hugo", 1862, 1488);
    Magazine* m1 = new Magazine(2, "Science & Vie", "Rédaction S&V", 2023, 1250);
    Video* v1 = new Video(3, "Inception", "Christopher Nolan", 2010, 148);

    m.ajouterResssource(l1);
    m.ajouterResssource(m1);
    m.ajouterResssource(v1);

    m.afficherToutes();

    cout<<"\n==test de telechargement==\n";
    l1->telecharger();
    m1->telecharger();
    v1->telecharger();

    cout << "\n=== Test des recherches ===\n";
    m.rechercher("Les Misérables");
    m.rechercher(2010);
    m.rechercher("Victor Hugo", 1862);

    cout<<"\n==test operator ==\n";
    Livre l2(1,"livre 2","auteur 2",200,250);
    if (*l1 == l2)
        cout << "Les deux ressources ont le même ID.\n";
    else
        cout << "Les ressources sont différentes.\n";


    return 0;
}