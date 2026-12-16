# Calculadora de Astronomia em C — M-1000

Calculadora astronômica em **C11 puro** (sem bibliotecas além da standard +
`libm`): converte distâncias entre parsecs, anos-luz, UA e km, vai da
paralaxe à distância, da magnitude aparente à absoluta, compara fluxos e
aplica a lei de Wien — tudo com funções puras testadas (36 verificações).

Projeto do portfólio de **Kaike Guerlinguer (@M100-ROSE)** — padrão m1000.
É propositalmente **sem servidor e sem CRUD**: só matemática + CLI, com
separação clara entre o cálculo (`astro.c`) e a interface (`main.c`).

## O que faz

- **Paralaxe → distância**: `pc = 1000 / paralaxe_mas` (Proxima Centauri,
  768,77 mas → ~1,30 pc ≈ 4,24 anos-luz).
- **Conversões de distância**: pc ↔ anos-luz (×3,26156), pc ↔ km
  (×3,085677581×10¹³), UA ↔ km (×149 597 870,7, exato por definição) e
  qualquer par entre `pc`, `al`, `ua`, `km` via `converter`.
- **Módulo de distância** e a inversa: `μ = 5·log₁₀(d) − 5`,
  `d = 10^((μ+5)/5)`.
- **Magnitude absoluta**: `M = m − 5·log₁₀(d/10)` — Sirius (m = −1,46 a
  2,64 pc) vira M ≈ 1,43.
- **Razão de fluxos**: `F₁/F₂ = 10^(−0,4·(m₁−m₂))` (5 magnitudes = fator
  100) e **luminosidade relativa ao Sol** (M☉ = 4,83).
- **Lei de Wien**: `λmáx · T = 2,897771955×10⁶ nm·K` nos dois sentidos
  (Sol, 5778 K → pico em ~501 nm).
- **Convenção de erro**: entrada inválida (≤ 0 onde não faz sentido físico,
  unidade desconhecida, NaN) devolve `NAN` nas funções; na CLI vira mensagem
  em stderr e código de saída 1 (uso errado: 2).

## Como rodar

Pré-requisito: um compilador C (gcc/MinGW, clang ou MSVC) com suporte a C11.

Com `make` (Linux/macOS/WSL/MinGW com make):

```bash
make          # gera ./astro
make test     # compila e roda os testes
```

Sem make (Windows/MinGW, como foi validado aqui com GCC 6.3):

```powershell
gcc -std=c11 -Wall -Wextra -O2 main.c astro.c -o astro -lm
gcc -std=c11 -Wall -Wextra -O2 tests/test_astro.c astro.c -o test_astro -lm
.\test_astro
```

## Comandos

```bash
./astro distancia 768.77        # paralaxe (mas) -> pc, anos-luz, km
./astro estrela 379.21 -1.46    # Sirius: distância + magnitude absoluta + luminosidade
./astro converter 1 pc ua       # 1 pc = 206264.8062 ua
./astro converter 4.22 al pc
./astro modulo 25               # módulo de distância de 25 pc
./astro distancia-do-modulo 0   # 10 pc
./astro mag-absoluta -1.46 2.64
./astro fluxo -1.46 4.83        # razão de fluxos Sirius/Sol
./astro wien 500                # temperatura de pico de 500 nm
./astro wien-inverso 5778       # comprimento de pico do Sol
```

Saída real:

```text
$ ./astro estrela 379.21 -1.46
distância: 2.637061 pc (8.6009 anos-luz)
magnitude aparente: -1.46 -> magnitude absoluta: 1.43
luminosidade: 22.82 x a do Sol
```

## Estrutura

```
astro.h            API das funções puras + convenções (unidades, NAN)
astro.c            a matemática (conversões, magnitudes, Wien) — sem I/O
main.c             CLI: parse de argumentos (strtod validado), dispatch, erros
tests/test_astro.c suíte com 36 verificações (valores de referência reais)
Makefile           alvos astro / test / clean
```

## Testes (saída real)

```text
36 verificações, 0 falhas
```

Casos: paralaxe da Proxima Centauri; ida-e-volta de todas as conversões;
1 pc em UA (206 264,806…); módulo de 10 pc = 0 e de 100 pc = 5; inversa do
módulo; magnitude absoluta de Sirius ≈ 1,43 (±0,02); fluxo de 1 e de 5
magnitudes (×0,398 e ×0,01); luminosidade do Sol = 1; Wien ida-e-volta e o
pico solar ~501 nm; e os casos inválidos devolvendo `NAN` (paralaxe zero/
negativa, unidade desconhecida, valor zero, temperatura negativa).

## Aprendizado

É o projeto "puro" do portfólio: sem framework, o trabalho é separar
**regra** (só matemática, testável sem I/O) de **interface** (parse de
args, mensagens, códigos de saída). Comparando com o serviço gRPC de
cálculo orbital em Node, aqui nada é período de Kepler — são as conversões
e magnitudes que um astrônomo amador usa com a calculadora na mão, com o
contrato `NAN` no lugar de exceções.
