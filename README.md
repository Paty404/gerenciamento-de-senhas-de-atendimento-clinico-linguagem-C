# Sistema de Gerenciamento de Senhas de Atendimento Clínico

## Objetivo do sistema

Aplicação de terminal, em linguagem C, para organizar a triagem e as filas de atendimento de uma clínica de especialidades médicas. Ela cadastra pacientes, classifica cada um conforme as regras de prioridade da atividade, emite senhas e controla a ordem de chamada.

> As categorias e faixas etárias são **regras didáticas** do sistema. Não reproduzem integralmente a legislação de atendimento prioritário nem uma classificação médica de risco. A urgência por idade **não substitui avaliação clínica**: é apenas uma regra de programação desta prova.

## Funcionalidades

- Cadastro de vários pacientes na mesma execução: gênero, idade, gestação (perguntada para o gênero feminino), lactação, necessidade especial e obesidade.
- Classificação automática e emissão de senha, com numeração independente por categoria.
- Consulta da próxima senha, sem retirá-la da fila.
- Registro de chamada: a senha sai da fila e passa a estar em atendimento.
- Identificação da senha em atendimento, com os dados informados no cadastro.
- Finalização do atendimento, com indicação da próxima senha da fila atualizada.
- Painel com a senha chamada, sua categoria, as senhas em espera e a quantidade por categoria.
- Validação das entradas e tratamento de operações inválidas.

### Regras de classificação

| Senha | Categoria | Condição |
|---|---|---|
| U001, U002... | Urgente | Idade superior a 80 anos (81 ou mais, em anos completos) |
| P001, P002... | Preferencial | Gestante, lactante, necessidade especial, obesidade, mulher com 60 anos ou mais ou homem com 65 anos ou mais |
| N001, N002... | Normal | Nenhuma condição de prioridade |

A categoria Urgente é testada primeiro. A ordem de chamada é **Urgente → Preferencial → Normal** e, dentro de cada categoria, vale a ordem de emissão (FIFO). Uma senha chamada nunca volta à fila.

## Procedimentos de compilação

É necessário um compilador C compatível com C99, como o GCC. Na pasta do projeto, execute:

**Linux ou macOS**

```bash
gcc -std=c99 -Wall -Wextra -Wpedantic main.c menu.c entrada.c paciente.c senha.c fila.c atendimento.c painel.c -o clinica
```

**Windows (com GCC instalado, por exemplo pelo MinGW-w64)**

```bash
gcc -std=c99 -Wall -Wextra -Wpedantic main.c menu.c entrada.c paciente.c senha.c fila.c atendimento.c painel.c -o clinica.exe
```

Somente os arquivos `.c` entram no comando; os `.h` são incluídos por `#include`.

## Procedimentos de execução

| Sistema | Comando |
|---|---|
| Linux ou macOS | `./clinica` |
| Windows (PowerShell) | `.\clinica.exe` |
| Windows (Prompt de Comando) | `clinica.exe` |

Digite o número da opção e pressione Enter. Nas perguntas do cadastro, use `F`/`M` ou `S`/`N` (maiúsculas ou minúsculas). A opção `0` encerra o programa. **Os dados ficam apenas na memória**: ao encerrar, filas e numeração são perdidas. As mensagens do programa não usam acentos, para evitar problemas de codificação no terminal.

## Estrutura do projeto

| Arquivos | Responsabilidade |
|---|---|
| `main.c` | Inicialização, fluxo principal e liberação da memória |
| `menu.h`, `menu.c` | Menu e execução das opções |
| `entrada.h`, `entrada.c` | Leitura e validação |
| `paciente.h`, `paciente.c` | Cadastro, classificação e exibição do paciente |
| `senha.h`, `senha.c` | Geração, numeração e formatação das senhas |
| `fila.h`, `fila.c` | Três filas FIFO em listas encadeadas |
| `atendimento.h`, `atendimento.c` | Chamada, senha em atendimento e finalização |
| `painel.h`, `painel.c` | Painel de chamada |

## Funções implementadas

Funções marcadas como *interna* são `static`, usadas apenas no próprio arquivo.

| Arquivo | Função | Responsabilidade |
|---|---|---|
| `main.c` | `main` | Inicializa o sistema, executa o menu e libera as filas |
| `menu.c` | `menu_executar` | Controla o laço do menu principal |
| `menu.c` | `exibir_menu` (interna) | Mostra as opções |
| `menu.c` | `opcao_cadastrar` (interna) | Cadastra, gera a senha e a insere na fila |
| `menu.c` | `opcao_consultar_proxima` (interna) | Mostra a próxima senha |
| `menu.c` | `opcao_registrar_chamada` (interna) | Registra a chamada e informa o resultado |
| `menu.c` | `opcao_identificar_atual` (interna) | Mostra a senha em atendimento e os dados do paciente |
| `menu.c` | `opcao_finalizar` (interna) | Finaliza o atendimento e mostra a próxima senha |
| `entrada.c` | `ler_linha` (interna) | Lê uma linha, detecta excesso de tamanho e fim da entrada |
| `entrada.c` | `entrada_ler_inteiro` | Lê um inteiro dentro de um intervalo |
| `entrada.c` | `entrada_ler_opcao` | Lê uma letra entre as permitidas |
| `entrada.c` | `entrada_ler_sim_nao` | Lê uma resposta S ou N |
| `paciente.c` | `paciente_cadastrar` | Coleta os dados do paciente |
| `paciente.c` | `paciente_classificar` | Determina a categoria |
| `paciente.c` | `paciente_exibir` | Mostra os dados cadastrados |
| `paciente.c` | `texto_sim_nao` (interna) | Converte um valor lógico em "Sim" ou "Nao" |
| `senha.c` | `gerador_iniciar` | Zera os três contadores |
| `senha.c` | `senha_gerar` | Classifica o paciente e monta a próxima senha |
| `senha.c` | `senha_confirmar` | Consome o número após a inserção na fila |
| `senha.c` | `senha_formatar` | Produz o código, como `P001` |
| `senha.c` | `categoria_nome` | Retorna o nome da categoria |
| `senha.c` | `categoria_prefixo` (interna) | Retorna `U`, `P` ou `N` |
| `fila.c` | `filas_iniciar` | Inicia as três filas vazias |
| `fila.c` | `filas_inserir` | Insere no fim da fila da categoria |
| `fila.c` | `filas_consultar_proxima` | Localiza a próxima senha pela precedência |
| `fila.c` | `filas_remover_proxima` | Atualiza a fila, retirando a próxima senha |
| `fila.c` | `filas_liberar` | Libera a memória das filas |
| `atendimento.c` | `atendimento_iniciar` | Inicia sem atendimento em andamento |
| `atendimento.c` | `atendimento_registrar_chamada` | Chama a próxima senha, se possível |
| `atendimento.c` | `atendimento_atual` | Retorna a senha em atendimento |
| `atendimento.c` | `atendimento_finalizar` | Encerra o atendimento atual |
| `painel.c` | `painel_exibir` | Mostra o painel completo |
| `painel.c` | `painel_exibir_senha` | Mostra um rótulo, o código e a categoria |
| `painel.c` | `exibir_proximas` (interna) | Lista as senhas em espera |
| `painel.c` | `exibir_quantidades` (interna) | Conta os pacientes em espera por categoria |

## Exemplos de utilização

Os trechos abaixo vêm de uma execução real do programa. O menu repetido foi omitido.

### Menu e cadastro

```text
===== SENHAS DE ATENDIMENTO CLINICO =====
1 - Cadastrar paciente
2 - Consultar proxima senha
3 - Registrar chamada
4 - Identificar senha em atendimento
5 - Finalizar atendimento
6 - Consultar painel de chamada
0 - Sair
Opcao: 1

--- Cadastro de paciente ---
Genero (F = feminino, M = masculino): M
Idade (anos completos): 30
E lactante? (S/N): N
Apresenta necessidade especial? (S/N): N
Possui condicao de obesidade? (S/N): N
Senha emitida: N001 (Normal)
```

### Consulta e identificação

Com U001 como próxima senha:

```text
Opcao: 2
Proxima senha: U001 (Urgente)
```

Depois de chamar U001:

```text
Opcao: 4
Senha em atendimento: U001 (Urgente)
Genero: Masculino
Idade: 82
Lactante: Nao
Necessidade especial: Nao
Obesidade: Nao
```

### Operação inválida

Tentativa de nova chamada antes de finalizar a atual:

```text
Opcao: 3
Operacao invalida: finalize o atendimento atual antes de registrar outra chamada.
```

## Exemplos demonstrativos de geração de senhas

Pacientes cadastrados nesta ordem. Condições não citadas foram respondidas com `N`.

| Ordem | Paciente | Senha emitida | Motivo |
|---|---|---|---|
| 1º | Homem, 30 anos | N001 | Sem prioridade |
| 2º | Mulher, 25 anos, gestante | P001 | Gestante |
| 3º | Homem, 82 anos | U001 | Mais de 80 anos |
| 4º | Mulher, 40 anos | N002 | Sem prioridade |
| 5º | Mulher, 60 anos | P002 | Mulher com 60 anos ou mais |
| 6º | Mulher, 90 anos | U002 | Mais de 80 anos |

Saídas do programa:

```text
Senha emitida: N001 (Normal)
Senha emitida: P001 (Preferencial)
Senha emitida: U001 (Urgente)
Senha emitida: N002 (Normal)
Senha emitida: P002 (Preferencial)
Senha emitida: U002 (Urgente)
```

## Exemplos demonstrativos de chamadas

Painel após os seis cadastros:

```text
========== PAINEL DE CHAMADA ==========
Senha atualmente chamada: nenhuma
Categoria do atendimento: -
---------------------------------------
Proximas senhas aguardando chamada:
  1. U001 (Urgente)
  2. U002 (Urgente)
  3. P001 (Preferencial)
  4. P002 (Preferencial)
  5. N001 (Normal)
  6. N002 (Normal)
---------------------------------------
Pacientes em espera por categoria:
  Urgente: 2
  Preferencial: 2
  Normal: 2
=======================================
```

Painel depois de chamar U001:

```text
========== PAINEL DE CHAMADA ==========
Senha atualmente chamada: U001
Categoria do atendimento: Urgente
---------------------------------------
Proximas senhas aguardando chamada:
  1. U002 (Urgente)
  2. P001 (Preferencial)
  3. P002 (Preferencial)
  4. N001 (Normal)
  5. N002 (Normal)
---------------------------------------
Pacientes em espera por categoria:
  Urgente: 1
  Preferencial: 2
  Normal: 2
=======================================
```

Chamando e finalizando cada senha, o programa produziu:

```text
Chamando senha: U001 (Urgente)
Atendimento finalizado: U001 (Urgente)
Fila atualizada. Proxima senha: U002 (Urgente)
Chamando senha: U002 (Urgente)
Atendimento finalizado: U002 (Urgente)
Fila atualizada. Proxima senha: P001 (Preferencial)
Chamando senha: P001 (Preferencial)
Atendimento finalizado: P001 (Preferencial)
Fila atualizada. Proxima senha: P002 (Preferencial)
Chamando senha: P002 (Preferencial)
Atendimento finalizado: P002 (Preferencial)
Fila atualizada. Proxima senha: N001 (Normal)
Chamando senha: N001 (Normal)
Atendimento finalizado: N001 (Normal)
Fila atualizada. Proxima senha: N002 (Normal)
Chamando senha: N002 (Normal)
Atendimento finalizado: N002 (Normal)
Fila atualizada: nenhuma senha aguardando.
```

U001 e U002 foram chamadas antes das preferenciais, mesmo tendo sido emitidas depois de N001 e P001 (**precedência**). Em cada categoria, 001 foi chamada antes de 002 (**FIFO**). A precedência vale a cada nova chamada: uma senha urgente emitida durante a espera passa à frente das preferenciais e normais, mas não interrompe o atendimento em andamento.

## Lacunas da proposta e comportamento adotado

A proposta não define os pontos abaixo. O código precisa se comportar de alguma forma em vários deles; o comportamento indicado é **provisório** e deve ser confirmado com o responsável pela atividade.

| Lacuna | Comportamento atual |
|---|---|
| Quais valores de gênero são aceitos | Apenas feminino e masculino, os únicos com regra de idade definida. Não há regra para outros casos |
| Quando a pergunta sobre gestação é aplicável | Perguntada para todo paciente do gênero feminino, em qualquer idade |
| A quem se aplica a pergunta sobre lactação | Perguntada a todos, pois a proposta não restringe |
| Limites de idade e unidade | Inteiro em anos completos, a partir de 0; sem máximo além do limite do tipo `int` |
| Definição ou comprovação de necessidade especial e obesidade | Resposta S/N do atendente; nenhum cálculo |
| Dados de identificação, como nome ou documento | Não são coletados; o paciente é identificado pela senha e pelos dados do cadastro |
| Nova chamada com um atendimento em andamento | Bloqueada; há um único atendimento por vez |
| Momento da atualização da fila | A senha sai da espera ao ser chamada; ao finalizar, o atendimento é encerrado e a próxima senha é mostrada, sem chamá-la automaticamente |
| Quantidade de próximas senhas no painel | Todas as que estão em espera |
| Numeração acima de 999 | Continua com mais dígitos (`N1000`) |
| Capacidade das filas | Sem limite fixo; depende da memória disponível |
| Persistência e reinício da numeração | Sem gravação; a cada execução, a numeração começa em 001 |
| Encerramento do programa | Opção `0 - Sair`, necessária para terminar o menu; o fim da entrada também encerra. Não há confirmação, mesmo com pacientes em espera |
| Cancelamento, correção de cadastro e paciente ausente | Não implementados |

## Identificação

* **Nome da Aluna:** Patrícia Liane
  
* **Curso:** Ciência da Computação
  
* **Disciplina:** Algoritmos e Pensamento Computacional

* **Professora:** Profa. Karla Sartin
