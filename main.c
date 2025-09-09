#include <stdio.h>          
#include "mymemory.h"       

int main()
{
    printf("Inicializando pool de memória com 1000 bytes...\n");  
    mymemory_t *memory = mymemory_init(1000);                     
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");                                                  

    printf("Alocando vetor v com 32 inteiros...\n");             
    int *v = mymemory_malloc(memory, sizeof(int) * 32);           
    for (int i = 0; i < 32; i++) {                               
        printf("v[%d] = %d\n", i, v[i]);                        
    }
    mymemory_display(memory);                                      // mostra o estado atual do pool 
    mymemory_stats(memory);                                       
    printf("\n");

    printf("Alocando vetor v2 com 16 inteiros...\n");             
    int *v2 = mymemory_malloc(memory, sizeof(int) * 16);          
    for (int i = 0; i < 16; i++) {                               
        v2[i] = (i + 1) * 10;
        printf("v2[%d] = %d\n", i, v2[i]);                        
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Liberando o vetor v...\n");                           
    mymemory_free(memory, v);                                      
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Alocando vetor str com 16 caracteres...\n");          
    char *str = mymemory_malloc(memory, sizeof(char) * 16);       
    if (str != NULL) {                                            
        for (int i = 0; i < 15; i++) {                            
            str[i] = 'A' + (i % 26);
        }
        str[15] = '\0';                                            
        printf("str = \"%s\"\n", str);                             
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Alocando 50 blocos pequenos de 10 bytes...\n");       
    void* blocos[50];                                              
    for (int i = 0; i < 50; i++) {                                
        blocos[i] = mymemory_malloc(memory, 10);
        if (blocos[i] == NULL) {                                  
            printf("Falha ao alocar bloco %d\n", i);
            break;
        }
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Tentando alocar bloco grande de 900 bytes (provável falha)...\n"); 
    void *grande = mymemory_malloc(memory, 900);
    if (grande == NULL) {                                          
        printf("Alocação falhou conforme esperado.\n");
    } else {
        printf("Alocação grande sucedida (improvável).\n");       
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Liberando blocos 10, 11, 12...\n");                   
    for (int i = 10; i <= 12; i++) {                              
        mymemory_free(memory, blocos[i]);
        blocos[i] = NULL;                                          
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Alocando bloco de 25 bytes (deve caber nos buracos)...\n"); 
    void *buraco = mymemory_malloc(memory, 25);
    if (buraco != NULL) {                                          
        printf("Alocação em buraco sucedida.\n");
    } else {
        printf("Alocação em buraco falhou.\n");
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Tentando liberar ponteiro NULL (deve ser seguro)...\n");  
    mymemory_free(memory, NULL);
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Testando alinhamento com int e char...\n");            
    int *p_int = mymemory_malloc(memory, sizeof(int));             
    char *p_char = mymemory_malloc(memory, sizeof(char));          
    printf("Endereço int: %p, char: %p\n", (void*)p_int, (void*)p_char); 
    mymemory_display(memory);                                       
    mymemory_stats(memory);                                         
    printf("\n");

    printf("Liberando todos os blocos pequenos restantes...\n");   
    for (int i = 0; i < 50; i++) {                                 
        if (blocos[i] != NULL) {
            mymemory_free(memory, blocos[i]);
            blocos[i] = NULL;
        }
    }
    if (buraco != NULL) {                                          
        mymemory_free(memory, buraco);
    }
    if (p_int != NULL) {                                           
        mymemory_free(memory, p_int);
    }
    if (p_char != NULL) {                                          
        mymemory_free(memory, p_char);
    }
    if (v2 != NULL) {                                              
        mymemory_free(memory, v2);
    }
    if (str != NULL) {                                             
        mymemory_free(memory, str);
    }
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("\n");

    printf("Liberando toda a memória...\n");                       
    mymemory_release(memory);                                      
    mymemory_display(memory);                                      
    mymemory_stats(memory);                                        
    printf("Fim da execução.\n");                                  

    return 0;                                                      
}
