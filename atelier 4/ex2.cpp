#include<iostream>
#include<string>
#include<vector>
using namespace std ;
class Client{
    private:
    string nom;
    string CIN;
    int id;
    public:
    Client(string nom , string CIN , int id){
        this->nom= nom;
        this->CIN = CIN;
        this->id = id;
    }
    friend class Banque;

    void afficherClient() const {
        cout << "Client: " << nom << " | CIN: " << CIN << " | ID: " << id << endl;
    }   

};
class CompteBancaire{
    private:
    string codeSecret;
    string numCompt;
    double solde;
    Client* proprietaire;
    public:
    CompteBancaire(string CodeSecret , string numCompt , double solde, Client* c){
        this->codeSecret = CodeSecret;
        this->numCompt = numCompt;
        this->solde = solde;
        this->proprietaire = c;
    }
    void deposer(double montant) { 
        solde += montant; 
    }
    bool retirer(double montant) {
        if (montant <= solde) {
            solde -= montant;
            return true;
        }
        return false;
    }
    friend class AgentBancaire;
    friend class Banque;


    
};
class AgentBancaire{
    private:
    string nomAgent;
    int idAgent;

    public:
    AgentBancaire(string nomAgent, int idAgent){
        this->nomAgent= nomAgent;
        this->idAgent = idAgent;
    }
    

    void consulterCodeSecret(const CompteBancaire& compte) {
        cout << "Agent " << nomAgent
             << " consulte le code secret du compte "
             << compte.numCompt << ": "
             << compte.codeSecret << endl;
    }
    void transfer(CompteBancaire& source , CompteBancaire& destination, double montant){
        if(source.solde >= montant ){
            source.solde-=montant;
            destination.solde+=montant;
            cout<<"transfer de "<<montant<<" a ete effectuer."<<endl;
        }else{
            cout<<"votre solde est insuffisent pour effectuer le transfer."<<endl;
        }
    }
    
};
class Banque{
    private:
    string nomBanque;
    vector<Client> clients;
    vector<CompteBancaire> comptes;
    public:
    Banque(string nomBanque){
        this->nomBanque= nomBanque;
    }
    void ajouterClient(Client& c){
        clients.push_back(c);

    }
    void ajouterCompte(CompteBancaire& c){
        comptes.push_back(c);

    }
    Client* getClient(int index) {
        if (index >= 0 && index < clients.size())
            return &clients[index];
        return nullptr;
    }
    void afficherAuditInterne() {
        cout << "\n===== RAPPORT D’AUDIT INTERNE (" << nomBanque << ") =====" << endl;
        for (const auto& compte : comptes) {
            cout << "Compte: " << compte.numCompt
                 << " | Solde: " << compte.solde
                 << " | Code secret: " << compte.codeSecret
                 << " | Client: " << compte.proprietaire->nom << endl;
        }
        cout << "======================================================\n";
    }
};

int main(){
    Banque b("CIH BANQUE");

    Client c1("houssam","AA112233",1);
    Client c2("barry","BB112233",2);

    b.ajouterClient(c1);
    b.ajouterClient(c2);

    Client* client1 = b.getClient(0);
    Client* client2 = b.getClient(1);
    
    CompteBancaire compte1("1234", "C001", 5000, client1);
    CompteBancaire compte2("5678", "C002", 3000, client2);

    b.ajouterCompte(compte1);
    b.ajouterCompte(compte2);

    AgentBancaire agent("patrick bateman", 100);

    compte1.deposer(1500);
    compte2.retirer(800);
    agent.transfer(compte1, compte2, 2000);
    agent.consulterCodeSecret(compte1);

    b.afficherAuditInterne();

    return 0;
};






