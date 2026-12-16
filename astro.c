#include "astro.h"

#include <math.h>
#include <string.h>

#define ANOS_LUZ_POR_PC 3.26156
#define KM_POR_PC 3.085677581e13
#define KM_POR_UA 149597870.7
#define WIEN_NM_KELVIN 2.897771955e6
#define MAG_ABSOLUTA_SOL 4.83

static int eh_invalido(double x) { return !isfinite(x); }
static int eh_invalido_positivo(double x) { return !isfinite(x) || x <= 0.0; }

double distancia_pc_de_paralaxe(double paralaxe_mas) {
    if (eh_invalido_positivo(paralaxe_mas)) return NAN;
    return 1000.0 / paralaxe_mas;
}

double parsecs_para_anos_luz(double pc) {
    if (eh_invalido_positivo(pc)) return NAN;
    return pc * ANOS_LUZ_POR_PC;
}

double anos_luz_para_parsecs(double al) {
    if (eh_invalido_positivo(al)) return NAN;
    return al / ANOS_LUZ_POR_PC;
}

double parsecs_para_km(double pc) {
    if (eh_invalido_positivo(pc)) return NAN;
    return pc * KM_POR_PC;
}

double km_para_parsecs(double km) {
    if (eh_invalido_positivo(km)) return NAN;
    return km / KM_POR_PC;
}

double ua_para_km(double ua) {
    if (eh_invalido_positivo(ua)) return NAN;
    return ua * KM_POR_UA;
}

double km_para_ua(double km) {
    if (eh_invalido_positivo(km)) return NAN;
    return km / KM_POR_UA;
}

double converter(double valor, const char *de, const char *para) {
    if (eh_invalido_positivo(valor) || de == NULL || para == NULL) return NAN;

    double pc;
    if (strcmp(de, "pc") == 0) {
        pc = valor;
    } else if (strcmp(de, "al") == 0) {
        pc = anos_luz_para_parsecs(valor);
    } else if (strcmp(de, "ua") == 0) {
        pc = km_para_parsecs(ua_para_km(valor));
    } else if (strcmp(de, "km") == 0) {
        pc = km_para_parsecs(valor);
    } else {
        return NAN;
    }

    if (strcmp(para, "pc") == 0) return pc;
    if (strcmp(para, "al") == 0) return parsecs_para_anos_luz(pc);
    if (strcmp(para, "ua") == 0) return km_para_ua(parsecs_para_km(pc));
    if (strcmp(para, "km") == 0) return parsecs_para_km(pc);
    return NAN;
}

double modulo_de_distancia(double distancia_pc) {
    if (eh_invalido_positivo(distancia_pc)) return NAN;
    return 5.0 * log10(distancia_pc) - 5.0;
}

double distancia_pc_de_modulo(double modulo) {
    if (eh_invalido(modulo)) return NAN;
    return pow(10.0, (modulo + 5.0) / 5.0);
}

double magnitude_absoluta(double mag_aparente, double distancia_pc) {
    if (eh_invalido(mag_aparente) || eh_invalido_positivo(distancia_pc)) return NAN;
    return mag_aparente - 5.0 * (log10(distancia_pc) - 1.0);
}

double razao_de_fluxo(double m1, double m2) {
    if (eh_invalido(m1) || eh_invalido(m2)) return NAN;
    return pow(10.0, -0.4 * (m1 - m2));
}

double luminosidade_relativa(double mag_absoluta_estelar) {
    if (eh_invalido(mag_absoluta_estelar)) return NAN;
    return razao_de_fluxo(mag_absoluta_estelar, MAG_ABSOLUTA_SOL);
}

double temperatura_de_pico(double comprimento_nm) {
    if (eh_invalido_positivo(comprimento_nm)) return NAN;
    return WIEN_NM_KELVIN / comprimento_nm;
}

double comprimento_de_pico(double temperatura_k) {
    if (eh_invalido_positivo(temperatura_k)) return NAN;
    return WIEN_NM_KELVIN / temperatura_k;
}
