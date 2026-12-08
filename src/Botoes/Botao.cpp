#include "../../include/Botoes/Botao.hpp"

namespace Quatro_Elementos{

    namespace Botoes{

        Botao::Botao(const sf::Vector2f pos,const sf::Vector2f tam,IDs::ID ID):
        Ente(pos,tam,ID),selecionado(false){

        }

        Botao::~Botao(){

        }
        
        void Botao::setSelecionado(const bool selec){
            selecionado = selec;
        }

        bool Botao::getSelecionado(){
            return selecionado;
        }
    }
}
