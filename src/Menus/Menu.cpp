#include "../../include/Menus/Menu.hpp"

namespace Quatro_Elementos{

    namespace Menus{

        Menu::Menu(const sf::Vector2f pos, const sf::Vector2f tam,IDs::ID ID):
        Ente(pos,tam,ID){
            
        }

        Menu::~Menu(){
            if(!listaBotao.empty()){
                Botoes::Botao* aux;
                for(it = listaBotao.begin();it != listaBotao.end();it++){
                    if(*it){
                        aux = *it;
                        delete aux;
                        aux = NULL;
                    }
                }
            }
        }

        void Menu::adicionaBotao(Botoes::Botao* bot){
            if(bot != NULL){
                listaBotao.push_back(bot);
            }
            else{
                cerr<<"Nao foi possivel adicionar botao"<<endl;
            }
        }

        void Menu::inicializaIterador(){
            if(!listaBotao.empty()){
                it = listaBotao.begin();
                (*it)->setSelecionado(true);
            }
        }

        void Menu::selecionaPCima(){
            (*it)->setSelecionado(false);
            if(it == listaBotao.begin())
                it = listaBotao.end();
            it--;
            (*it)->setSelecionado(true);            
        }

        void Menu::selecionaPBaixo(){
            if (!listaBotao.empty()){
                (*it)->setSelecionado(false);
                it++;
                if (it == listaBotao.end()) {
                    it = listaBotao.begin();
                }
                (*it)->setSelecionado(true);
            }
        }

        void Menu::desenharBotoes(){
            std::list<Botoes::Botao*>::iterator aux;
            for(aux = listaBotao.begin();aux != listaBotao.end();aux++){
                if(*aux){
                    Botoes::Botao* bot = *aux;
                    bot->executar();
                }
            }   
        }
    }
}