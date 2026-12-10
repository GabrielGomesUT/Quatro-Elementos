#include "../../include/Parallax/Fundo.hpp"

namespace Quatro_Elementos{

    namespace Parallax{

        Fundo::Fundo():
        Ente(sf::Vector2f(0.0f,0.0f),sf::Vector2f(0.0f,0.0f),IDs::ID::fundo),posAnteriorCamera(pGG->getCamera().getCenter())
        {

        }       
        
        Fundo::~Fundo(){
            if(!camadas.empty()){
                for(int i = 0; i < camadas.size(); i++){
                    if(camadas[i] != NULL){
                        Camada* pAux = camadas[i];
                        delete pAux;
                        pAux = NULL;
                    }
                }
            }
        }

        void Fundo::executar(){
            /*sf::Vector2f posCamera = pGG->getCamera().getCenter();
            sf::Vector2f ds = posCamera - posAnteriorCamera;
            posAnteriorCamera = posCamera;
            if(ds.x != 0.0f){
                ds.x *= 0.5f;
                for(int i = 0;i < camadas.size();i++){
                    camadas.at(i)->atualizar(ds, posCamera);
                }
            }*/
            desenharCamadas();
        }

        void Fundo::desenharCamadas(){
            for(int i = 0; i < camadas.size();i++){
                Camada* camada = camadas[i];
                camada->desenharCamada(pGG->getWindow());
            }
        }

        void Fundo::addCamada(const char* caminhoTextura, const float vel){
            Camada* camada = new Camada((sf::Vector2f)pGG->getWindow()->getSize(), 
            pGG->carregarTextura(caminhoTextura),vel);
            if(camada == NULL){
                cerr<<"Nao foi possivel criar camada"<<endl;
                exit(1);
            }
            camadas.push_back(camada);
        }

    }
}