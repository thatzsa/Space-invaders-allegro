#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

#define FPS 60
#define SCREEN_W 960
#define SCREEN_H 540
#define GRASS_H 60
#define NAVE_W 100
#define NAVE_H 40
#define ALIEN_W 70
#define ALIEN_H 40
#define LINHAS 4
#define COLUNAS 7
#define NUM_ESTRELAS 600

typedef struct Nave {
    float x;
    float vel;
    int dir;
    int esq;
    ALLEGRO_COLOR cor;
    ALLEGRO_BITMAP *imagem;
} Nave;

typedef struct Alien {
    float x, y;
    float x_vel, y_vel;
    ALLEGRO_COLOR cor;
    ALLEGRO_BITMAP *imagem;
} Alien;

typedef struct Tiro{
	float x, y;
	float vel;
	int atirando;
	ALLEGRO_COLOR cor;
} Tiro;

typedef struct Estrela{
    float x, y;
    float brilho;
} Estrela;

 Estrela estrelas[NUM_ESTRELAS];

// Funções de inicialização

void initNave(Nave *nave) {
    nave->x = (SCREEN_W / 2);
    nave->vel = 10;
    nave->dir = 0;
    nave->esq = 0;
    nave->cor = al_map_rgb(215, 8, 50);
}

void initAliens(Alien aliens[LINHAS][COLUNAS]) {

    int largura_total = COLUNAS * ALIEN_W + (COLUNAS - 1) * 30; 
    int altura_total = LINHAS * ALIEN_H + (LINHAS - 1) * 30;
    int inicio_x = (SCREEN_W - largura_total) / 2;
	//50 é a margem superior da tela

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            aliens[i][j].x = inicio_x + j * (ALIEN_W + 30); // espç horizontal
            aliens[i][j].y = 50 + i * (ALIEN_H + 30); // espç vertical
            aliens[i][j].x_vel = 4;
            aliens[i][j].y_vel = 5;
            aliens[i][j].cor = al_map_rgb(8, 215, 8);
        }
    }
}

void initTiro(Tiro *tiro){
	tiro->x = 0;
	tiro->y = 0;
	tiro->vel = 9;
	tiro->atirando = 0;
	tiro->cor = al_map_rgb(255, 255, 255);
}

void initEstrelas(){
    for (int i=0; i< NUM_ESTRELAS; i++){
        estrelas[i].x= rand()% SCREEN_W;
        estrelas[i].y= rand()% SCREEN_H;
        estrelas[i].brilho = 200 + rand()% 56;
    }
}

// Funções de desenho

void draw_cenario(ALLEGRO_BITMAP* planeta_imagem) {
    al_clear_to_color(al_map_rgb(0, 0, 0));
    if (planeta_imagem){
         al_draw_bitmap(planeta_imagem, SCREEN_W, GRASS_H, 0);
          al_draw_scaled_bitmap(planeta_imagem, 0, 0,                                
                              al_get_bitmap_width(planeta_imagem), 
                              al_get_bitmap_height(planeta_imagem), 0,                                 
                              SCREEN_H - GRASS_H, SCREEN_W, GRASS_H, 0);
    }
    else
    al_draw_filled_rectangle(0, SCREEN_H - GRASS_H, SCREEN_W, SCREEN_H, al_map_rgb(16, 37, 122));
}

void draw_nave(Nave nave, ALLEGRO_BITMAP* nave_imagem) {
    if (nave_imagem) {
        float draw_x = nave.x - al_get_bitmap_width(nave_imagem) / 2;
        float draw_y = (SCREEN_H - GRASS_H / 2) - al_get_bitmap_height(nave_imagem);
        al_draw_bitmap(nave_imagem, draw_x, draw_y, 0);
    } else {
        float y_base = SCREEN_H - GRASS_H / 2;
        al_draw_filled_triangle(nave.x, y_base - NAVE_H,
                                nave.x - NAVE_W / 2, y_base,
                                nave.x + NAVE_W / 2, y_base,
                                nave.cor);
    }
}

void draw_alien(Alien alien, ALLEGRO_BITMAP *imagem_original, ALLEGRO_BITMAP *imagem_resized) {
    if (imagem_resized) {
        al_draw_bitmap(imagem_resized, alien.x, alien.y, 0);
    } else if (imagem_original) {
        al_draw_bitmap(imagem_original, alien.x, alien.y, 0);
    } else {
        al_draw_filled_rectangle(alien.x, alien.y,
                                  alien.x + ALIEN_W, alien.y + ALIEN_H,
                                  alien.cor);
    }
}
void draw_aliens(Alien aliens[][COLUNAS], ALLEGRO_BITMAP *imagem_original, ALLEGRO_BITMAP *imagem_resized) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            draw_alien(aliens[(int)i][j], imagem_original, imagem_resized);
        }
    }
}

void draw_tiro(Tiro tiro){
	if (tiro.atirando){
		al_draw_filled_rectangle(tiro.x - 2, tiro.y - 10, 
								tiro.x + 2, tiro.y, 
								tiro.cor);
	}

}

void draw_pontuacao(ALLEGRO_FONT *fonte, int pontuacao){
	al_draw_textf(fonte, al_map_rgb(23,235,23), 10, 10, 0,
				 "Pontuação: %d", pontuacao);

}

void draw_recorde(ALLEGRO_FONT *fonte, int recorde){
	al_draw_textf(fonte, al_map_rgb(255,73,127), 10, 40, 0,
				 "Recorde: %d", recorde);

}

void draw_estrelas(){
    for (int i=0; i<NUM_ESTRELAS; i++){
        al_draw_pixel(estrelas[i].x, estrelas[i].y,
                      al_map_rgb(estrelas[i].brilho,
                                 estrelas[i].brilho,
                                 estrelas[i].brilho));
    }
}

// Funções de atualização
void update_nave(Nave *nave) {
    if (nave->dir && nave->x + NAVE_W / 2 + nave->vel <= SCREEN_W) {
        nave->x += nave->vel;
    }

    if (nave->esq && nave->x - NAVE_W / 2 - nave->vel >= 0) {
        nave->x -= nave->vel;
    }
}

void update_aliens(Alien aliens[LINHAS][COLUNAS]) {
    int inverter = 0;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
			if (aliens[i][j].x >=0){
            if (aliens[i][j].x + ALIEN_W + aliens[i][j].x_vel > SCREEN_W || aliens[i][j].x + aliens[i][j].x_vel < 0) {
                inverter = 1; // inverte a direção de todos e desce uma linha
            }
        }
    }
}
	float nova_velocidade = aliens[0][0].x_vel;
	if (inverter)
		nova_velocidade *= -1;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
			if (aliens[i][j].x >=0){
            if (inverter) {
                aliens[i][j].y += aliens[i][j].y_vel;
                aliens[i][j].x_vel *= -1;
            }
            aliens[i][j].x += aliens[i][j].x_vel;
         }
      }
   }
}

void update_tiro(Tiro *tiro){
	if (tiro->atirando){
		tiro->y -= tiro->vel;
		if (tiro->y < 0){
			tiro->atirando = 0;
		}
	}
}

void update_estrelas() {
    for (int i = 0; i < NUM_ESTRELAS; i++) {
        float variacao = (rand() % 7) - 3; 
        estrelas[i].brilho += variacao;

        if (estrelas[i].brilho > 255)
            estrelas[i].brilho = 255;
        if (estrelas[i].brilho < 200)
            estrelas[i].brilho = 200;
    }
}


void colisao_tiro_aliens(Tiro *tiro, Alien aliens[LINHAS][COLUNAS], 
	int *aliens_mortos, int *pontuacao) {
    if (!tiro->atirando) return;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            Alien *a = &aliens[i][j];

            if (a->x >= 0) { // alien vivo
                if (tiro->x >= a->x && tiro->x <= a->x + ALIEN_W &&
                    tiro->y >= a->y && tiro->y <= a->y + ALIEN_H) {
                    
                    a->x = -100; // remove alien da tela
                    tiro->atirando = 0;
					(*aliens_mortos)++;
					*pontuacao += 100;
                    return;
                }
            }
        }
    }
}

//fim do jogo (colisão)
int colisao_alien_canhao(Alien aliens[LINHAS][COLUNAS], Nave nave) {
    float y_canhao = SCREEN_H - GRASS_H / 2 - 80; // y da ponta do canhão

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
			if (aliens[i][j].x >= 0){
            if (aliens[i][j].y + ALIEN_H >= y_canhao) {
				if (aliens[i][j].x + ALIEN_W >= nave.x - NAVE_W/2 &&
				aliens[i][j].x <= nave.x + NAVE_W/2)
                return 1; 
            }
        }
    }
}
    return 0;
}


int colisao_alien_solo(Alien aliens[LINHAS][COLUNAS]) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (aliens[i][j].y + ALIEN_H > SCREEN_H - GRASS_H) {
                return 1;
            }
        }
    }
    return 0;
}

//recorde
int ler_recorde(const char *arquivo) {
    FILE *hs = fopen(arquivo, "r");
    int r = 0;

    if (hs != NULL) {
        fscanf(hs, "%d", &r);
        fclose(hs);
    }

    return r;
}

void salvar_recorde(const char *arquivo, int novo_recorde) {
    FILE *hs = fopen(arquivo, "w");
    if (hs != NULL) {
        fprintf(hs, "%d", novo_recorde);
        fclose(hs);
    }
}

// tela inicio

void menu_inicial(ALLEGRO_DISPLAY *display) {

    ALLEGRO_BITMAP *background_image = al_load_bitmap("menu.png");
    if (!background_image) {
        fprintf(stderr, "Erro ao carregar a imagem de fundo do menu! Verifique o caminho.\n");
    return;
    }

	ALLEGRO_SAMPLE *musica_menu = al_load_sample("musica_menu.ogg"); 
    if (!musica_menu) {
        fprintf(stderr, "Erro ao carregar musica do menu.\n");
    } else {
        al_play_sample(musica_menu, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_LOOP, NULL);
    }

    ALLEGRO_TIMER *timer_menu = al_create_timer(1.0 / 60);
    ALLEGRO_EVENT_QUEUE *fila_menu = al_create_event_queue();

    al_register_event_source(fila_menu, al_get_display_event_source(display));
    al_register_event_source(fila_menu, al_get_timer_event_source(timer_menu));
    al_register_event_source(fila_menu, al_get_keyboard_event_source());

    bool sair = false;

    al_start_timer(timer_menu);

    while (!sair) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(fila_menu, &ev);

        if (ev.type == ALLEGRO_EVENT_TIMER) {
                al_draw_scaled_bitmap(background_image,
                                  0, 0, al_get_bitmap_width(background_image), 
                                  al_get_bitmap_height(background_image),
                                  0, 0, SCREEN_W, SCREEN_H, 0);

            al_flip_display();
        } 
        else if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER)
                sair = true;
        } else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            exit(0);
        }
    }

	al_stop_samples(); 
	al_destroy_sample(musica_menu);
    al_destroy_timer(timer_menu);
    al_destroy_event_queue(fila_menu);
    al_destroy_bitmap(background_image);
}

// tela final

void tela_final(ALLEGRO_DISPLAY *display, int pontuacao, int venceu){
	
	ALLEGRO_FONT *fonte = al_load_font("silkscreen.ttf", 40, 0);
	if (!fonte) {
        fprintf(stderr, "Falha ao carregar a fonte para tela final!\n");
        return;
	}
	int recorde = 0;
    FILE *f = fopen("recorde.txt", "r");
    if (f) {
        fscanf(f, "%d", &recorde);
        fclose(f);
    }
    int novo_recorde = 0;
    if (pontuacao > recorde) {
        novo_recorde = 1;
        f = fopen("recorde.txt", "w");
        if (f) {
            fprintf(f, "%d", pontuacao);
            fclose(f);
        }
    }

    al_clear_to_color(al_map_rgb(0, 0, 0));

    const char* mensagem = venceu ? "VITÓRIA!" : "GAME OVER";
    al_draw_text(fonte, al_map_rgb(255, 225, 20), SCREEN_W / 2, 100, ALLEGRO_ALIGN_CENTER, mensagem);

    char texto_pontuacao[50];
    sprintf(texto_pontuacao, "Pontuacao: %d", pontuacao);
    al_draw_text(fonte, al_map_rgb(29, 236, 14), SCREEN_W / 2, 200, ALLEGRO_ALIGN_CENTER, texto_pontuacao);

    char texto_recorde[50];
    sprintf(texto_recorde, "Recorde: %d", recorde);
    al_draw_text(fonte, al_map_rgb(255, 1, 95), SCREEN_W / 2, 260, ALLEGRO_ALIGN_CENTER, texto_recorde);

    if (novo_recorde) {
        al_draw_text(fonte, al_map_rgb(255, 1, 95), SCREEN_W / 2, 320, ALLEGRO_ALIGN_CENTER, " UAU!! NOVO RECORDE!");
    }

    al_draw_text(fonte, al_map_rgb(180, 180, 180), SCREEN_W / 2, 400, ALLEGRO_ALIGN_CENTER, "SPACE INVADERS");
	
	al_flip_display();
	// pra tela ficarcongelada
	ALLEGRO_EVENT_QUEUE *fila = al_create_event_queue();
    al_register_event_source(fila, al_get_display_event_source(display));
    al_register_event_source(fila, al_get_keyboard_event_source());

    int aguardando = 1; 
    while (aguardando) { 
        ALLEGRO_EVENT ev;
        al_wait_for_event(fila, &ev); 

        // cliques de fechar
        if (ev.type == ALLEGRO_EVENT_KEY_DOWN && ev.keyboard.keycode == ALLEGRO_KEY_ESCAPE)
            aguardando = 0;
        else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
            aguardando = 0;
    }

    al_destroy_event_queue(fila);
    al_destroy_font(fonte);
}
   
int main(int argc, char **argv) {

    ALLEGRO_DISPLAY *display = NULL;
    ALLEGRO_EVENT_QUEUE *event_queue = NULL;
    ALLEGRO_TIMER *timer = NULL;

    Nave nave;
    Alien aliens[LINHAS][COLUNAS];
	Tiro tiro;
	int aliens_mortos = 0;
	int pontuacao = 0;
	int recorde = ler_recorde("recorde.txt");
    int new_alien_w = 60;
    int new_alien_h = 35;
    int new_nave_w = 130;
    int new_nave_h = 80;

    printf("Iniciando o jogo...\n");

    // inicializa o Allegro
    if (!al_init()) {
        fprintf(stderr, "failed to initialize allegro!\n");
        return -1;
    }

    // inicializa o módulo de primitivas do Allegro
    if (!al_init_primitives_addon()) {
        fprintf(stderr, "failed to initialize primitives!\n");
        return -1;
    }

    // instala o teclado
    if (!al_install_keyboard()) {
        fprintf(stderr, "failed to install keyboard!\n");
        return -1;
    }

    //fonte
	ALLEGRO_FONT *fonte = NULL;

	al_init_font_addon();
	al_init_ttf_addon();
	
	fonte = al_load_font("silkscreen.ttf", 24, 0);
	  
	if (!fonte) {
    fprintf(stderr, "failed to load font!\n");
    return -1;
	}

	//carregar imagens no jogo
	if(!al_init_image_addon()){
		fprintf(stderr, "failed to initialize image module!\n");
		return -1;
	}

    ALLEGRO_BITMAP *img_alien = al_load_bitmap("alien.png");
    if (!img_alien) {
    fprintf(stderr, "Erro ao carregar a imagem do alien!\n");
    return -1;
    }

    ALLEGRO_BITMAP *resized_alien = al_create_bitmap(new_alien_w, new_alien_h);
    if (!resized_alien) {
        fprintf(stderr, "Erro ao criar o bitmap redimensionado do alien!\n");
        al_destroy_bitmap(img_alien); 
        return -1;
    }

    ALLEGRO_BITMAP *old_target = al_get_target_bitmap();

    al_set_target_bitmap(resized_alien);
    al_clear_to_color(al_map_rgba(0, 0, 0, 0)); 

    al_draw_scaled_bitmap(img_alien,
                          0, 0, al_get_bitmap_width(img_alien), al_get_bitmap_height(img_alien),
                          0, 0, new_alien_w, new_alien_h, 0);
    
    al_set_target_bitmap(old_target);

    ALLEGRO_BITMAP *img_nave = al_load_bitmap("nave.png");
    if (!img_nave) {
    fprintf(stderr, "Erro ao carregar a imagem da nave!\n");
    return -1;
    }

    ALLEGRO_BITMAP *resized_nave = al_create_bitmap(new_nave_w, new_nave_h);
    if (!resized_nave) {
    fprintf(stderr, "Erro ao criar o bitmap redimensionado da nave!\n");
    al_destroy_bitmap(img_nave);
    return -1;
    }

    al_set_target_bitmap(resized_nave);
    al_clear_to_color(al_map_rgba(0, 0, 0, 0));

    al_draw_scaled_bitmap(img_nave,
                        0, 0, al_get_bitmap_width(img_nave), al_get_bitmap_height(img_nave),
                        0, 0, new_nave_w, new_nave_h, 0);

    al_set_target_bitmap(old_target);

    ALLEGRO_BITMAP *img_planeta = al_load_bitmap("planeta.png");
    if (!img_planeta) {
    fprintf(stderr, "Erro ao carregar a imagem do planeta!\n");
    return -1;
    }

	// musicas
	al_init_acodec_addon();
	al_install_audio();
	al_reserve_samples(10);

    display = al_create_display(SCREEN_W, SCREEN_H);
    printf("Display criado com sucesso!\n");

    if (!display) {
        fprintf(stderr, "failed to create display!\n");
        return -1;
    }

    timer = al_create_timer(1.0 / FPS);
    if (!timer) {
        fprintf(stderr, "failed to create timer!\n");
        return -1;
    }

    event_queue = al_create_event_queue();
    if (!event_queue) {
        fprintf(stderr, "failed to create event_queue!\n");
        al_destroy_display(display);
        return -1;
    }

    al_register_event_source(event_queue, al_get_display_event_source(display));
    al_register_event_source(event_queue, al_get_timer_event_source(timer));
    al_register_event_source(event_queue, al_get_keyboard_event_source());

	// nao tirar inits daqui
    initNave(&nave);
    initAliens(aliens);
	initTiro(&tiro);
    initEstrelas();

	menu_inicial(display);
    printf("Saiu do menu...\n");

    //musicas dnv

        ALLEGRO_SAMPLE *jogo = al_load_sample("jogo.ogg");
	if (!jogo) {
    fprintf(stderr, "Erro ao carregar a musica do jogo.\n");
    }
    else {
    al_play_sample(jogo, 1.0, 0.0, 1.0, ALLEGRO_PLAYMODE_LOOP, NULL);
}
    al_start_timer(timer);

    int playing = 1;

    bool redraw = false;

while (playing) {
    ALLEGRO_EVENT ev;
    al_wait_for_event(event_queue, &ev);

    if (ev.type == ALLEGRO_EVENT_TIMER) {
        update_nave(&nave);
        update_aliens(aliens);
        update_tiro(&tiro);
        update_estrelas();
        colisao_tiro_aliens(&tiro, aliens, &aliens_mortos, &pontuacao);
        redraw = true;

        // fim do jogo

        if (colisao_alien_canhao(aliens, nave) || colisao_alien_solo(aliens)) {
            playing = false;
        }

        if (aliens_mortos == LINHAS * COLUNAS) {
            playing = false;
        }
    }
    else if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
        playing = false;
    }

    // teclas usadas

    else if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
        switch (ev.keyboard.keycode) {
            case ALLEGRO_KEY_A:
            case ALLEGRO_KEY_LEFT:
                nave.esq = 1;
                break;
            case ALLEGRO_KEY_D:
            case ALLEGRO_KEY_RIGHT:
                nave.dir = 1;
                break;
            case ALLEGRO_KEY_SPACE:
                if (!tiro.atirando) {
                    tiro.atirando = 1;
                    tiro.x = nave.x;
                    tiro.y = SCREEN_H - GRASS_H / 2 - NAVE_H;
                }
                break;
        }
    }
    else if (ev.type == ALLEGRO_EVENT_KEY_UP) {
        switch (ev.keyboard.keycode) {
            case ALLEGRO_KEY_A:
            case ALLEGRO_KEY_LEFT:
                nave.esq = 0;
                break;
            case ALLEGRO_KEY_D:
            case ALLEGRO_KEY_RIGHT:
                nave.dir = 0;
                break;
        }
    }

    if (redraw && al_is_event_queue_empty(event_queue)) {
        draw_cenario(img_planeta);
        draw_estrelas();
        draw_nave(nave, resized_nave);
        draw_aliens(aliens, img_alien, resized_alien);
        draw_tiro(tiro);
        draw_pontuacao(fonte, pontuacao);
        draw_recorde(fonte, recorde);
        al_flip_display();
        redraw = false;
    }
}
	// fim do while aq
	
		int venceu = (aliens_mortos == LINHAS * COLUNAS);
		tela_final(display, pontuacao, venceu);

	al_stop_samples(); 
	al_destroy_sample(jogo); 
    al_destroy_timer(timer);
    al_destroy_display(display);
    al_destroy_event_queue(event_queue);
	al_destroy_font(fonte);
    al_destroy_bitmap(img_alien);
    al_destroy_bitmap(resized_alien); 
    al_destroy_bitmap(img_nave);
    al_destroy_bitmap(resized_nave);
    
    return 0;
}