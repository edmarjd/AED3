# (edmar) comecei criando um arquivo cpp para descriptografar os arquivos.
# (edmar) Instalei o hascat do notebook (em paralelo com o codigo).
# (edmar) Para saber qual o tipo de HASH rodei: edmar@pop-os:~$ echo -n "EuNrzTa4MgJJBcmj1zSDdPcPglCtkX/mwIdngfTAA+s=" |   base64 -d | xxd -p -c 64
# 12e36bcd36b832024905c9a3d7348374f70f8250ad917fe6c0876781f4c003eb, logo é uma Shah256

# (EDMAR) Sabendo que é um shah-256 testei todas conbinações até 6 caracteres (só letras minusculas e números) e não bateu: hashcat -m 1400 -a 3 12e36bcd36b832024905c9a3d7348374f70f8250ad917fe6c0876781f4c003eb "za?a?a?a?a?a" --increment

# (Edmar)  Aumentei para 10 caracteres de letras Maiusculas, mimusculas e letras mas mesmo assim não foi : hashcat -m 1400 -a 3 12e36bcd36b832024905c9a3d7348374f70f8250ad917fe6c0876781f4c003eb "za?1?1?1?1?1?1?1?1" -1 ?l?u?d --increment -O -w 3

# (EDMAR) baixei a maior lista de senhas reais do mundo (rockyou)

# (EDMAR) 