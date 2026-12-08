#pragma once
#include <vector>
#include <SFML/Graphics.hpp>

namespace Quatro_Elementos{

    namespace Entidades{

        class Entidade;
        class Piso;
        namespace Obstaculos{
            class Obstaculo;
        }
        namespace Personagens{
            class Personagem;
            class Inimigo;
            class Jogador;
        }
        namespace Itens{
            class Arma;
        }
    }
    namespace Listas{
        class ListaEntidades;
    }
    namespace Gerenciadores{

        class Gerenciador_Colisoes{
        private:
            std::vector<Entidades::Personagens::Jogador*>* pListaJogadores;
            std::vector<Entidades::Personagens::Inimigo*>* pListaInimigos;
            std::vector<Entidades::Obstaculos::Obstaculo*>* pListaObstaculos;
            std::vector<Entidades::Piso*>* pListaPisos;
            std::vector<Entidades::Itens::Arma*>* pListaArmas;
            
            sf::Vector2f calculaColisao(Entidades::Entidade* pE1, Entidades::Entidade* pE2);
            bool checaColisao(Entidades::Entidade* pE1, Entidades::Entidade* pE2);
            void tratarColisaoJogadorInimigo();
            void tratarColisaoPersonagemObstaculo();
            void tratarColisaoPersonagemPiso();
            void tratarColisoesPersArma();
            void tratarColisaoBordas();
        
        public:
            Gerenciador_Colisoes();
            ~Gerenciador_Colisoes();

            void conectaEntidades(Listas::ListaEntidades* LE);
            void executar();
        };
    }
}