#pragma once
#include "../Ente.hpp"
#define GRAVIDADE 0.25f

namespace Quatro_Elementos{

    namespace Entidades{

        class Entidade:public Ente{
        protected:
            float x;
            float y;
            bool ativo;
            int coolDown;
            sf::Vector2f vel;
            //static std::ostream* buffer;
            //void salvarDataBuffer();    // codigo adaptado dos videos do monitor Giovane Limas Salvi
            //void inicializa(std::ifstream& buffer);
        public:
            Entidade(const sf::Vector2f pos,const sf::Vector2f tam,IDs::ID ID);
            virtual ~Entidade();
            static void setBuffer(std::ostream* pBuffer);
            sf::Vector2f getPos() const;
            void setPos(sf::Vector2f Pos);
            sf::Vector2f getTam() const;
            void setTam(sf::Vector2f Tam);
            void setAtivo(const bool Ativo);
            void setVelY(float Vely);
            void setVelX(float Velx);
            sf::Vector2f getVel();
            bool getAtivo();
            void gravidade();
            void antigravidade();
            virtual void executar() = 0;
            virtual void salvar() = 0;
        };
    }   
}

