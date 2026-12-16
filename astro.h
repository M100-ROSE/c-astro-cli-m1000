#ifndef ASTRO_H
#define ASTRO_H

/*
 * astro.h — funções puras de conversão e cálculo astronômico.
 *
 * Convenção: entrada inválida (valor <= 0 onde não faz sentido físico,
 * NaN, infinito) devolve NAN. Nenhuma função faz I/O: quem chama decide
 * como apresentar o resultado. Assim os testes exercitam só a matemática.
 *
 * Unidades:
 *   pc  = parsec            (1 pc = 3,26156 anos-luz = 3,085677581e13 km)
 *   al  = anos-luz
 *   ua  = unidade astrônômica (1 ua = 149 597 870,7 km, exato por definição)
 *   km  = quilômetros
 *   mas = milissegundos de arco (paralaxe)
 */

/* Distância em parsecs a partir da paralaxe em milissegundos de arco.
 * pc = 1000 / paralaxe_mas  (Proxima Centauri: 768,77 mas -> ~1,30 pc) */
double distancia_pc_de_paralaxe(double paralaxe_mas);

/* Conversões lineares de distância. `converter` aceita "pc", "al", "ua", "km"
 * (qualquer par); unidade desconhecida devolve NAN. */
double parsecs_para_anos_luz(double pc);
double anos_luz_para_parsecs(double al);
double parsecs_para_km(double pc);
double km_para_parsecs(double km);
double ua_para_km(double ua);
double km_para_ua(double km);
double converter(double valor, const char *de, const char *para);

/* Módulo de distância: mu = m - M = 5*log10(d_pc) - 5.
 * E a inversa: d_pc = 10^((mu + 5) / 5). */
double modulo_de_distancia(double distancia_pc);
double distancia_pc_de_modulo(double modulo);

/* Magnitude absoluta: M = m - 5*log10(d_pc / 10). */
double magnitude_absoluta(double mag_aparente, double distancia_pc);

/* Razão de fluxos entre duas magnitudes: F1/F2 = 10^(-0,4*(m1 - m2)).
 * Diferença de 5 magnitudes = fator 100 (fluxo 100x menor). */
double razao_de_fluxo(double m1, double m2);

/* Luminosidade relativa ao Sol a partir da magnitude absoluta
 * (Sol: M = 4,83 -> retorna 1,0). */
double luminosidade_relativa(double mag_absoluta_estelar);

/* Lei de Wien: lambda_max (nm) * T (K) = 2,897771955e6 nm·K. */
double temperatura_de_pico(double comprimento_nm);
double comprimento_de_pico(double temperatura_k);

#endif
