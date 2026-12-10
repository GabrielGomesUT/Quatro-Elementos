#include "../../include/Estados/EstadoJogar.hpp"
#include "../../include/Fases/Floresta.hpp"

namespace Quatro_Elementos{

    namespace Estados{

        EstadoJogar::EstadoJogar(IDs::ID ID):
        Estado(ID),pFase(NULL){
            criarFase();
        }

        EstadoJogar::~EstadoJogar(){
            if(pFase != NULL){
                delete pFase;
                pFase = NULL;
            }
        }

        void EstadoJogar::criarFase(){
            if(this->getID() == IDs::ID::floresta){
                if(pFase != NULL){
                    delete pFase;
                }
                pFase = new Fases::Floresta();
            }
            else if (this->getID() == IDs::ID::inferno){
                if(pFase != NULL){
                    delete pFase;
                }
                //pFase = new Fases::Castelo();
            }
        }

        Fases::Fase* EstadoJogar::getFase(){
            return pFase;
        }

        void EstadoJogar::executar(){
            pFase->executar();
        }
    }
}