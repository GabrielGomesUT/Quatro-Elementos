#include "../../../include/Entidades/Obstaculos/Obstaculo.hpp"
#include "../../../include/Entidades/Personagens/Jogador.hpp"
#include "../../../include/Entidades/Personagens/Inimigo.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Obstaculos{

            Obstaculo::Obstaculo(const sf::Vector2f pos, const sf::Vector2f tam,IDs::ID ID):
            Entidade(pos,tam,ID),danoso(false),textura()
            {

            }

            Obstaculo::~Obstaculo(){

            }

            /*void Obstaculo::inicializa(std::ifstream& buffer){
                Entidade::inicializa(buffer);
                buffer >> danoso;
            }

            void Obstaculo::salvarDataBuffer(){
                Entidade::salvarDataBuffer();
                if(buffer != nullptr){
                    *buffer << danoso << " ";
                }
            }*/


            void Obstaculo::colisao(Personagens::Jogador* pJ,sf::Vector2f ds){
                if(pJ != NULL){
                    float invasaoX = fabs(ds.x);
                    float invasaoY = fabs(ds.y);
                    if((invasaoX < invasaoY) && (this->getID() != IDs::ID::lama)){ // colisão lateral
                        if(pJ->getPos().x < this->getPos().x){
                            pJ->setPos(sf::Vector2f((pJ->getPos().x - invasaoX),pJ->getPos().y));
                        }
                        else{
                            pJ->setPos(sf::Vector2f((pJ->getPos().x + invasaoX),pJ->getPos().y));
                        }
                    }
                    else{    //colisao vertical
                        if(pJ->getPos().y < this->getPos().y){  //piso
                            pJ->setPos(sf::Vector2f(pJ->getPos().x,(pJ->getPos().y - invasaoY)));
                            pJ->setPodePular(true);
                            this->obstaculizar(pJ);
                        }
                        else  //teto
                            pJ->setPos(sf::Vector2f(pJ->getPos().x,(pJ->getPos().y)+ invasaoY));
                        pJ->setVelY(0.0f);
                    }
                }
            }

            void Obstaculo::colisao(Personagens::Inimigo* pI,sf::Vector2f ds){
                if(pI != NULL){
                    float invasaoX = fabs(ds.x);
                    float invasaoY = fabs(ds.y);
                    if((invasaoX < invasaoY) && (this->getID() != IDs::ID::lama)){ // colisão lateral
                        if(pI->getPos().x < this->getPos().x){
                            pI->setPos(sf::Vector2f((pI->getPos().x - invasaoX),pI->getPos().y));
                        }
                        else{
                            pI->setPos(sf::Vector2f((pI->getPos().x + invasaoX),pI->getPos().y));
                        }
                    }
                    else{    //colisao vertical
                        if(pI->getPos().y < this->getPos().y){  //piso
                            pI->setPos(sf::Vector2f(pI->getPos().x,(pI->getPos().y - invasaoY)));
                            pI->setVelY(0.0f);
                        }
                        else  //teto
                            pI->setPos(sf::Vector2f(pI->getPos().x,(pI->getPos().y)+ invasaoY));
                    }
                }
            }
        }
    }
}