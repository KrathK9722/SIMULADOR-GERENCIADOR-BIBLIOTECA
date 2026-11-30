# Sistema de Gestão de Biblioteca (C)

Sistema em console para controlar o acervo, os usuários e os empréstimos de uma biblioteca, feito em grupo no curso Técnico em Desenvolvimento de Sistemas do SENAI.

**Equipe de 4 pessoas** · cerca de 1.200 linhas · **88 commits** organização do trabalho do time no GitHub com branches por funcionalidade, pull requests e merges.

## Módulos

| Módulo | O que faz |
| --- | --- |
| Livros | Cadastro com código, título, autor, categoria, ano, quantidade total e disponível. Listagem, busca, alteração campo a campo e exclusão |
| Usuários | Cadastro com nome, telefone e e-mail. Listagem, busca, alteração e exclusão |
| Empréstimos | Empréstimo e devolução, atualizando a quantidade disponível do livro e o livro emprestado ao usuário |
| Relatórios | Livros disponíveis e livros emprestados |

Os dados ficam em vetores de structs. A exclusão marca a posição como livre, e ela é reaproveitada no próximo cadastro.

## Como rodar

```sh
gcc CodigoPricipal/atividade.c -o biblioteca
./biblioteca
```

O programa foi feito para o terminal do Windows.

## Próximo passo

Salvar os dados em arquivo, para que não se percam ao fechar o programa.

## Tecnologias

C, Git e GitHub Desktop (trabalho em equipe com branches e pull requests).

---

Arthur Henrique Kochan · [GitHub](https://github.com/KrathK9722)

Lucas Goulart Colaborador · [GitHub](https://github.com/lucasgoulart-webdev)

Arthur Rezini Colaborador · [GitHub](https://github.com/KrathK9722)

Arthur Ferreira Colaborador · [GitHub](https://github.com/KrathK9722)




---


**QUADRO DE COLABORAÇÃO NO DESENVOLVIMENTO DO PROJETO**
<img width="916" height="477" alt="image" src="https://github.com/user-attachments/assets/228e4228-a2d4-41e7-a419-736c5bd973b6" />
