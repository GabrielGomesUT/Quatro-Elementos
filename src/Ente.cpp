#include "../include/Ente.hpp"

namespace Quatro_Elementos{

    Gerenciadores::Gerenciador_Grafico* Ente::pGG(Gerenciadores::Gerenciador_Grafico::getGerenciadorGrafico());

    Ente::Ente(const sf::Vector2f pos,const sf::Vector2f tam,IDs::ID ID):id(ID),corpo(sf::RectangleShape(tam)){
        corpo.setPosition(pos);
    }

    Ente::~Ente(){

    }

    void Ente::desenhar(){
        if(pGG != NULL)
            pGG->desenharEnte(this);
        else
            cerr<<"Erro: ponteiro para GerenciadorGrafico nulo." <<endl;
    }

    void Ente::setGG(Gerenciadores::Gerenciador_Grafico* pG){
        pGG = pG;
    }

    IDs::ID Ente::getID(){
        return id;
    }

    sf::RectangleShape Ente::getSprite() const{
        return corpo;
    }
}
