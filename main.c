#include "astro.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Lê um double inteiro do argumento; aceita só número finito completo. */
static int ler_double(const char *texto, double *saida) {
    char *fim = NULL;
    double valor = strtod(texto, &fim);
    if (fim == texto || *fim != '\0' || !isfinite(valor)) return 0;
    *saida = valor;
    return 1;
}

static int erro_uso(void) {
    fprintf(stderr,
        "Uso:\n"
        "  astro distancia <paralaxe_mas>            pc, anos-luz e km da paralaxe\n"
        "  astro estrela <paralaxe_mas> <mag>        distância + magnitude absoluta + luminosidade\n"
        "  astro converter <valor> <pc|al|ua|km> <pc|al|ua|km>\n"
        "  astro modulo <distancia_pc>               módulo de distância\n"
        "  astro distancia-do-modulo <modulo>        distância (pc) do módulo\n"
        "  astro mag-absoluta <mag> <distancia_pc>   magnitude absoluta\n"
        "  astro fluxo <m1> <m2>                     razão de fluxos F1/F2\n"
        "  astro wien <comprimento_nm>               temperatura de pico (K)\n"
        "  astro wien-inverso <temperatura_k>        comprimento de pico (nm)\n");
    return 2;
}

static int erro_numero(const char *rotulo) {
    fprintf(stderr, "erro: %s deve ser um número válido\n", rotulo);
    return 1;
}

static int erro_resultado(void) {
    fprintf(stderr, "erro: valor inválido para este cálculo (verifique sinais e faixas)\n");
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 2) return erro_uso();

    if (strcmp(argv[1], "distancia") == 0) {
        double paralaxe;
        if (argc != 3 || !ler_double(argv[2], &paralaxe)) return argc != 3 ? erro_uso() : erro_numero("paralaxe_mas");
        double pc = distancia_pc_de_paralaxe(paralaxe);
        if (!isfinite(pc)) return erro_resultado();
        printf("paralaxe: %.2f mas\n", paralaxe);
        printf("distância: %.6f pc = %.4f anos-luz = %.6e km\n",
               pc, parsecs_para_anos_luz(pc), parsecs_para_km(pc));
        return 0;
    }

    if (strcmp(argv[1], "estrela") == 0) {
        double paralaxe, mag;
        if (argc != 4) return erro_uso();
        if (!ler_double(argv[2], &paralaxe)) return erro_numero("paralaxe_mas");
        if (!ler_double(argv[3], &mag)) return erro_numero("magnitude aparente");
        double pc = distancia_pc_de_paralaxe(paralaxe);
        double mabs = magnitude_absoluta(mag, pc);
        if (!isfinite(pc) || !isfinite(mabs)) return erro_resultado();
        printf("distância: %.6f pc (%.4f anos-luz)\n", pc, parsecs_para_anos_luz(pc));
        printf("magnitude aparente: %.2f -> magnitude absoluta: %.2f\n", mag, mabs);
        printf("luminosidade: %.4g x a do Sol\n", luminosidade_relativa(mabs));
        return 0;
    }

    if (strcmp(argv[1], "converter") == 0) {
        double valor;
        if (argc != 5) return erro_uso();
        if (!ler_double(argv[2], &valor)) return erro_numero("valor");
        double resultado = converter(valor, argv[3], argv[4]);
        if (!isfinite(resultado)) {
            fprintf(stderr, "erro: unidades devem ser pc, al, ua ou km e valor > 0\n");
            return 1;
        }
        printf("%.10g %s = %.10g %s\n", valor, argv[3], resultado, argv[4]);
        return 0;
    }

    if (strcmp(argv[1], "modulo") == 0) {
        double pc;
        if (argc != 3 || !ler_double(argv[2], &pc)) return argc != 3 ? erro_uso() : erro_numero("distancia_pc");
        double mu = modulo_de_distancia(pc);
        if (!isfinite(mu)) return erro_resultado();
        printf("módulo de distância de %.4f pc: %.4f\n", pc, mu);
        return 0;
    }

    if (strcmp(argv[1], "distancia-do-modulo") == 0) {
        double mu;
        if (argc != 3 || !ler_double(argv[2], &mu)) return argc != 3 ? erro_uso() : erro_numero("modulo");
        double pc = distancia_pc_de_modulo(mu);
        if (!isfinite(pc)) return erro_resultado();
        printf("módulo %.4f -> %.6f pc (%.4f anos-luz)\n", mu, pc, parsecs_para_anos_luz(pc));
        return 0;
    }

    if (strcmp(argv[1], "mag-absoluta") == 0) {
        double mag, pc;
        if (argc != 4) return erro_uso();
        if (!ler_double(argv[2], &mag)) return erro_numero("magnitude aparente");
        if (!ler_double(argv[3], &pc)) return erro_numero("distancia_pc");
        double mabs = magnitude_absoluta(mag, pc);
        if (!isfinite(mabs)) return erro_resultado();
        printf("magnitude absoluta: %.3f\n", mabs);
        return 0;
    }

    if (strcmp(argv[1], "fluxo") == 0) {
        double m1, m2;
        if (argc != 4) return erro_uso();
        if (!ler_double(argv[2], &m1)) return erro_numero("m1");
        if (!ler_double(argv[3], &m2)) return erro_numero("m2");
        double r = razao_de_fluxo(m1, m2);
        if (!isfinite(r)) return erro_resultado();
        printf("F1/F2 = %.6g (m1=%.2f, m2=%.2f)\n", r, m1, m2);
        return 0;
    }

    if (strcmp(argv[1], "wien") == 0) {
        double lambda;
        if (argc != 3 || !ler_double(argv[2], &lambda)) return argc != 3 ? erro_uso() : erro_numero("comprimento_nm");
        double t = temperatura_de_pico(lambda);
        if (!isfinite(t)) return erro_resultado();
        printf("comprimento de pico %.1f nm -> temperatura %.1f K\n", lambda, t);
        return 0;
    }

    if (strcmp(argv[1], "wien-inverso") == 0) {
        double t;
        if (argc != 3 || !ler_double(argv[2], &t)) return argc != 3 ? erro_uso() : erro_numero("temperatura_k");
        double lambda = comprimento_de_pico(t);
        if (!isfinite(lambda)) return erro_resultado();
        printf("temperatura %.1f K -> comprimento de pico %.1f nm\n", t, lambda);
        return 0;
    }

    fprintf(stderr, "erro: comando desconhecido: %s\n", argv[1]);
    return erro_uso();
}
