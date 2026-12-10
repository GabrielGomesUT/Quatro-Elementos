#pragma once
#include "../Entidade.hpp"

namespace Quatro_Elementos{

    namespace Entidades{

        namespace Personagens{
            class Personagem;
        }

        namespace Itens{

            class Arma:public Entidade{
            private:
                float dano;
                Personagens::Personagem* pPersonagem;
            public:
                Arma(const IDs::ID ID, Personagens::Personagem* pPers = NULL);
                ~Arma();
                void setPersonagem(Personagens::Personagem* pPers);
                Personagens::Personagem* getPersonagem() const;
                void ativar(const sf::Vector2f posAtaque);
                void desativar();
                void setDano(const float dano);
                const float getDano() const;
                void colidir(Personagens::Personagem* pPers);
                void executar();
                void salvar();
            };
        }
    }
}   