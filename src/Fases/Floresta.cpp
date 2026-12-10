#include "../../include/Fases/Floresta.hpp"

namespace Quatro_Elementos{

    namespace Fases{

        Floresta::Floresta():
        Fase(IDs::ID::floresta)
        {
            criarCenario();
            conectaEntidadesGC();
        }

        Floresta::~Floresta(){

        }

        void Floresta::criarFundo(){
            fundo.addCamada("../assets/Floresta/camada1.png", 0.2f);
            fundo.addCamada("../assets/Floresta/camada2.png", 0.5f);
            fundo.addCamada("../assets/Floresta/camada3.png", 1.0f);
        }

        void Floresta::criarEntidades(){
            std::ifstream arquivo;
            std::string linha;
            arquivo.open("../arquivo/floresta.txt");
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
                    else if(linha[i] == 'J'){
                        criarJogador(sf::Vector2i(i,j));
                    }
                    else{
                        criarInimigos(linha[i],sf::Vector2i(i,j));
                        criarObstaculos(linha[i],sf::Vector2i(i,j));
                    }
                }
                j++;
            }
            arquivo.close();
        }

        void Floresta::criarInimigos(char letra,const sf::Vector2i pos){
            switch(letra)
            {
                case('C'):
                {
                    criarCavaleiros(pos);
                }
                break;
                case('c'):
                {
                    /*else if (linha[i] == 'c' && contCav < maxCavaleiros && (rand() % 2 == 0)) {
                        criarCavaleiros(sf::Vector2i(i, j));
                        contCav++;
                    }*/
                }
                break;
            }
        }

        void Floresta::criarObstaculos(char letra,const sf::Vector2i pos){
            switch(letra)
            {
                case('P'):
                {
                    criarPlataformas(pos);
                }
                break;
                case('p'):
                {
                    /*else if (linha[i] == 'c' && contCav < maxCavaleiros && (rand() % 2 == 0)) {
                        criarCavaleiros(sf::Vector2i(i, j));
                        contCav++;
                    }*/
                }
                break;
            }
        }

        void Floresta::criarCavaleiros(sf::Vector2i pos){
            Entidades::Entidade* pCav = fabricaPersonagens->criarEntidade(IDs::ID::cavaleiro,
                sf::Vector2f(pos.x * TAM_TILE,pos.y * TAM_TILE),
                sf::Vector2f(70.0f,100.0f));
            Entidades::Personagens::Personagem* pAux = static_cast<Entidades::Personagens::Personagem*>(pCav);
            lista_entes.incluirEntidades(pCav);
            lista_entes.incluirEntidades(pAux->getArma());
        }

        void Floresta::criarPlataformas(sf::Vector2i pos){
            Entidades::Entidade* pPlataforma = fabricaObstaculos->criarEntidade(IDs::ID::plataforma,
                sf::Vector2f(pos.x * TAM_TILE,pos.y * TAM_TILE),
                sf::Vector2f(2 * TAM_TILE,30.0f));
            lista_entes.incluirEntidades(pPlataforma);
        }
    }
}