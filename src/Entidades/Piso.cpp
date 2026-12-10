#include "../../include/Entidades/Piso.hpp"
#include "../../include/Entidades/Personagens/Jogador.hpp"

namespace Quatro_Elementos{

    namespace Entidades{
        
        Piso::Piso(const sf::Vector2f pos, const sf::Vector2f tam):
        Entidade(pos,tam,IDs::ID::piso),ajuda(false){
            textura = pGG->carregarTextura("../assets/piso.png");
            corpo.setTexture(textura);
            coolDown = 300;
        }

        Piso::~Piso(){

        }

        /*void Piso::inicializa(std::ifstream& buffer){
            Entidade::inicializa(buffer);
            buffer >> ajuda;
        }*/

        void Piso::colisao(Personagens::Personagem* pPer,sf::Vector2f ds){
            if(pPer != NULL){
                float invasaoX = fabs(ds.x);
                float invasaoY = fabs(ds.y);
                if((invasaoX < invasaoY) && (this->getID() != IDs::ID::lama)){ // colisão lateral
                    if(pPer->getPos().x < this->getPos().x){
                        pPer->setPos(sf::Vector2f((pPer->getPos().x - invasaoX),pPer->getPos().y));
                    }
                    else{
                        pPer->setPos(sf::Vector2f((pPer->getPos().x + invasaoX),pPer->getPos().y));
                    }
                }
                else{    //colisao vertical
                    if(pPer->getPos().y < this->getPos().y){  //piso
                        pPer->setPos(sf::Vector2f(pPer->getPos().x,(pPer->getPos().y - invasaoY)));
                        if(pPer->getID() == IDs::ID::jogador1){
                            Personagens::Jogador* pJog = dynamic_cast<Personagens::Jogador*>(pPer);
                            pJog->setPodePular(true);
                            ajudar(pJog);
                        }
                    }
                pPer->setVelY(0.0f);
                }
            }
        }

        void Piso::ajudar(Entidades::Personagens::Jogador* pJ){
            if((ajuda) && (pJ->getNumVida() < VIDA_JOGADOR))
                pJ->operator++();
        }

        void Piso::executar(){
            ajuda = false;
            if(coolDown < 0){
                ajuda = true;
                coolDown = 300;
            }
            coolDown--;
        }

        void Piso::salvar(){
            /*Entidade::salvarDataBuffer();
            if(buffer != nullptr){
                *buffer << ajuda << "\n";
            }*/
        }
    }
}