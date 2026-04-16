#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void tema1_freios() {
    double T0, Tamb, k, t_max, h = 0.5;
    
    printf("\n=== RESFRIAMENTO DOS FREIOS ===\n");
    printf("Digite a Temperatura Inicial do Freio (T0) [ex: 1000]: "); scanf("%lf", &T0);
    printf("Digite a Temperatura Ambiente (Tamb) [ex: 30]: "); scanf("%lf", &Tamb);
    printf("Digite o Coeficiente de Resfriamento (k) [ex: 0.1]: "); scanf("%lf", &k);
    printf("Digite o Tempo de simulacao (s) [ex: 50]: "); scanf("%lf", &t_max);

    FILE *arq_dados = fopen("freios_dados.dat", "w");
    FILE *arq_campo = fopen("freios_campo.dat", "w");

    double T_num = T0, t = 0.0;
    while (t <= t_max) {
        double T_analitico = Tamb + (T0 - Tamb) * exp(-k * t);
        fprintf(arq_dados, "%lf %lf %lf\n", t, T_num, T_analitico);
        T_num = T_num + h * (-k * (T_num - Tamb));
        t += h;
    }
    fclose(arq_dados);

    for (double tc = 0; tc <= t_max; tc += t_max/15.0) {
        for (double Tc = Tamb - 20; Tc <= T0 + 50; Tc += (T0-Tamb)/10.0 + 5) {
            double inclinacao = -k * (Tc - Tamb);
            double norma = sqrt(1.0 + inclinacao*inclinacao);
            fprintf(arq_campo, "%lf %lf %lf %lf\n", tc, Tc, (1.0/norma)*1.5, (inclinacao/norma)*1.5);
        }
    }

    FILE *arq_plot = fopen("plot_freios.plt", "w");
    fprintf(arq_plot, "set title 'Resfriamento dos Freios e Campo Direcional'\n");
    fprintf(arq_plot, "set xlabel 'Tempo (s)'\nset ylabel 'Temperatura (C)'\nset grid\n");
    fprintf(arq_plot, "plot 'freios_campo.dat' using 1:2:3:4 with vectors head filled lc rgb 'gray' title 'Campo Direcional', \\\n");
    fprintf(arq_plot, "     'freios_dados.dat' using 1:2 with lines lw 3 lc rgb 'blue' title 'Solucao Numerica'\n");
    fclose(arq_plot);

    printf("=> Abrindo grafico do Campo Direcional...\n");
    system("gnuplot -persist plot_freios.plt");
}
void tema2_efeitosolo() {
    double m, c, rigidez_k, c_ge, F0, t_max, h = 0.01;
    
    printf("\n=== EFEITO SOLO E PORPOISING ===\n");
    printf("Massa do carro (kg) [ex: 798]: "); scanf("%lf", &m);
    printf("Amortecimento (c) [ex: 2000]: "); scanf("%lf", &c);
    printf("Rigidez da mola (k) [ex: 50000]: "); scanf("%lf", &rigidez_k);
    printf("Coeficiente de Efeito Solo (c_ge) [ex: 45000 (estavel), 55000 (porpoising)]: "); scanf("%lf", &c_ge);
    printf("Downforce estatico (F0) [ex: 10000]: "); scanf("%lf", &F0);
    printf("Tempo de simulacao (s) [ex: 5]: "); scanf("%lf", &t_max);

    FILE *arq_dados = fopen("solo_dados.dat", "w");
    double t = 0.0, x = 0.0, v = 0.0;

    while (t <= t_max) {
        fprintf(arq_dados, "%lf %lf\n", t, x);
        double k_efetivo = rigidez_k - c_ge;
        double k1_x = v;
        double k1_v = (F0 - c*v - k_efetivo*x) / m;
        double k2_x = v + 0.5*h*k1_v;
        double k2_v = (F0 - c*(v + 0.5*h*k1_v) - k_efetivo*(x + 0.5*h*k1_x)) / m;
        double k3_x = v + 0.5*h*k2_v;
        double k3_v = (F0 - c*(v + 0.5*h*k2_v) - k_efetivo*(x + 0.5*h*k2_x)) / m;
        double k4_x = v + h*k3_v;
        double k4_v = (F0 - c*(v + h*k3_v) - k_efetivo*(x + h*k3_x)) / m;
        
        x = x + (h/6.0) * (k1_x + 2*k2_x + 2*k3_x + k4_x);
        v = v + (h/6.0) * (k1_v + 2*k2_v + 2*k3_v + k4_v);
        t += h;
    }
    fclose(arq_dados);

    FILE *arq_plot = fopen("plot_solo.plt", "w");
    fprintf(arq_plot, "set title 'Deslocamento da Suspensao sob Efeito Solo'\n");
    fprintf(arq_plot, "set xlabel 'Tempo (s)'\nset ylabel 'Deslocamento x (m)'\nset grid\n");
    fprintf(arq_plot, "plot 'solo_dados.dat' using 1:2 with lines lw 2 lc rgb 'dark-green' title 'Posicao do Carro'\n");
    fclose(arq_plot);

    printf("=> Abrindo grafico do Efeito Solo...\n");
    system("gnuplot -persist plot_solo.plt");
}

void tema3_drs() {
    double m, Fm, kd_normal, kd_drs, v0, t_max, h = 0.01;
    
    printf("\n=== TEMA 3: SISTEMA DRS ===\n");
    printf("Massa do carro (kg) [ex: 798]: "); scanf("%lf", &m);
    printf("Forca do Motor (Fm em N) [ex: 15000]: "); scanf("%lf", &Fm);
    printf("Arrasto com Asa Fechada (kd_normal) [ex: 1.5]: "); scanf("%lf", &kd_normal);
    printf("Arrasto com Asa Aberta DRS (kd_drs) [ex: 1.0]: "); scanf("%lf", &kd_drs);
    printf("Velocidade Inicial (v0 em m/s) [ex: 50]: "); scanf("%lf", &v0);
    printf("Tempo de simulacao na reta (s) [ex: 15]: "); scanf("%lf", &t_max);

    FILE *arq_dados = fopen("drs_dados.dat", "w");
    double v_norm = v0, v_drs = v0, t = 0.0;

    while (t <= t_max) {
        fprintf(arq_dados, "%lf %lf %lf\n", t, v_norm, v_drs);
        v_norm = v_norm + h * ((Fm - kd_normal * v_norm * v_norm) / m);
        v_drs  = v_drs  + h * ((Fm - kd_drs * v_drs * v_drs) / m);
        t += h;
    }
    fclose(arq_dados);

    FILE *arq_plot = fopen("plot_drs.plt", "w");
    fprintf(arq_plot, "set title 'Velocidade na Reta: Efeito do DRS'\n");
    fprintf(arq_plot, "set xlabel 'Tempo (s)'\nset ylabel 'Velocidade (m/s)'\nset grid\n");
    fprintf(arq_plot, "set key bottom right\n");
    fprintf(arq_plot, "plot 'drs_dados.dat' using 1:2 with lines lw 2 lc rgb 'red' title 'Sem DRS (Maior Arrasto)', \\\n");
    fprintf(arq_plot, "     'drs_dados.dat' using 1:3 with lines lw 2 lc rgb 'blue' title 'Com DRS (Menor Arrasto)'\n");
    fclose(arq_plot);

    printf("=> Abrindo grafico comparativo do DRS...\n");
    system("gnuplot -persist plot_drs.plt");
}

int main() {
    int opcao;
    do {
        printf("\n=========================================================\n");
        printf("=============MENU DE SIMULAÇÕES DA F1\n");
        printf("=========================================================\n");
        printf("1. Resfriamento dos Freios\n");
        printf("2. Efeito Solo e Porpoising\n");
        printf("3. Sistema e DRS\n");
        printf("0. Sair e encerrar apresentacao\n");
        printf("Escolha a simulacao desejada: ");
        scanf("%d", &opcao);

        switch(opcao) {
            case 1: tema1_freios(); break;
            case 2: tema2_efeitosolo(); break;
            case 3: tema3_drs(); break;
            case 0: printf("Encerrando... Obrigado!\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    return 0;
}

//sudo apt update
//sudo apt install gnuplot
