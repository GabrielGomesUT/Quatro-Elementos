#include "../../../include/Entidades/Obstaculos/Plataforma.hpp"
#include "../../../include/Entidades/Personagens/Jogador.hpp"

namespace Quatro_Elementos{
    namespace Entidades{
        namespace Obstaculos{
            Plataforma::Plataforma(const sf::Vector2f pos, const sf::Vector2f tam):Obstaculo(pos,tam,IDs::ID::plataforma),altura(pos.y){
                sf::Texture* text = pGG->carregarTextura("../assets/piso.png");
                corpo.setTexture(text);
                danoso = false;
                coolDown = 1800;
            }

            Plataforma::~Plataforma(){

            }

            /*void Plataforma::inicializa(std::ifstream& buffer){
                Obstaculo::inicializa(buffer);
                buffer >> altura;
            }*/

            void Plataforma::executar(){
                if(coolDown < 0){
                    float aleatorio = rand() % 30000;
                    if(aleatorio < altura){
                        danoso = true;
                        coolDown = 1800;
                    }
                }
                coolDown--;
                gravidade();
                antigravidade();
            }

            void Plataforma::salvar(){
                /*Obstaculo::salvarDataBuffer();
                if(buffer != nullptr){
                    *buffer << altura << "\n";
                }*/
            }

            void Plataforma::obstaculizar(Personagens::Jogador* p){
                if(danoso)
                    p->operator--();
                danoso = false;
            }
        }
    }
}