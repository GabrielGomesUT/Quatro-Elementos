#include "../../include/Gerenciadores/GerenciadorEstados.hpp"
#include "../../include/Gerenciadores/GerenciadorGrafico.hpp"
#include "../../include/Fabricas/FabricaEstadoJogar.hpp"
#include "../../include/Fabricas/FabricaEstadoMenu.hpp"
#include <iostream>
using namespace std;

namespace Quatro_Elementos{

    namespace Gerenciadores{

        Gerenciador_Estados* Gerenciador_Estados::pEstado = NULL;

        Gerenciador_Estados::Gerenciador_Estados():
        pilhaEstados(),fabricaEstadoJogar(NULL),fabricaEstadoMenu(NULL)
        {
            fabricaEstadoJogar = new Fabricas::FabricaEstadoJogar();
            fabricaEstadoMenu = new Fabricas::FabricaEstadoMenu();
        }

        Gerenciador_Estados::~Gerenciador_Estados(){
            while(!pilhaEstados.empty()){
                delete(pilhaEstados.top());
                pilhaEstados.top() = NULL;
                pilhaEstados.pop();
            }

            if(pEstado != NULL){
                pEstado = NULL;
            }

            if(fabricaEstadoJogar != NULL){
                delete fabricaEstadoJogar;
                fabricaEstadoJogar = NULL;
            }
            if(fabricaEstadoMenu != NULL){
                delete fabricaEstadoMenu;
                fabricaEstadoMenu = NULL;
            }
        }
        
        Gerenciador_Estados* Gerenciador_Estados::getGerenciadorEstados(){
            if(pEstado == NULL)
                pEstado = new Gerenciador_Estados();
            return pEstado;
        }        
        
        void Gerenciador_Estados::adicionarEstado(IDs::ID ID){
            Estados::Estado* estado = NULL;
            if(ID == IDs::ID::floresta || ID == IDs::ID::inferno){
                estado = fabricaEstadoJogar->criarEstado(ID);
            }
            else if((ID == IDs::ID::menuPrincipal) || (ID == IDs::ID::menuPause) || (ID== IDs::ID::menuFim) || (ID== IDs::ID::menuColocacao) || (ID == IDs::ID::menuCarregarSave)){
                estado = fabricaEstadoMenu->criarEstado(ID);
            }

            if(estado == NULL){
                cerr<<"Error ao adicionar Estado"<<endl;
                exit(1);
            }
            pilhaEstados.push(estado);
        }

        void Gerenciador_Estados::removerEstado(){
            if(!pilhaEstados.empty()){
                Estados::Estado* pAux = pilhaEstados.top();
                pilhaEstados.pop();
                if (pAux != NULL) {
                    delete pAux;
                    pAux = NULL;
                }
            }

            if(pilhaEstados.empty()){
                Gerenciador_Grafico* pG = pG->getGerenciadorGrafico();
                pG->closeWindow();
            }
        }

        void Gerenciador_Estados::trocarEstado(IDs::ID ID){
            removerEstado();
            adicionarEstado(ID);
        }

        Estados::Estado* Gerenciador_Estados::getEstadoAtual(){
            if(!pilhaEstados.empty())
                return pilhaEstados.top();
            return NULL;
        }

        void Gerenciador_Estados::executar(){
            if(!pilhaEstados.empty())
                pilhaEstados.top()->executar();
        }
    }
}