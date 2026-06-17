#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <openssl/sha.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/err.h>
#include <fstream>
#include <functional> // Para std::function

// Função para calcular o hash SHA256 de uma string
std::string sha256(const std::string str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256_ctx;
    SHA256_Init(&sha256_ctx);
    SHA256_Update(&sha256_ctx, str.c_str(), str.size());
    SHA256_Final(hash, &sha256_ctx);
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

int main() {
    // Hash conhecido de key_for_rsa_public.hash (após decodificação base64 e dump hexadecimal)
    // "EuNrzTa4MgJJBcmj1zSDdPcPglCtkX/mwIdngfTAA+s=" -> decodificação base64 -> 12e36bcd36b832024905c9a3d7348374f70f8250ad917fe6c0876781f4c003eb
    const std::string hash_alvo_hex = "12e36bcd36b832024905c9a3d7348374f70f8250ad917fe6c0876781f4c003eb";
    const std::string senha_parcial = "za";

    std::string conjunto_caracteres = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    // Vamos tentar força bruta para senhas de comprimento total de 3 a 8 (comprimentos de sufixo de 1 a 6)
    // Se demorar muito, podemos precisar otimizar ou usar uma ferramenta especializada.
    for (int comprimento_sufixo = 1; comprimento_sufixo <= 6; ++comprimento_sufixo) {
        std::string sufixo(comprimento_sufixo, ' ');
        long contador = 0;
        std::function<void(int)> gerar =
            [&](int k) {
            if (k == comprimento_sufixo) {
                std::string senha_atual = senha_parcial + sufixo;
                std::string hash_atual = sha256(senha_atual);

                if (hash_atual == hash_alvo_hex) {
                    std::cout << "Senha encontrada: " << senha_atual << std::endl;
                    exit(0); // Sair assim que a senha for encontrada
                }
                contador++;
                if (contador % 1000000 == 0) { // Imprimir progresso a cada 1 milhão de tentativas
                    std::cout << "Tentados " << contador << " senhas para o comprimento do sufixo " << comprimento_sufixo << std::endl;
                }
                return;
            }
            for (char c : conjunto_caracteres) {
                sufixo[k] = c;
                gerar(k + 1);
            }
        };
        std::cout << "Tentando força bruta para o comprimento do sufixo: " << comprimento_sufixo << std::endl;
        gerar(0);
    }

    std::cout << "Senha não encontrada dentro do comprimento e conjunto de caracteres especificados." << std::endl;

    return 0;
}
