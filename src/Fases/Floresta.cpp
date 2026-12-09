#include "../../include/Fases/Floresta.hpp"

namespace Quatro_Elementos{

    namespace Fases{

        Floresta::Floresta():
        Fase(IDs::ID::floresta)
        {
            criarFundo();
            criarCenario();
        }

        Floresta::~Floresta(){

        }

        void Floresta::criarInimigos(){
            std::ifstream arquivo;
            std::string linha;
            arquivo.open("../../arquivos/floresta.txt");
            if(!arquivo.is_open()){
                cerr<<"Error: nao foi possivel abrir floresta.txt"<<endl;
                exit(1);
            }
            int j = 0;
            while(std::getline(arquivo,linha)){
                for(int i = 0; i < linha.size() ; i++){
                    if(linha[i] == 'J'){
                        criarJogador(sf::Vector2i(i,j));
                    }
                    else if(linha[i] == 'C'){
                        criarCavaleiros(sf::Vector2i(i,j));
                    }
                    /*else if (linha[i] == 'c' && contCav < maxCavaleiros && (rand() % 2 == 0)) {
                        criarCavaleiros(sf::Vector2i(i, j));
                        contCav++;
                    }
                    else if (linha[i] == 'z' && contZum < maxZumbis && (rand() % 2 == 0)) {
                        criarZumbis(sf::Vector2i(i, j));
                        contZum++;
                    }*/
                }
            }
        }

        void Floresta::criarObstaculos(){
            std::ifstream arquivo;
            std::string linha;
            arquivo.open("../../arquivos/floresta.txt");
            if(!arquivo.is_open()){
                cerr<<"Error: nao foi possivel abrir floresta.txt"<<endl;
                exit(1);
            }
            int j = 0;
            while(std::getline(arquivo,linha)){
                for(int i = 0; i < linha.size() ; i++){
                    if(linha[i] == '#'){
                        criarPiso(sf::Vector2i(i,j));
                    }
                    else if(linha[i] == 'P'){
                        criarPlataformas(sf::Vector2i(i,j));
                    }
                    /*else if (linha[i] == 'c' && contCav < maxCavaleiros && (rand() % 2 == 0)) {
                        criarCavaleiros(sf::Vector2i(i, j));
                        contCav++;
                    }
                    else if (linha[i] == 'z' && contZum < maxZumbis && (rand() % 2 == 0)) {
                        criarZumbis(sf::Vector2i(i, j));
                        contZum++;
                    }*/
                }
            }
        }

        void Floresta::criarCavaleiros(sf::Vector2i pos){
            Entidades::Entidade* pCav = fabricaPersonagens->criarEntidade(IDs::ID::cavaleiro,
                sf::Vector2f(pos.x * TAM_TILE,pos.y * TAM_TILE),
                sf::Vector2f(50.0f,60.0f));
            //Entidades::Entidade* pArma = fabricaEntidades->criarArma(IDs::ID::ArmaInimigo);
            lista_entes.incluirEntidades(pCav);
            //lista_entes.incluirEntidades(pArma);
        }

        void Floresta::criarPlataformas(sf::Vector2i pos){
            Entidades::Entidade* pPlataforma = fabricaObstaculos->criarEntidade(IDs::ID::plataforma,
                sf::Vector2f(pos.x * TAM_TILE,pos.y * TAM_TILE),
                sf::Vector2f(2 * TAM_TILE,30.0f));
            lista_entes.incluirEntidades(pPlataforma);
        }
    }
}