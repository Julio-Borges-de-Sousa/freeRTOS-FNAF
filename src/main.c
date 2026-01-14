#include "main.h"

// printf("\033[2J\033[H");

static int minuto = 0;
static int hora = 0;

static int dentro_da_camera = 0,
porta_da_direita = 1,
porta_da_esquerda = 1,
Luz_esquerda = 0,
Luz_direita = 0,
Batery = 100;

static int IA_CHICA = 0,
IA_BONNIE = 0,
IA_FREDDY = 1,
IA_FOXY = 2;

static char usage[5] = "#";

static char olhando[5];

static uint8_t chica_encarando = 0,
chica_no_escritorio = 0,
bonnie_encarando = 0,
bonnie_no_escritorio = 0,
freddy_no_escritorio = 0;

static uint8_t foxy_correndo = 0;

static uint8_t tempo_da_chica_encarando = 0,
tempo_do_bonnie_encarando = 0;

static uint8_t T1 = 0, T2 = 0, T3 = 0, T4 = 0,
tempo_do_freddy_no_escritorio = 0;

// 1 == BONNIE
// 2 == Freddy
// 3 == CHICA
// 4 == FOXY

static tablet cameras[11] = {
    {"1A" ,"palco", "1230"},
    {"1B" ,"salao", "0000"},
    {"1C" ,"cova do pirata", "0004"},
    {"5" ,"bastidores", "0000"},
    {"2A" ,"corredor Oeste", "0000"},
    {"2B" ,"canto do corredor Oeste", "0000"},
    {"7", "banheiros", "0000"},
    {"6", "cozinha", "0000"},
    {"4A", "corredor leste", "0000"},
    {"4B", "canto do corredor leste", "0000"},
    {"3", "armario de suprimentos", "0000"}

};

TimerHandle_t xtimer;
SemaphoreHandle_t xSemaforo = NULL;
SemaphoreHandle_t xMove_Sem = NULL;
QueueHandle_t xfilacmds;
SemaphoreHandle_t xmutex;
TaskHandle_t xHandleDaTaskAlvo;

void vTimerCallback(TimerHandle_t xTimer){
    minuto++;

    if((minuto%90) == 0){
        hora++;
        if(hora == 6){
            xTimerStop(xtimer, 0);
            printf("\033[2J\033[H");  
            printf("\033[9;70H");
            printf("!!!!!!!!!! 6 AM PARABENS !!!!!!!!!\n");
            sleep_ms(9000);
            watchdog_enable(1, 1);
            while (1);
            
        }else{
            minuto=0;
            xSemaphoreGive(xSemaforo);
            if(hora == 2) IA_BONNIE = 1;
            if(hora == 3){
                IA_BONNIE = 2;
                IA_CHICA = 1;
                IA_FOXY = 3;
            }
            if(hora == 4){
                IA_BONNIE = 3;
                IA_CHICA = 2;
                IA_FOXY = 4;
            }
        }
        
    }

    if(minuto != 0)
    {
        if(Batery)
        {
            switch (strlen(usage))
            {
            case 1:
                if((minuto%10) == 0){
                    Batery--;
                    xSemaphoreGive(xSemaforo);
                }
                break;
            case 2:
                if( (minuto%6) == 0){
                    Batery--;
                    xSemaphoreGive(xSemaforo);
                }
                break;
            case 3:
                if((minuto%4) == 0){
                    Batery--;
                    xSemaphoreGive(xSemaforo);
                }
                break;
            case 4:
                if((minuto%3) == 0){
                    Batery--;
                    xSemaphoreGive(xSemaforo);
                }
                break;
            
            default:
                break;
            }
        }
        

        if( (minuto%2) == 0 )
        {
            if(xSemaphoreTake(xmutex, 0))
            {
                printf("\033[15;90H");
                printf("                    ");
                xSemaphoreGive(xmutex);
            }
            
        }
        
        if( (chica_encarando) && (!chica_no_escritorio) && (tempo_da_chica_encarando == 60))
        {
            chica_no_escritorio = 1;
            Luz_direita = 0;
            porta_da_direita = 1;
            xSemaphoreGive(xSemaforo);
        }else if(chica_encarando) tempo_da_chica_encarando++;

        if( (bonnie_encarando) && (!bonnie_no_escritorio) && (tempo_do_bonnie_encarando == 60))
        {
            bonnie_no_escritorio = 1;
            Luz_esquerda = 0;
            porta_da_esquerda = 0;
            xSemaphoreGive(xSemaforo);
        }else if(bonnie_encarando) tempo_do_bonnie_encarando++;
    
        // a cada 3 segundos PODE ocorrer o movimento dos animatronics
        if( (minuto%6) == 0 ){
            if(Batery > 0) xSemaphoreGive(xMove_Sem);
        }
        
    }

    if(Batery <= 0){
        if( (T1) && (T3) && ((tempo_do_freddy_no_escritorio%14) == 0) )
        {
            xTimerStop(xtimer, 0);
            printf("\033[2J\033[H");  
            printf("\033[9;70H");
            printf("MORREU PELO FREDDY 1\n");
            sleep_ms(1000);
            printf("\033[10;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[11;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[12;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(9000);
            watchdog_enable(1, 1);
            while (1);
            
        }else if( (T1) && (T4) && ((tempo_do_freddy_no_escritorio%30) == 0) )
        {
            xTimerStop(xtimer, 0);
            printf("\033[2J\033[H");  
            printf("\033[9;70H");
            printf("MORREU PELO FREDDY 2\n");
            sleep_ms(1000);
            printf("\033[10;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[11;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[12;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(9000);
            watchdog_enable(1, 1);
            while (1);

        }else if( (T2) && (T3) && ((tempo_do_freddy_no_escritorio%44) == 0) )
        {
            xTimerStop(xtimer, 0);
            printf("\033[2J\033[H");  
            printf("\033[9;70H");
            printf("MORREU PELO FREDDY 3\n");
            sleep_ms(1000);
            printf("\033[10;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[11;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[12;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(9000);
            watchdog_enable(1, 1);
            while (1);

        }else if ( (T2) && (T4) && ((tempo_do_freddy_no_escritorio%60) == 0))
        {
            xTimerStop(xtimer, 0);
            printf("\033[2J\033[H");  
            printf("\033[9;70H");
            printf("MORREU PELO FREDDY 4\n");
            sleep_ms(1000);
            printf("\033[10;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[11;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(1000);
            printf("\033[12;70H");
            printf("MORREU PELO FREDDY\n");
            sleep_ms(9000);
            watchdog_enable(1, 1);
            while (1);

        }else if( (T1+T2+T3+T4) == 0) 
        {
            if((rand()%2) == 1) T1 = 1;
            else T2 = 1;

            if((rand()%2) == 1) T3 = 1;
            else T4 = 1;

        }

        tempo_do_freddy_no_escritorio++;
    }



}

void vRecivecmd(void *pvParameters);
void vexecutecmd(void *pvParameters);
void vPrintYOU(void *pvParameters);
void vMoveAnimatronic(void *pvParameters);
void vBarulho(void *pvParameters);

void seed_random_from_rosc() {
    uint32_t random = 0;
    uint32_t random_bit;
    volatile uint32_t *rnd_reg = (uint32_t *)(ROSC_BASE + ROSC_RANDOMBIT_OFFSET);

    for (int i = 0; i < 32; i++) {
        random = random << 1;
        random_bit = 0x1 & (*rnd_reg);
        random |= random_bit;
    }
    
    // Alimenta o gerador de números aleatórios do C com esse valor único
    srand(random);
}


void ver_camera(uint8_t CAMindex){

    printf("\033[1;1H");
    printf("                                                  \n");
    printf("\033[1;1H");
    if(CAMindex != 2)
    {
        uint8_t quantidade_de_animatronics = 0;
        for(uint8_t i = 0; i < 4; i++){
            char bixo = cameras[CAMindex].possiveis_animatronics[i];
            if(bixo == '1') printf("BONNIE ");
            if(bixo == '2') printf("FREDY ");
            if(bixo == '3') printf("CHICA ");
            if(bixo == '4') printf("FOXY ");
            if(bixo != '0') quantidade_de_animatronics++;
        }

        if(quantidade_de_animatronics > 1) printf("ESTAO NO %s\n", cameras[CAMindex].local);
        else if(quantidade_de_animatronics) printf("ESTA NO %s\n", cameras[CAMindex].local);
        else printf("%s VAZIO\n", cameras[CAMindex].local);

    }else
    {
        if(cameras[2].possiveis_animatronics[3] == '4') printf("CORTINAS FECHADAS\n");
        else if(cameras[2].possiveis_animatronics[2] == '4') printf("FOXY TE OLHANDO\n");
        else if(cameras[2].possiveis_animatronics[1] == '4') printf("FOXY FORA DAS CORTINAS\n");
        else printf("IT`S ME\n");
    }
    
}

void faisca(){
    printf("\033[1;1H");
    int k = 0;
    for(uint8_t l = 0; l < 10; l++){
        for(int j = 0; j < 300; j++){
            char carcter = rand()%9+33;
            printf("%c\n", carcter);
            printf("\033[1;%dH", k+1);
            k++;
            if( (j%30) == 0) {printf("\033[1;1H"); k=0; }
        }
    }
    printf("\033[1;1H");
    printf("                                                  \n");
}

int main(){
    stdio_init_all();

    for(int i = 0; i < 5; i++){
        printf("\033[2J\033[H");
        printf("faltam %d segundos para o jogo comecar", 5-i);
        sleep_ms(1000);
    }

    printf("\033[2J\033[H");

    seed_random_from_rosc();

    xfilacmds = xQueueCreate(15, sizeof(char)*3);
    xSemaforo = xSemaphoreCreateBinary();
    xMove_Sem = xSemaphoreCreateBinary();
    xmutex = xSemaphoreCreateMutex();
    xtimer = xTimerCreate("sortea aviso", pdMS_TO_TICKS(500), pdTRUE, (void *)0, vTimerCallback);
    xTaskCreate(vRecivecmd, "Task recive", 256, NULL, 1, NULL);
    xTaskCreate(vexecutecmd, "task print", 512, NULL, 1, NULL);
    xTaskCreate(vPrintYOU, "task bastery", 256, NULL, 1, NULL);
    xTaskCreate(vMoveAnimatronic, "task move", 512, NULL, 1, NULL);
    xTaskCreate(vBarulho, "Task barulho", 256, NULL, 1, &xHandleDaTaskAlvo);
    
    xTimerStart(xtimer, 0);

    xSemaphoreGive(xSemaforo);
    

    // Inicia o Scheduler
    vTaskStartScheduler();

    // O código nunca deve chegar aqui, a menos que falte memória
    while(1){};
    return 0;
}

void vRecivecmd(void *pvParameters){
    char cmd[3];
    int i = 0;
    for(;;)
    {
        if(Batery > 0)
        {
            int c = getchar_timeout_us(0);
            if (c != PICO_ERROR_TIMEOUT){
                if(c == 13){
                    cmd[i] = '\0';
                    if(xQueueSend(xfilacmds, (void *)cmd, 0) == pdPASS);
                    i = 0;
                }else{
                    cmd[i] = c;
                    i++;
                    if(i == 3) i = 0;
                }
            }

        }else{
    
            if(xSemaphoreTake(xmutex, portMAX_DELAY) == pdTRUE){
                strcpy(olhando, "NADA");
                if(dentro_da_camera){
                    printf("\033[9;75H");
                    printf("        ");
                    for(int i =0; i < 11; i++){
                        printf("\033[%d;77H", i+10);
                        printf("    ");
                    }

                    printf("\033[1;1H");
                    printf("                                     ");
                    dentro_da_camera = 0;
                }

                Luz_direita = 0;
                Luz_esquerda = 0;
                porta_da_direita = 1;
                porta_da_esquerda = 1;
                xSemaphoreGive(xmutex);
            }


        }
        
    }
}

void vexecutecmd(void *pvParameters){
    char cmd[3];
    uint8_t tam, chicafechou = 0, bonniefechou = 0;
    for(;;){
        if(xQueueReceive(xfilacmds, &cmd, portMAX_DELAY) == pdPASS){
            if( (!strcmp(cmd, "1")) && (!foxy_correndo)){

                if(!dentro_da_camera)
                {
 
                    dentro_da_camera = 1;
                    tam = strlen(usage);
                    usage[tam] = '#';
                    usage[tam+1] = '\0';

                    printf("\033[9;130H");
                    printf("                                 ");
                    printf("\033[10;130H");
                    printf("                                 ");
                    printf("\033[9;0H");
                    printf("                                 ");
                    printf("\033[10;0H");
                    printf("                                 ");

                    if(Luz_esquerda){
                        Luz_esquerda = 0;
                        tam = strlen(usage);
                        if(tam > 1) usage[tam-1] = '\0';
                    }

                    if(Luz_direita){
                        Luz_direita = 0;
                        tam = strlen(usage);
                        if(tam > 1) usage[tam-1] = '\0';
                    }

                    //printf("\033[2J\033[H"); FORMA RUIM DE APAGAR TEXTO!!!!

                    // FORMA CORRETA, APAGA SO ONDE PRINTOU
                    printf("\033[9;75H");
                    printf("        ");
                    for(int i =0; i < 11; i++){
                        printf("\033[%d;77H", i+10);
                        printf("    ");
                    }
                    // FUNCIONA AQUI SO PQ CADA PRINTF TEM UM LOCAL ESPECISIFICO PARA APARECER!!!


                    printf("\033[9;75H");
                    printf("tablet:");
                    for(int i =0; i < 11; i++){
                        printf("\033[%d;77H", i+10);
                        printf("%s", cameras[i].camera);
                    }

                }else{

                    if(chica_no_escritorio)
                    {
                        if(chicafechou)
                        {
                            xTimerStop(xtimer, 0);
                            printf("\033[2J\033[H");  
                            printf("\033[9;70H");
                            printf("MORREU PELA CHICA\n");
                            sleep_ms(1000);
                            printf("\033[10;70H");
                            printf("MORREU PELA CHICA\n");
                            sleep_ms(1000);
                            printf("\033[11;70H");
                            printf("MORREU PELA CHICA\n");
                            sleep_ms(1000);
                            printf("\033[12;70H");
                            printf("MORREU PELA CHICA\n");
                            sleep_ms(9000);
                            watchdog_enable(1, 1);
                            while (1);
                        }else chicafechou++;
                    }
                    
                    if(bonnie_no_escritorio)
                    {
                        if(bonniefechou)
                        {
                            xTimerStop(xtimer, 0);
                            printf("\033[2J\033[H");  
                            printf("\033[9;70H");
                            printf("MORREU PELO BONNIE\n");
                            sleep_ms(1000);
                            printf("\033[10;70H");
                            printf("MORREU PELO BONNIE\n");
                            sleep_ms(1000);
                            printf("\033[11;70H");
                            printf("MORREU PELO BONNIE\n");
                            sleep_ms(1000);
                            printf("\033[12;70H");
                            printf("MORREU PELO BONNIE\n");
                            sleep_ms(9000);
                            watchdog_enable(1, 1);
                            while (1);
                        }else bonniefechou++;
                    }

                    if(freddy_no_escritorio)
                    {
                        xTimerStop(xtimer, 0);
                        printf("\033[2J\033[H");  
                        printf("\033[9;70H");
                        printf("MORREU PELO FREDDY\n");
                        sleep_ms(1000);
                        printf("\033[10;70H");
                        printf("MORREU PELO FREDDY\n");
                        sleep_ms(1000);
                        printf("\033[11;70H");
                        printf("MORREU PELO FREDDY\n");
                        sleep_ms(1000);
                        printf("\033[12;70H");
                        printf("MORREU PELO FREDDY\n");
                        sleep_ms(9000);
                        watchdog_enable(1, 1);
                        while (1);
                    }

                    if(xSemaphoreTake(xmutex, portMAX_DELAY) == pdTRUE){
                        strcpy(olhando, "NADA");
                        xSemaphoreGive(xmutex);
                    }

                    printf("\033[9;75H");
                    printf("        ");
                    for(int i =0; i < 11; i++){
                        printf("\033[%d;77H", i+10);
                        printf("    ");
                    }

                    printf("\033[1;1H");
                    printf("                                                    \n");
                    
                    dentro_da_camera = 0;
                    tam = strlen(usage);
                    if(tam > 1) usage[tam-1] = '\0';
                }
                
            }else if(!dentro_da_camera){
                if(!strcmp(cmd, "K")){

                    if(!chica_no_escritorio)
                    {
                        if(porta_da_direita){ // fechando porta direita, gasta enerfia
                            porta_da_direita = 0;
                            tam = strlen(usage);
                            usage[tam] = '#';
                            usage[tam+1] = '\0';

                        }else{ // abrindo porta direita, poupa energia
                            porta_da_direita = 1;
                            tam = strlen(usage);
                            if(tam > 1) usage[tam-1] = '\0';
                        }

                    }else if(porta_da_direita){
                        porta_da_direita = 1;
                        tam = strlen(usage);
                        if(tam > 1) usage[tam-1] = '\0';
                    }

                    
                }else if(!strcmp(cmd, "L")){

                    if(!chica_no_escritorio)
                    {
                        if(!Luz_direita){ 
                            Luz_direita = 1;

                            tam = strlen(usage);
                            usage[tam] = '#';
                            usage[tam+1] = '\0';

                            if(Luz_esquerda){
                                Luz_esquerda = 0;
                                tam = strlen(usage);
                                if(tam > 1) usage[tam-1] = '\0';
                            }

                        }else{
                            Luz_direita = 0;
                            tam = strlen(usage);
                            if(tam > 1) usage[tam-1] = '\0';
                        }

                    }else if(Luz_direita){
                        Luz_direita = 0;
                        tam = strlen(usage);
                        if(tam > 1) usage[tam-1] = '\0';
                    }

                }else if(!strcmp(cmd, "S")){ // porta fechada que gasta energia

                    if(!bonnie_no_escritorio)
                    {
                        if(porta_da_esquerda){
                            porta_da_esquerda = 0;
                            tam = strlen(usage);
                            usage[tam] = '#';
                            usage[tam+1] = '\0';
                        }
                        else{
                            porta_da_esquerda = 1;
                            tam = strlen(usage);
                            if(tam > 1) usage[tam-1] = '\0';
                        }

                    }else if(porta_da_esquerda){
                        porta_da_esquerda = 1;
                        tam = strlen(usage);
                        if(tam > 1) usage[tam-1] = '\0';
                    }

                    

                }else if(!strcmp(cmd, "A")){

                    if(!bonnie_no_escritorio)
                    {
                        if(!Luz_esquerda){
                            Luz_esquerda = 1;

                            tam = strlen(usage);
                            usage[tam] = '#';
                            usage[tam+1] = '\0';

                            if(Luz_direita){
                                Luz_direita = 0;
                                tam = strlen(usage);
                                if(tam > 1) usage[tam-1] = '\0';
                            }

                        }else{
                            Luz_esquerda = 0;
                            tam = strlen(usage);
                            if(tam > 1) usage[tam-1] = '\0';
                        }
                        
                    }else if(Luz_esquerda){
                        Luz_esquerda = 0;
                        tam = strlen(usage);
                        if(tam > 1) usage[tam-1] = '\0';
                    }


                } 
            }else{

                for(uint8_t i = 0; i < 11; i++){
                    if(!strcmp(cmd, cameras[i].camera)){

                        printf("\033[1;1H");
                        printf("                                     ");
                        printf("\033[1;1H");

                        if(xSemaphoreTake(xmutex, portMAX_DELAY) == pdTRUE){
                            strcpy(olhando, cameras[i].camera);
                            ver_camera(i);
                            xSemaphoreGive(xmutex);
                        }

                        i = 20;

                    }
                }
            }

            xSemaphoreGive(xSemaforo);
        }
    }
}

void vPrintYOU(void *pvParameters){
    for(;;){

        if(xSemaphoreTake(xSemaforo, portMAX_DELAY) == pdTRUE)
        {
            if(xSemaphoreTake(xmutex, portMAX_DELAY) == pdTRUE)
            {
                if(!dentro_da_camera)
                {

                    printf("\033[9;130H");
                    printf("\033[0;32mporta direita \033[0m");
                    if(porta_da_direita) printf("aberta ");
                    else printf("fechada");

                    printf("\033[10;130H");
                    printf("Luz direita ");
                    if(Luz_direita) printf("acessa ");
                    else printf("apagada");

                    printf("\033[9;0H");
                    printf("\033[0;32mporta esquerda \033[0m");
                    if(porta_da_esquerda) printf("aberta ");
                    else printf("fechada");

                    printf("\033[10;0H");
                    printf("Luz esquerda ");
                    if(Luz_esquerda) printf("acessa ");
                    else printf("apagada");
                }


                printf("\033[1;120H");
                printf("%d AM", hora);
                printf("\033[35;1H");
                if(Batery > 0)
                {
                    printf("Power Left: %d  \n", Batery);
                    printf("Usage: %s     \n", usage);
                }else{
                    printf("Power Left: 0\n");
                    printf("Usage:            \n");
                }

                if( (chica_encarando == 1) && (Luz_direita == 1) && (chica_no_escritorio == 0)){
                    printf("\033[11;130H");
                    printf("                             \n");
                    printf("\033[11;130H");
                    printf("CHICA ESTA TE ENCARANDO\n");
                }else{
                    printf("\033[11;130H");
                    printf("                             \n");
                }

                if( (bonnie_encarando == 1) && (Luz_esquerda == 1) && (bonnie_no_escritorio == 0)){
                    printf("\033[11;0H");
                    printf("                             \n");
                    printf("\033[11;0H");
                    printf("BONNIE ESTA TE ENCARANDO\n");
                }else{
                    printf("\033[11;0H");
                    printf("                                    \n");
                }

                xSemaphoreGive(xmutex);

            }

        }

        
        
            

    
    }
}

void vMoveAnimatronic(void *pvParameters){
    int prob;
    uint8_t tao_vendo_bixo = 0, camera_que_tao_vendo_bixo = 0;

    for(;;){
        if(xSemaphoreTake(xMove_Sem, portMAX_DELAY) == pdTRUE){
            
            // TODOS OS ifs(prob <= IA_animatronic) dentro da região critica!!!!!!
            if(xSemaphoreTake(xmutex, portMAX_DELAY) == pdTRUE)
            {
                prob = (rand()%20)+1;
                if(prob <= IA_CHICA){ 
                    if(!chica_encarando)
                    {
                        for(int i = 0; i < 11; i++){
                            if(cameras[i].possiveis_animatronics[2] == '3'){
                                cameras[i].possiveis_animatronics[2] = '0';
                    
                                    if(i == 0)
                                    {
                                        cameras[1].possiveis_animatronics[2] = '3';
                                        if(!strcmp(olhando, cameras[1].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 1;
                                        }

                                    }else if(i == 1)
                                    {
                                        cameras[6].possiveis_animatronics[2] = '3';
                                        if(!strcmp(olhando, cameras[6].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 6;
                                        }

                                    }else if(i != 9)
                                    {
                                        cameras[i+1].possiveis_animatronics[2] = '3';
                                        if(!strcmp(olhando, cameras[i+1].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = i+1;
                                        }

                                    }else{
                                        chica_encarando = 1;
                                        xSemaphoreGive(xSemaforo);
                                    }

                                
                                    if(!strcmp(olhando, cameras[i].camera)){
                                        tao_vendo_bixo = 1;
                                        camera_que_tao_vendo_bixo = i;
                                    }


                                    i = 12;

                            }
                        }
                    }else{

                        if((porta_da_direita) && (dentro_da_camera)){
                            chica_no_escritorio = 1;
                            Luz_direita = 0;
                            porta_da_direita = 1;
                            xSemaphoreGive(xSemaforo);
                        }else if( (!chica_no_escritorio) && (!porta_da_direita)){
                            prob = (rand()%100)+1;
                            if(prob <= 20)
                            {
                                cameras[8].possiveis_animatronics[2] = '3';
                                if(!strcmp(olhando, cameras[8].camera)){
                                    tao_vendo_bixo = 1;
                                    camera_que_tao_vendo_bixo = 8;
                                }

                            }else{
                                cameras[1].possiveis_animatronics[2] = '3';
                                if(!strcmp(olhando, cameras[1].camera)){
                                    tao_vendo_bixo = 1;
                                    camera_que_tao_vendo_bixo = 1;
                                }
                            }

                            chica_encarando = 0;
                            chica_no_escritorio = 0;
                            tempo_da_chica_encarando = 0;
                        }
                    }
                    

                    
                }

                prob = (rand()%20)+1;
                if(prob <= IA_BONNIE){
                    if(!bonnie_encarando)
                    {
                        for(int i = 0; i < 11; i++){
                            if(cameras[i].possiveis_animatronics[0] == '1'){
                                cameras[i].possiveis_animatronics[0] = '0';

                                if( (i == 0) || (i == 3))
                                {
                                    cameras[1].possiveis_animatronics[0] = '1';
                                    if(!strcmp(olhando, cameras[1].camera)){
                                        tao_vendo_bixo = 1;
                                        camera_que_tao_vendo_bixo = 1;
                                    }
                                }
                                else if(i == 1)
                                {
                                    prob = (rand()%2);

                                    if(prob == 0)
                                    {
                                        cameras[3].possiveis_animatronics[0] = '1';
                                        if(!strcmp(olhando, cameras[3].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 3;
                                        }

                                    }else{
                                        cameras[4].possiveis_animatronics[0] = '1';
                                        if(!strcmp(olhando, cameras[4].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 4;
                                        }
                                    }


                                }else if(i == 4)
                                {

                                    prob = (rand()%3);

                                    if(prob == 0)
                                    {
                                        cameras[5].possiveis_animatronics[0] = '1';
                                        if(!strcmp(olhando, cameras[5].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 5;
                                        }

                                    }else if(prob == 1){
                                        cameras[10].possiveis_animatronics[0] = '1';
                                        if(!strcmp(olhando, cameras[10].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 10;
                                        }
                                    }
                                    else{
                                        cameras[1].possiveis_animatronics[0] = '1';
                                        if(!strcmp(olhando, cameras[1].camera)){
                                            tao_vendo_bixo = 1;
                                            camera_que_tao_vendo_bixo = 1;
                                        }

                                    }

                                }else if(i == 10)
                                {
                                    cameras[4].possiveis_animatronics[0] = '1';
                                    if(!strcmp(olhando, cameras[4].camera)){
                                        tao_vendo_bixo = 1;
                                        camera_que_tao_vendo_bixo = 4;
                                    }

                                }else if(i == 5){
                                    bonnie_encarando = 1;
                                    xSemaphoreGive(xSemaforo);
                                }


                                if(!strcmp(olhando, cameras[i].camera)){
                                    tao_vendo_bixo = 1;
                                    camera_que_tao_vendo_bixo = i;
                                }

                                i = 12;
                            }
                        }
                    }else{
                        if( (porta_da_esquerda) && (dentro_da_camera)){
                            bonnie_no_escritorio = 1;
                            Luz_esquerda = 0;
                            porta_da_esquerda = 0;
                            xSemaphoreGive(xSemaforo);
                        }else if( (!bonnie_no_escritorio) && (!porta_da_esquerda)){
                            prob = (rand()%100)+1;
                            if(prob <= 60)
                            {
                                cameras[1].possiveis_animatronics[0] = '1';
                                if(!strcmp(olhando, cameras[1].camera)){
                                    tao_vendo_bixo = 1;
                                    camera_que_tao_vendo_bixo = 1;
                                }

                            }else if(prob <= 30)
                            {
                                cameras[10].possiveis_animatronics[0] = '1';
                                if(!strcmp(olhando, cameras[10].camera)){
                                    tao_vendo_bixo = 1;
                                    camera_que_tao_vendo_bixo = 10;
                                }

                            }else{

                                cameras[4].possiveis_animatronics[0] = '1';
                                if(!strcmp(olhando, cameras[4].camera)){
                                    tao_vendo_bixo = 1;
                                    camera_que_tao_vendo_bixo = 4;
                                }
                            } 

                            bonnie_encarando = 0;
                            bonnie_no_escritorio = 0;
                            tempo_do_bonnie_encarando = 0;
                        }
                    }

                }

                prob = (rand()%20)+1;
                if(prob <= IA_FREDDY){
                    for(int i = 0; i < 11; i++){
                        if(cameras[i].possiveis_animatronics[1] == '2'){
                            if( (strcmp(olhando, cameras[i].camera)) != 0)
                            {
                                cameras[i].possiveis_animatronics[1] = '0';

                                if(i == 0)
                                {
                                    cameras[1].possiveis_animatronics[1] = '2';
                                    if(!strcmp(olhando, cameras[1].camera)){
                                        tao_vendo_bixo = 1;
                                        camera_que_tao_vendo_bixo = 1;
                                    }

                                    printf("\033[15;90H");
                                    printf("RI RI RI RI RI\n");

                                }else if(i == 1)
                                {
                                    cameras[6].possiveis_animatronics[1] = '2';
                                    if(!strcmp(olhando, cameras[6].camera)){
                                        tao_vendo_bixo = 1;
                                        camera_que_tao_vendo_bixo = 6;
                                    }

                                    printf("\033[15;90H");
                                    printf("RI RI RI RI RI\n");

                                }else if(i != 9)
                                {
                                    cameras[i+1].possiveis_animatronics[1] = '2';
                                    if(!strcmp(olhando, cameras[i+1].camera)){
                                        tao_vendo_bixo = 1;
                                        camera_que_tao_vendo_bixo = i+1;
                                    }

                                    printf("\033[15;90H");
                                    printf("RI RI RI RI RI\n");

                                }else if( (porta_da_direita) && (!freddy_no_escritorio))
                                {
                                    freddy_no_escritorio = 1;
                                    printf("\033[15;90H");
                                    printf("RI RI RI RI RI\n");
                                    
                                }else if(!freddy_no_escritorio){
                                    cameras[8].possiveis_animatronics[1] = '2';
                                    printf("\033[15;90H");
                                    printf("PAM\n");
                                }
                                
                            }

                            i = 12;
                        }
                    }
                }

                prob = (rand()%20)+1;
                if(!dentro_da_camera){
                    if(prob <= IA_FOXY){
                        if(cameras[2].possiveis_animatronics[3] == '4')
                        {
                            cameras[2].possiveis_animatronics[3] = '0';
                            cameras[2].possiveis_animatronics[2] = '4';

                        }else if(cameras[2].possiveis_animatronics[2] == '4')
                        {
                            cameras[2].possiveis_animatronics[2] = '0';
                            cameras[2].possiveis_animatronics[1] = '4';

                        }else if(cameras[2].possiveis_animatronics[1] == '4')
                        {
                            cameras[2].possiveis_animatronics[1] = '0';
                            foxy_correndo = 1;
                            if(Batery > 3) xTaskNotifyGive(xHandleDaTaskAlvo);

                        }
                    }
                }


                if(tao_vendo_bixo){
                    faisca();
                    ver_camera(camera_que_tao_vendo_bixo);
                    tao_vendo_bixo = 0;
                }

                xSemaphoreGive(xmutex);
            }
            
 
        }
    }
}


void vBarulho(void *pvParameters){
    uint8_t imposto = 1;
    for(;;)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

        if(xSemaphoreTake(xmutex, portMAX_DELAY) == pdTRUE)
        {
            printf("\033[15;15H");
            printf(" TUM");
            sleep_ms(250);
            printf(" TUM");
            sleep_ms(250);
            printf(" TUM");
            sleep_ms(250);
            printf(" TUM");
            sleep_ms(250);
            printf("\033[15;90H");
            printf("                     \n");
            printf("\033[15;31H");
            printf(" TUM");
            sleep_ms(250);
            printf(" TUM");
            sleep_ms(250);
            printf(" TUM");
            sleep_ms(250);
            printf(" TUM");
            sleep_ms(250);
            printf("\033[15;15H");
            printf("                                      \n");

            Batery -= imposto;
            imposto+=5;

            if(porta_da_esquerda)
            {
                xTimerStop(xtimer, 0);
                printf("\033[2J\033[H");  
                printf("\033[9;70H");
                printf("MORREU PELO FOXY\n");
                sleep_ms(1000);
                printf("\033[10;70H");
                printf("MORREU PELO FOXY\n");
                sleep_ms(1000);
                printf("\033[11;70H");
                printf("MORREU PELO FOXY\n");
                sleep_ms(1000);
                printf("\033[12;70H");
                printf("MORREU PELO FOXY\n");
                sleep_ms(9000);
                watchdog_enable(1, 1);
                while (1);
            }else cameras[2].possiveis_animatronics[3] = '4';

            foxy_correndo = 0;
            
            xSemaphoreGive(xSemaforo);
            xSemaphoreGive(xmutex);
        }
        
    }
}


/*
para converter void *pvParameters para seu tipo: 
SEU_TIPO_DE_VARIAVEL *O_NOME_DENTRO_DA_TASK = (SEU_TIPO_DE_VARIAVEL *)pvParameters;


1A  0
1B  1
1C  2
5"  3
2A  4
2B  5
7"  6
6"  7
4A  8
4B  9
3"  10



JOGO: five nights at freddy's por comandos

task 1: recebe do usuario
task 2: acessa o tablet e mostra estados dos locais
task 3: alerta perigo
task 4: sorteia a cada x segundos aonde os animatronics vão estar
task 5: printa tudo do escritorio

timer:
descarrega bateria

fila:
guarda os comandos
exemplo:
será acessada pela task 1 e 2

mutex:
    garantir que as tasks não fassam printf() ao mesmo tempo

semaforo:
    liberar task 4 no tempo certo



   strcpy(destino, origem);

movimentação da chica:
1A -> 1B -> 7 -> 6 -> 4A -> 4B
0     1     6    7    8     9

   
movimentação do bonnie:
1A -> 1B -> 5 -> 2A -> 3 -> 2B
0     1     3    4     10    5

mais bonnie não é linear, ele pode fazer desvios:

SE ESTIVER NA 1A (0):
    100% de chance de ir para 1B (1)
    
SE ESTIVER NA 1B (1):
    50% de chance de ir para 2A (4)
    50% de chance de ir para 5 (3), SE ESTIVER AQUI SO VOLTA (1)

SE ESTIVER NA 2A (4):
    33% de chance de ir 2B (5)
    33% de chance de ir 3 (10) SE ESTIVER AQUI SO VOLTA (4)
    33% de chance de voltar 1B (1)


movimentação da fredy, sim a mesma da chica:
1A -> 1B -> 7 -> 6 -> 4A -> 4B
0     1     6    7    8     9

mais tem regras para se mover depois que 
ganha o sorteio ele ve se não tao vendo ele
se tiver ele não move

da risada toda vida que se move



tamanho do usage:

sempre esta com pelo menos uma barra
por conta do vetntilador do escritorio

Luz Esquerda = +1 Barra

Luz Direita = +1 Barra

Porta Esquerda Fechada = +1 Barra

Porta Direita Fechada = +1 Barra

Câmera Aberta = +1 Barra


so pode aver uma luz acessa por vez
se acender uma apaga a outra

luzes se apagam quando ligo a camera



task mover animatronic vs execute cmd (olhar CAM x):

se eu estou olhando o animatronic 
e ele move depois ocorre a faisca e ele não esta

ou eu olho e não tem animatronic depois ocorre faisca
e ele esta la, esse casso é perfeito

mas sem mutex:

suponha que existem a camera 'A' e 'B'
estou olhando a 'A' ele esta la
na hora ele quer se mover e vc troca para ver a 'B'

oq pode acontecer: a variavel "olhando", foi pega
estando com 'A' ocorre a faisca e ai volta para camera A
sendo que o usuario pediu pela 'B'
*/

