# Sistema de Cadastro de Clientes em C

Projeto desenvolvido para a disciplina de Técnicas de Programação.

O sistema implementa um CRUD (Create, Read, Update e Delete) de clientes utilizando manipulação de arquivos para persistência dos dados, sem o uso de banco de dados.

## Funcionalidades

- Cadastrar clientes
- Listar todos os clientes
- Buscar cliente por CPF
- Alterar dados de um cliente
- Excluir cliente
- Validação para impedir CPF duplicado

## Dados armazenados

Cada cliente possui as seguintes informações:

- CPF
- Nome
- Telefone
- E-mail
- Limite de compras

Os dados são armazenados em um arquivo de texto (`clientes.txt`), permitindo que permaneçam disponíveis mesmo após o encerramento do programa.

## Tecnologias utilizadas

- Linguagem C
- Structs
- Manipulação de arquivos
- Funções
- Condicionais
- Estruturas de repetição

## Conceitos aplicados

Durante o desenvolvimento deste projeto foram utilizados conceitos como:

- Programação estruturada
- Modularização através de funções
- Estruturas (`struct`)
- Manipulação de arquivos em C
- Busca sequencial
- Atualização de registros utilizando arquivo temporário
- Validação de entrada
- Persistência de dados
