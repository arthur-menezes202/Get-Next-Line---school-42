# 📖 Get Next Line (GNL) - Leitura de Arquivos por Linha (42 School)

[](https://github.com/arthur-menezes202/Get-Next-Line---school-42)
[](https://en.wikipedia.org/wiki/C_\(programming_language\))
[](https://www.42sp.org.br/)

## 📝 Visão Geral do Projeto

**Get Next Line (GNL)** é um projeto que consiste em desenvolver uma função que lê, de forma eficiente e segura, uma linha de um *file descriptor* (FD) fornecido, terminando no caractere de quebra de linha (`\n`) ou no final do arquivo (EOF).

A função deve ser capaz de lidar com a leitura de arquivos grandes, gerenciar *buffers* e garantir que os dados lidos, mas não utilizados na linha atual, sejam preservados para a próxima chamada.

## 🎯 Objetivo de Aprendizagem

O desenvolvimento do GNL é focado em:

  * **Gerenciamento de *Buffers*:** Otimização do processo de leitura para minimizar chamadas de sistema (`read`), armazenando dados em um *buffer* estático para uso posterior.
  * **Memória Estática:** Utilização inteligente de variáveis estáticas para reter o estado de leitura entre chamadas sucessivas à função.
  * **Manipulação de Arquivos e FDs:** Compreensão do conceito de *File Descriptor* e como o sistema operacional lida com entrada/saída (I/O).
  * **Alocação Dinâmica:** Uso rigoroso e seguro de alocação de memória para retornar a *string* da linha lida.

## ✨ Bônus Implementado: Leitura de Múltiplos FDs

A implementação desta versão inclui a parte bônus, permitindo que a função `get_next_line` leia de **vários *file descriptors* (FDs) de forma independente** e simultânea.

Isso demonstra proficiência em:

  * **Estruturas de Dados:** Uso de estruturas de dados (como *arrays* ou listas ligadas de *buffers*) para armazenar o estado de leitura (o 'resto') de **cada FD ativo**, sem misturar os dados.
  * **Independência de Leitura:** A função mantém a capacidade de pausar a leitura de um FD, ler de outro, e retomar a leitura do primeiro FD exatamente onde parou.

## ⚙️ Instalação e Uso

### Compilação

Para compilar o `get_next_line` e criar a biblioteca estática (`libgnl.a`), use o `make` no diretório raiz:

```bash
git clone https://github.com/arthur-menezes202/Get-Next-Line---school-42.git
cd Get-Next-Line---school-42
make
```

### Prototipagem da Função

A função principal está definida da seguinte forma:

```c
char *get_next_line(int fd);
```

| Argumento | Descrição |
| :--- | :--- |
| `fd` | O *file descriptor* (FD) de onde a leitura será feita. |

### Valores de Retorno

| Retorno | Condição |
| :--- | :--- |
| **Linha Lida** | Se uma linha foi lida com sucesso (incluindo o `\n`, se presente). |
| **`NULL`** | Em caso de erro (FD inválido) ou se a leitura chegou ao fim do arquivo (EOF) sem bytes restantes. |

## 🧑‍💻 Autor

| [](https://www.google.com/search?q=https://github.com/arthur-menezes202) | **Arthur Menezes** |
| :---: | :--- |
| | **Perfil GitHub:** [@arthur-menezes202](https://www.google.com/search?q=https://github.com/arthur-menezes202) |
| | **School 42:** armeneze |
