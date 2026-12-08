#include "../../include/Estados/EstadoJogar.hpp"

namespace Quatro_Elementos{

    namespace Estados{

        EstadoJogar::EstadoJogar(IDs::ID ID):
        Estado(ID),pFase(NULL){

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
                //pFase = new Fases::Cidade_Medieval();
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