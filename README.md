## 🛠️ Sistema de Oficina

Sistema simples de gerenciamento para uma oficina, desenvolvido em C.
Permite controle de clientes, serviços, peças e emissão de relatórios.
Os dados são armazenados em arquivos .txt.

---

## 📌 Funcionalidades

👥 Clientes

Cadastrar cliente

Listar clientes

Buscar cliente

Remover cliente

---

🧰 Serviços

Registrar novo serviço

Atualizar status do serviço

Listar serviços

Remover serviço

🔩 Peças

Cadastrar peça

Listar peças

Remover peça

---

📊 Relatórios

Serviços prontos para retirada

Peças com estoque baixo (< 5)

---

📁 Arquivos utilizados

O sistema salva e lê dados automaticamente dos arquivos:

clientes.txt
servicos.txt
pecas.txt


Eles são criados automaticamente caso não existam

## Requisitos

1. VS Code + Extensão C/C++ (Microsoft)

No VS Code:
Extensions → “C/C++” (by Microsoft)
Essa extensão habilita a compilação

2. MinGW (gcc)

Necessário para compilar código em C no Windows.

3. Adicionar o MinGW ao PATH

## ▶️ Como executar no VS Code

Este projeto utiliza um tasks.json que compila o código automaticamente quando o arquivo é salvo ou quando a extensão do C/C++ detecta mudanças.

Para rodar o programa basta executar o arquivo compilado pelo terminal:

1. Abra o terminal integrado do VS Code
Ctrl + `

2. Execute o programa
./main.exe

Nenhum comando de compilação manual é necessário.

---

## 🧭 Menu do Sistema
=== SISTEMA DE OFICINA ===
1 - Cadastrar cliente
2 - Listar clientes
3 - Buscar cliente
4 - Remover cliente
5 - Registrar servico
6 - Atualizar status
7 - Listar servicos
8 - Remover servico
9 - Cadastrar peca
10 - Listar pecas
11 - Remover peca
12 - Relatorio (Pronto para retirada)
13 - Relatorio (Estoque baixo)
0 - Sair


Digite o número da opção desejada.