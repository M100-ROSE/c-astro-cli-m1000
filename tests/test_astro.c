#include "../astro.h"

#include <math.h>
#include <stdio.h>

static int total = 0;
static int falhas = 0;

static void checar_proximo(const char *nome, double obtido, double esperado, double tolerancia) {
    total++;
    double escala = fabs(esperado) > 1.0 ? fabs(esperado) : 1.0;
    if (!isfinite(obtido) || fabs(obtido - esperado) > tolerancia * escala) {
        falhas++;
        printf("FALHOU  %-42s esperado %.10g, obtido %.10g\n", nome, esperado, obtido);
    } else {
        printf("ok      %-42s %.10g\n", nome, obtido);
    }
}

static void checar_nan(const char *nome, double obtido) {
    total++;
    if (!isnan(obtido)) {
        falhas++;
        printf("FALHOU  %-42s esperado NAN, obtido %.10g\n", nome, obtido);
    } else {
        printf("ok      %-42s NAN (inválido, como esperado)\n", nome);
    }
}

int main(void) {
    /* Paralaxe -> distância: Proxima Centauri (768,77 mas ~ 1,30 pc) */
    checar_proximo("pc de paralaxe 768,77 mas", distancia_pc_de_paralaxe(768.77), 1.3008, 0.001);
    checar_proximo("pc de paralaxe 1000 mas", distancia_pc_de_paralaxe(1000.0), 1.0, 1e-9);
    checar_proximo("pc de paralaxe 100 mas", distancia_pc_de_paralaxe(100.0), 10.0, 1e-9);
    checar_nan("pc de paralaxe 0", distancia_pc_de_paralaxe(0.0));
    checar_nan("pc de paralaxe negativa", distancia_pc_de_paralaxe(-5.0));

    /* Conversões de distância */
    checar_proximo("1 pc em anos-luz", parsecs_para_anos_luz(1.0), 3.26156, 1e-9);
    checar_proximo("10 pc em anos-luz", parsecs_para_anos_luz(10.0), 32.6156, 1e-9);
    checar_proximo("32,6156 al em pc (ida e volta)", anos_luz_para_parsecs(32.6156), 10.0, 1e-6);
    checar_proximo("1 pc em km", parsecs_para_km(1.0), 3.085677581e13, 1e-9);
    checar_proximo("1 ua em km", ua_para_km(1.0), 149597870.7, 1e-9);
    checar_proximo("149597870,7 km em ua", km_para_ua(149597870.7), 1.0, 1e-9);
    checar_proximo("converter 1 pc -> km", converter(1.0, "pc", "km"), 3.085677581e13, 1e-9);
    checar_proximo("converter 1 pc -> ua", converter(1.0, "pc", "ua"), 206264.806, 1e-5);
    checar_proximo("converter 4,22 al -> pc", converter(4.22, "al", "pc"), 1.2938, 0.001);
    checar_proximo("converter Terra-Sol 1 ua -> km", converter(1.0, "ua", "km"), 149597870.7, 1e-9);
    checar_nan("converter unidade desconhecida", converter(1.0, "pc", "metro"));
    checar_nan("converter valor zero", converter(0.0, "pc", "km"));

    /* Módulo de distância e sua inversa */
    checar_proximo("módulo de 10 pc", modulo_de_distancia(10.0), 0.0, 1e-9);
    checar_proximo("módulo de 100 pc", modulo_de_distancia(100.0), 5.0, 1e-9);
    checar_proximo("distância do módulo 0", distancia_pc_de_modulo(0.0), 10.0, 1e-9);
    checar_proximo("distância do módulo 5", distancia_pc_de_modulo(5.0), 100.0, 1e-9);
    checar_proximo("módulo ida e volta em 25 pc",
                    distancia_pc_de_modulo(modulo_de_distancia(25.0)), 25.0, 1e-9);
    checar_nan("módulo de distância negativa", modulo_de_distancia(-1.0));

    /* Magnitudes: Sirius (m = -1,46; d = 2,64 pc -> M ~ 1,43) */
    checar_proximo("magnitude absoluta de Sirius", magnitude_absoluta(-1.46, 2.64), 1.43, 0.02);
    checar_proximo("magnitude absoluta a 10 pc = aparente", magnitude_absoluta(3.0, 10.0), 3.0, 1e-9);
    checar_nan("magnitude absoluta sem distância", magnitude_absoluta(1.0, 0.0));

    /* Fluxos: 1 mag -> x0,398; 5 mag -> fator 100 */
    checar_proximo("fluxo de 1 magnitude", razao_de_fluxo(1.0, 0.0), 0.3981071706, 1e-9);
    checar_proximo("fluxo de 5 magnitudes", razao_de_fluxo(5.0, 0.0), 0.01, 1e-9);
    checar_proximo("fluxo simétrico -5 magnitudes", razao_de_fluxo(-5.0, 0.0), 100.0, 1e-9);
    checar_proximo("luminosidade do Sol (M=4,83)", luminosidade_relativa(4.83), 1.0, 1e-9);
    checar_proximo("luminosidade 10 mag acima do Sol", luminosidade_relativa(-5.17), 10000.0, 1e-9);

    /* Lei de Wien: Sol ~5778 K tem pico perto de 501 nm */
    checar_proximo("temperatura de 500 nm", temperatura_de_pico(500.0), 5795.54, 0.001);
    checar_proximo("comprimento de pico de 5778 K", comprimento_de_pico(5778.0), 501.5, 0.01);
    checar_proximo("Wien ida e volta em 700 nm",
                    comprimento_de_pico(temperatura_de_pico(700.0)), 700.0, 1e-9);
    checar_nan("Wien comprimento zero", temperatura_de_pico(0.0));
    checar_nan("Wien temperatura negativa", comprimento_de_pico(-300.0));

    printf("\n%d verificações, %d falhas\n", total, falhas);
    return falhas == 0 ? 0 : 1;
}
