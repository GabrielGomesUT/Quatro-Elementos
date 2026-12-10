#include "../../include/Parallax/Camada.hpp"

namespace Quatro_Elementos{

    namespace Parallax{

        Camada::Camada(const sf::Vector2f TamJanela, sf::Texture* Textura, const float Vel):
        tamJanela(TamJanela),textura(Textura),vel(Vel),dimensao(0,0,0,0)
        {
            dimensao.width = -abs(textura->getSize().x);
            dimensao.height = textura->getSize().y;
            dimensao.left = textura->getSize().x;

            fundo.setSize(tamJanela);
            fundo.setTexture(textura);
            fundo.setPosition(0.0f,0.0f);

            fundoAux.setSize(tamJanela);
            fundoAux.setTexture(textura);
            fundoAux.setPosition(tamJanela.x, 0.0f);
        }

        Camada::~Camada(){

        }

        void Camada::trocarTextura(){
            sf::RectangleShape trocar = fundo;
            fundo = fundoAux;
            fundoAux = trocar;
        }

        void Camada::desenharCamada(sf::RenderWindow* window){
            window->draw(fundo);
            if(vel != 0.0f){
                window->draw(fundoAux);
            }
        }

        void Camada::atualizar(const sf::Vector2f ds, const sf::Vector2f posCameraAtual){
            const float posDireita = posCameraAtual.x + tamJanela.x / 2.0f;
            const float posEsquerda = posCameraAtual.x - tamJanela.x / 2.0f;

            if(vel != 0.0f){
                const sf::Vector2f posFundo = fundo.getPosition();
                const sf::Vector2f posFundoAux = fundoAux.getPosition();

                fundo.move(ds.x * -vel,0.0f);
                fundoAux.move(ds.x * -vel,0.0f);

                if(ds.x > 0.0f){    //camera indo para a direita
                    if(posFundo.x + tamJanela.x < posEsquerda){
                        trocarTextura();
                        fundo.setPosition(posEsquerda,0.0f);
                        fundoAux.setPosition(posDireita,0.0f);
                    }
                }
                else{   //camera indo para a esquerda
                    if(posFundo.x > posEsquerda){
                        trocarTextura();
                        fundo.setPosition(posEsquerda - tamJanela.x, 0.0f);
                        fundoAux.setPosition(posEsquerda, 0.0f);
                    }
                }
            }
            else{
                fundo.setPosition(posEsquerda, 0.0f);
            }
        }

    }
}