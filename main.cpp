#define _USE_MATH_DEFINES
#include<math.h>
#include<stdio.h>
#include<string.h>
#include <time.h>    // do uzycia RAND()
#include <stdlib.h>

extern "C" {
#include <SDL.h>
#include <SDL_main.h>
}

#define SCREEN_WIDTH	640
#define SCREEN_HEIGHT	480
#define FULL_WIDTH      1280

//combo constants 
#define DD_dash 1
#define AA_dash 2
#define ER_Atack 3
#define EEE_Atack 4
#define MAX_BUFOR 10

//stałe dla gracza
#define PLAYER_SPAWN_Y 300.0
#define PLYER_SPEED 200.0
#define PLAYER_SCALE 100
#define VELOCITY_JUMP 300.0
#define MAX_HIGH_JUMP 80.0
#define PLAYER_HP 100
#define INITIAL_MULTI 1
//stale dla enemy
#define ENEMY_SPEED_0 85.0
#define ENEMY_SPEED_1 115.0
#define ENEMY_SCALE_H 100
#define ENEMY_HP 100
#define INITIAL_POS_Y_0 300.0
#define INITIAL_POS_X_0 200.0
#define INITIAL_POS_Y_1 200.0
#define INITIAL_POS_X_1 1100.0
//stlae ruchu (MOVE_PLAYER)
#define BLACK_ANI_TIME 3.0
#define KNIGHT_ANI_TIME 2.0
#define WALK_ANI 0.15
#define TWO_HALF_D 40.0
#define DOLNA_GRANICA 398.0
#define GORNA_GRANICA 120.0
#define SCALE_ENEMY 30.0
//pozycja enemy(update_enemy)
#define WROG_CHODZI 0 
#define WROG_PATROL 1
#define PRAWO 3
#define LEWO 2
#define DOL 0
#define PRZOD 1
#define ODLEGLOSC_OD_GRACZA_X 40.0
#define ODLEGLOSC_OD_GRACZA_Y 50.0
//pozycja damage i zadawanie damage(damage_handle)
#define RANGE_E 60
#define RANGE_R 120
#define DAMAGE_E 2
#define DAMAGE_R 10
#define ODLEGLOSC_MIECZA_OD_GRACZA 40
#define HIT_TIMER 0.5
#define ENEMY_HITBOX_W  40   // Szerokość hitboxa wroga
#define ENEMY_HITBOX_H  80   // Wysokość hitboxa wroga
#define ENEMY_OFFSET_Y  20   // Przesunięcie hitboxa wroga w górę
#define SAFE_TIMER 1.0
#define ENEMY_DAMAGE_TO_PLAYER 5
//skok 
#define sleep_jump  0  
#define start_jump  1  
#define stop_jump  2
//combo i odlfgolosc dasha 
#define MAX_NR_KEY_COMBO 3
#define dash_far 120.0
//bufor fazy atakow i czy skacze i oblsuga wyscia 
#define DEFbufor_timer 0.5
#define atak_E 1 
#define atak_R 2
#define YES_jump 1
#define NO_jump 0 
#define QUIT 1
//czas ataku i ilosc kaltek 
#define ATAK_FRAMES 8 
#define DURATION_ATAK_E 0.5
#define DURATION_ATAK_R 1.0
//lifebar
#define HUD_MARGIN_X 20   
#define HUD_TEXT_Y 8    
#define HUD_BAR_Y 20   

#define BAR_WIDTH 104  
#define BAR_HEIGHT 14   
#define BAR_BORDER   2    
#define BAR_INNER_HEIGHT 10

//debug bufor

#define DEBUG_POS_X 10 
#define DEBUG_POS_Y_TITLE 150  
#define DEBUG_POS_Y_BUFFER 162  
#define DEBUG_POS_Y_ACTION 174  

#define DEBUG_STR_SIZE 100  
#define DEBUG_ACTION_SIZE 64   


// --- STRUKTURY ---

typedef struct {
    double x_c_p;       // x gracza 
    double y_c_p;       // y gracza 
    double speed;       // speed gracza 
    int directory_x;    // kierunek , w którym gracz sie posuwa aktualnie 
    int directory_y;    // 
	int scale_height;   // wysokosc gracza imitacja 3D
	int kierunek; 
	double anim_timer; //odliczanie czasu animacji
	int klatka_animacji;
	//do skoku 
	int faza_skoku; //0 nie ma ; 1 wzoszeie sie ; 2 opadanie ;
	double coordinates_of_jump;
	double vel_jump; 
	double max_H_jump;
	//animacja ataku E i R 
	int faza_ataku; // dla e to 1 dla r to 2 
	double  czas_ataku_E;
	double czas_ataku_R;
	//czy gracz sie rusza 
	int czy_ruch;
	int czy_stun;
	double stun_timer;
	//bufor combo
	int bufor[MAX_BUFOR];
	int count_bufor;
	double bufor_timer;
	char current_action[50]; // nazwa jakie
	int czy_capture_dev;
	//EEE combo 
	int black_animation;
	double black_ani_time;
	//ERE cobmo 
	int knight_ani;
	double knight_ani_timer;
	//zycie gracza , punkt do hitboxow 
	int curruent_hp;
	int max_hp;
	int mulitplier; //kazde uderznie bez oberwania to 2x
	double safe_time; 


} PLAYER;

typedef struct {
	double current_x;
	int max_Left;
	int max_Right;
}CAMERA; 

typedef struct {
	int type ; // 0 to hunter chodzacy za 2 to hunter daszujacy 
	double x_Enemy;
	double y_Enemy;
	double speed;
	// Animacja 
    int klatka_animacji;
    double anim_timer;
    int kierunek;       
    int scale_height;     
    
    SDL_Surface* sprite;
	SDL_Surface* sprite_FAST;

	int stan2;
	double czas_rush;
	double  rush_dx;
	double patrol_dy;
	int start_X;

	int current_hp; 
	int max_hp;
	double hit_timer ;
	int czy_dead;
	


}ENEMY;



void player_Init(PLAYER * gracz){
	gracz->x_c_p = FULL_WIDTH / 2;
	gracz->y_c_p = PLAYER_SPAWN_Y;     // tutaj nie uzwyac SCREEN_HEIGHT bo gracz moze poruszac sie tylko po podłodze 
	gracz->speed = PLYER_SPEED;     
	gracz->directory_x = 0;
	gracz->directory_y = 0;
	gracz->scale_height = PLAYER_SCALE; // Bazowa wielkość na starcie
	gracz->kierunek = 0;
	gracz->czy_ruch = 0 ;
	//animacja gracza
	gracz->klatka_animacji = 0;
	gracz->anim_timer = 0;
	//animacja skoku 
	gracz->coordinates_of_jump=0.0;
	gracz->faza_skoku = 0 ;
	gracz->vel_jump = VELOCITY_JUMP;
	gracz->max_H_jump = MAX_HIGH_JUMP;
	//animacja ataku E
	gracz->faza_ataku= 0 ;//tak jak u mnie przy skosku 0 to bedzie zwykła animacja bez ataku ; 1 to rozpoczecie ataku 
	gracz->czas_ataku_E = 0.0;
	gracz->czas_ataku_R = 0.0;
	gracz->czy_stun = 0 ;
	gracz->stun_timer = 0.0;
	//buffer 
	for (int i = 0 ; i < MAX_BUFOR ; i++)
	gracz->bufor[i] = 0 ; 
	strcpy(gracz->current_action, "BRAK");
	gracz->count_bufor = 0;
	gracz->bufor_timer = 0.0;
	gracz->czy_capture_dev = 0;
	//animation combo 
	gracz->black_animation = 0 ; 
	gracz->black_ani_time = 0.0;
	gracz->knight_ani = 0 ;
	gracz->knight_ani_timer = 0.0;
	//zadanie pasek i hitobxy obrazenia i zycie 
	gracz->curruent_hp = PLAYER_HP;
	gracz->max_hp = PLAYER_HP;
	gracz->mulitplier = INITIAL_MULTI ;
	gracz->safe_time = 0.0;

	
}

void Init_enemy(ENEMY * wampir , int type_Enemy , double x , double y)
{
	wampir->type = type_Enemy;
    wampir->x_Enemy = x;
    wampir->y_Enemy = y ;
	if (wampir->type==0)
    wampir->speed = ENEMY_SPEED_0; 
	else 
	wampir->speed = ENEMY_SPEED_1;
    wampir->klatka_animacji = 0;
    wampir->anim_timer = 0;
    wampir->kierunek = 0;
    wampir->scale_height = ENEMY_SCALE_H;
	//wampir 2 
	wampir->stan2 = 0 ; //zaczyna od patrolu logicznie 
	wampir->patrol_dy = 1; //zaczyna rucehm w dol
	wampir->rush_dx = -1.0; //szarza initally w lewo ; bo spaleni sie daleko po prawej stronie 
	wampir->start_X = x;

	wampir->sprite = NULL;
    wampir->sprite_FAST = NULL;


	if(wampir->type==0)
    wampir->sprite = SDL_LoadBMP("./vampir.bmp"); 
	//rush wampir
	else
	wampir->sprite_FAST= SDL_LoadBMP("./vampir2.bmp");
	//zadanie , z dodawaniem hitboxow 
	wampir->current_hp =ENEMY_HP ;
	wampir->max_hp =ENEMY_HP;
	wampir->hit_timer = 0.0;
	wampir->czy_dead = 0;
	
    
}
void camera_Init(CAMERA* cam )
{
	cam->current_x=0;
	cam->max_Right=FULL_WIDTH-SCREEN_WIDTH;//tutaj kamera dochodzi do polowa przed sciana dlatego puscza kamera i blokuje sie na scianie 
	cam->max_Left=0; //to samo ale od lewej 
}
void ResetGame(PLAYER *gracz, ENEMY *wrogowie, CAMERA *camera, double *worldTime) {

    player_Init(gracz);
    
    *worldTime = 0.0;

    camera_Init(camera);


    Init_enemy(&wrogowie[0], 0, INITIAL_POS_X_0, INITIAL_POS_Y_0);  
    Init_enemy(&wrogowie[1], 1, INITIAL_POS_X_1, INITIAL_POS_Y_1);  
}


int move_player_effects(PLAYER *gracz, double delta , SDL_Surface *sprite) {
    //if (gracz->faza_ataku == 1 || gracz->faza_ataku==2) return; //blokuje zeby nie klocil sie z animacja ataku 
    gracz->bufor_timer += delta; //czas buforu 
    if(gracz->black_animation == 1) //zamiana tego bedziee zadawał 2x damage 
    {
        gracz->black_ani_time+=delta;
        if(gracz->black_ani_time>BLACK_ANI_TIME)
        {
            SDL_SetSurfaceColorMod(sprite, 255, 255, 255);
            gracz->black_ani_time= 0.0;
            gracz->black_animation = 0;
            
        }
        else 
        if(gracz->czy_stun==0)
        {
            SDL_SetSurfaceColorMod(sprite, 0, 0, 0);
        }
    }
    else if(gracz->knight_ani == 1) //nie traci zycia  
    {
        gracz->knight_ani_timer+=delta;
        if(gracz->knight_ani_timer>KNIGHT_ANI_TIME)
        {

            gracz->knight_ani_timer= 0.0;
            gracz->knight_ani = 0;

        }
    }
    else if(gracz->safe_time>0.0)
    {
        SDL_SetSurfaceColorMod(sprite, 255, 255, 0);
    }
    else 
    {

        SDL_SetSurfaceColorMod(sprite, 255, 255, 255);
    }
    if (gracz->czy_stun==1)
    {
        SDL_SetSurfaceColorMod(sprite, 255, 50, 50);
        gracz->stun_timer+=delta;
        if(gracz->stun_timer>=1.0)
        {
            gracz->czy_stun = 0 ; 
            gracz->stun_timer = 0.0;
            SDL_SetSurfaceColorMod(sprite, 255, 255, 255);
        }
        else 
        return 1;
    }
    return 0;
}

void move_player_physics(PLAYER *gracz, double delta , SDL_Surface *sprite) {
    if (gracz->directory_x == 1) { // Prawo
        gracz->x_c_p += gracz->speed * delta;
        gracz->kierunek = 2; 
        gracz->czy_ruch = 1;
    }
    else if (gracz->directory_x == -1) { // Lewo
        gracz->x_c_p -= gracz->speed * delta;
        gracz->kierunek = 1;
        gracz->czy_ruch = 1;
    }

    if (gracz->directory_y == 1) { // Dół
        gracz->y_c_p += gracz->speed * delta;
        gracz->kierunek = 0;
        gracz->czy_ruch = 1;
    } 
    else if (gracz->directory_y == -1) { // Góra
        gracz->y_c_p -= gracz->speed * delta;
        gracz->kierunek = 3;
        gracz->czy_ruch = 1;
    }
    if (gracz->czy_ruch == 1) {
        gracz->anim_timer += delta; // Upływ czasu
        if (gracz->anim_timer > WALK_ANI) { // Co 0.15 sekundy zmień klatkę
            gracz->klatka_animacji++;
            if (gracz->klatka_animacji > 5) { // Mamy klatki 0-5. poniewaz jest 6 rzniych animacji ludzikow w rzedzie 
                gracz->klatka_animacji = 0;
            }
            gracz->anim_timer = 0.0; // Reset czasu
        }
    } 
    else //jesli gracz stoi resetujemy wszsytko. 
    {
        gracz->klatka_animacji = 0;
        gracz->anim_timer = 0.0;
    }
    //branie animacji z klatek na podstawie macierzy 4x6 animacji w rownych odlegolosciach 
    double frame_w = (double)sprite->w / 6.0;
    double frame_h = (double)sprite->h / 4.0;
    double ratio = frame_w / frame_h;
    gracz->scale_height = (int)(TWO_HALF_D * (gracz->y_c_p / TWO_HALF_D)); //imitajca 3 wymiaru czyli gdy gracz zminia pozycje y to zmienia sie jego wielkosc 32 ro srodkowa bazowa wyskosci

    //limity wysokosci gracza
    double limit_gracza = gracz->scale_height/2;
    double dolna_granica = DOLNA_GRANICA;
    double gorna_granica = GORNA_GRANICA;
    //obliczamy szerokosc gracza tak jak pozniej w fykcji 
    double aktualna_szerokosc = gracz->scale_height * ratio;
    double polowa_szerokosci = (aktualna_szerokosc * 0.3) / 2.0;

    if (gracz->y_c_p < gorna_granica) gracz->y_c_p = gorna_granica; // horyzont 
    if (gracz->y_c_p > dolna_granica) gracz->y_c_p = dolna_granica ; // dol mapy 
   
    if (gracz->x_c_p - polowa_szerokosci < 0) {
        gracz->x_c_p = polowa_szerokosci;
    }
    if (gracz->x_c_p + polowa_szerokosci > FULL_WIDTH) {
        gracz->x_c_p = FULL_WIDTH - polowa_szerokosci;
    }
}

void move_player(PLAYER *gracz, double delta , SDL_Surface *sprite) {
    if(move_player_effects(gracz, delta, sprite) == 1) return;
    move_player_physics(gracz, delta, sprite);
}
void update_enemy(ENEMY* wrog, PLAYER* gracz, double delta ) {
    // 1. Oblicz wektor do gracza
	if (wrog->type == 0){
    double dx = gracz->x_c_p - wrog->x_Enemy;
    double dy = gracz->y_c_p - wrog->y_Enemy;
    double dystans = sqrt(dx*dx + dy*dy);

    // Jeśli jest dalej niż 10px (żeby nie wszedł w gracza)
    if (dystans > ODLEGLOSC_OD_GRACZA_X) {
        // Ruch (Trójkąty podobne) tak jak uzylem w swallow stars ,zeby mierzyc pozycje gracza 
        wrog->x_Enemy += (dx / dystans) * wrog->speed * delta;
        wrog->y_Enemy += (dy / dystans) * wrog->speed * delta;

        
        if (fabs(dx) > fabs(dy)) {
            // Ruch poziomy
            if (dx > 0) wrog->kierunek = PRAWO; 
            else        wrog->kierunek = LEWO;
        } else {
            // Ruch pionowy
            if (dy > 0) wrog->kierunek = DOL;
            else        wrog->kierunek = PRZOD;
        }

        // ANIMACJA
        wrog->anim_timer += delta;
        if (wrog->anim_timer > WALK_ANI) {
            wrog->klatka_animacji++;
            if (wrog->klatka_animacji >= 6) wrog->klatka_animacji = 0;
            wrog->anim_timer = 0.0;
        }
    }
}
	else if (wrog->type==1)
	{
		if(wrog->stan2==0) //gracz patroluje idzie gora dol
		{
			wrog->y_Enemy += wrog->speed * wrog->patrol_dy * delta; //ruch pionowy 
			//odbijanie scian 
			if (wrog->y_Enemy < GORNA_GRANICA) { 
                wrog->y_Enemy = GORNA_GRANICA; 
                wrog->patrol_dy = 1.0; // Zmiana na dół
            }
            if (wrog->y_Enemy > DOLNA_GRANICA-8) { 
                wrog->y_Enemy = DOLNA_GRANICA-8; 
                wrog->patrol_dy = -1.0; // Zmiana na górę
            }
			if (wrog->patrol_dy > 0) 
			{
				wrog->kierunek = 0; // animacja w dol rzad 0 
			} 
			else 
			{
				wrog->kierunek = 1; // animacja w gore 1 
			}
			//wykrywanie gracza czy jest na lini rasha
			if (fabs(gracz->y_c_p - wrog->y_Enemy) < 15.0)
			{
				if(rand()%2000<3) //procent szasn okolo 5 procent noramalnie tutaj mneij porporu to zawlezy od dlety 
				{
					wrog->stan2=1;

				}
			}

		}
		else if (wrog->stan2==1)
		{
			wrog->x_Enemy += wrog->rush_dx * (wrog->speed * 3.0) * delta; //przyspieszenie * 3 
			if (wrog->rush_dx > 0) 
			{
				wrog->kierunek = PRAWO;  
			} 
			else 
			{
				wrog->kierunek = LEWO; 
			}
			//warunek na powrot
			int reset = 0 ;
			if (wrog->x_Enemy < 0 || wrog->x_Enemy > FULL_WIDTH) reset = 1; //sciana 
			if (fabs(gracz->x_c_p - wrog->x_Enemy) < ODLEGLOSC_OD_GRACZA_X && fabs(gracz->y_c_p - wrog->y_Enemy) < ODLEGLOSC_OD_GRACZA_Y) //gracz 
			{
				if (gracz->czy_stun == 0)
				 {
				gracz->czy_stun = 1;
				gracz->stun_timer = 0.0;
				}
				
            }
			//teraz co robi reset
			if (reset==1)
			{
				wrog->x_Enemy = (double)wrog->start_X;
				wrog->stan2 = 0;
			}

		}
		wrog->anim_timer +=delta;
		if(wrog->anim_timer>0.2)
		{
			wrog->klatka_animacji++;
			if(wrog->klatka_animacji>6)
			{
				wrog->klatka_animacji=0;
				wrog->anim_timer=0.0;
			}
		}
	}
    wrog->scale_height = (int)(SCALE_ENEMY * (wrog->y_Enemy / TWO_HALF_D));
}

int Check_Collision(double x1, double y1, int w1, int h1, double x2, double y2, int w2, int h2) {
    //oddawanie pozycje do liczenia jej od lewego gurnefo rogu , tak jest prosciej liczyc
	double left1 = x1 - w1 / 2;
    double top1 = y1 - h1 / 2;
    double left2 = x2 - w2 / 2;
    double top2 = y2 - h2 / 2;

    if (left1 < left2 + w2 &&
        left1 + w1 > left2 &&
        top1 < top2 + h2 &&
        top1 + h1 > top2) {
        return 1;
    }
    return 0;
}

void damage_handle(PLAYER *gracz, ENEMY *wrog, double delta)
{
	if (wrog->hit_timer > 0) wrog->hit_timer -= delta;
    if (gracz->safe_time > 0) gracz->safe_time -= delta;

    if (gracz->faza_ataku > 0 && wrog->hit_timer <= 0) {
        
        double attack_x = gracz->x_c_p;
        double attack_y = gracz->y_c_p - ENEMY_OFFSET_Y; 
        int range_w = 0;
        int damage = 0;

        if (gracz->faza_ataku == 1)
		{
			range_w = RANGE_E; 
			damage = DAMAGE_E; 
		}      
        else if (gracz->faza_ataku == 2) 
		{
			 range_w = RANGE_R;
			damage = DAMAGE_R; 
		} 

        if (gracz->mulitplier > 1) {
            damage *= 2; 
        }
		if (gracz->kierunek == 2) attack_x += ODLEGLOSC_MIECZA_OD_GRACZA;  ///zeby gracz nie bił tylko w srodku przeciwnika 
        else if (gracz->kierunek == 1) attack_x -= ODLEGLOSC_MIECZA_OD_GRACZA;

		if (Check_Collision(attack_x, attack_y, range_w, RANGE_E, 
                            wrog->x_Enemy, wrog->y_Enemy - ENEMY_OFFSET_Y, ENEMY_HITBOX_W, ENEMY_HITBOX_H)) {
            
            wrog->current_hp -= damage;
            wrog->hit_timer = HIT_TIMER;
			gracz->mulitplier++;
		}
		if (wrog->current_hp <= 0)
		{
            wrog->current_hp = 0;
            wrog->czy_dead = 1;
    	}
	}
	if (gracz->knight_ani == 0 && gracz->safe_time <= 0) { 
        if (Check_Collision(gracz->x_c_p, gracz->y_c_p, ENEMY_HITBOX_W, ENEMY_HITBOX_H, 
                            wrog->x_Enemy, wrog->y_Enemy, ENEMY_HITBOX_W, ENEMY_HITBOX_H))
			{
            
            gracz->curruent_hp -= ENEMY_DAMAGE_TO_PLAYER;
            gracz->safe_time = SAFE_TIMER; 
            

            gracz->mulitplier = 1; 
            
        
        }
    }
	
}

void jump_hadling(PLAYER * gracz , double delta)
{
	 
	if (gracz->faza_skoku == start_jump)
	{
		gracz->coordinates_of_jump+=gracz->vel_jump*delta;

		if (gracz->coordinates_of_jump >= gracz->max_H_jump)
		{
			gracz->coordinates_of_jump = gracz->max_H_jump;
			gracz->faza_skoku = stop_jump;
		}
	}
	else if (gracz->faza_skoku == stop_jump)
	{
		gracz->coordinates_of_jump-=gracz->vel_jump*delta;
		if(gracz->coordinates_of_jump<=0)
		{
			gracz->coordinates_of_jump = 0 ; 
			gracz->faza_skoku = sleep_jump;
		}
	}
}

void combo_handle(PLAYER * gracz , SDL_Surface * sprite)
{
	int n  = gracz->count_bufor;
	if (n<2) return ;
	//pobieranie jaki klawisz 
	int last = gracz->bufor[n - 1];
	int prev = gracz->bufor[n - 2];
	int prevPrev;
	if (n>=MAX_NR_KEY_COMBO)
	{
		prevPrev = gracz->bufor[n-3];
	}
	else 
	{
		prevPrev = 0 ;
	}
	//treraz dashe w prawo i w lewo 
	if (last == DD_dash && prev == DD_dash) {
        strcpy(gracz->current_action, "DASH PRAWO!");
		if (gracz->x_c_p<=FULL_WIDTH-dash_far+1)
        gracz->x_c_p += dash_far; 
        gracz->count_bufor = 0; 
        return;
    }
    if (last == AA_dash && prev == AA_dash) {
        strcpy(gracz->current_action, "DASH LEWO!");
		if(gracz->x_c_p>=dash_far+1)
        gracz->x_c_p -= dash_far;
        gracz->count_bufor = 0;
        return;
    }
	if (n >= MAX_NR_KEY_COMBO && last == EEE_Atack && prev == EEE_Atack && prevPrev == EEE_Atack) {
        strcpy(gracz->current_action, "BLACK COMBO");
        gracz->faza_ataku = 1; // Uruchom atak
        gracz->czas_ataku_E = 0.0; // Reset animacji ataku

		gracz->black_animation = 1;
        gracz->black_ani_time = 0.0;

        gracz->count_bufor = 0;
        return;
	}
	if (n >= MAX_NR_KEY_COMBO && last == EEE_Atack && prev == ER_Atack && prevPrev == EEE_Atack) {
        strcpy(gracz->current_action, "WOOOOOW KNIGHT! No damage");
		gracz->knight_ani = 1;
        gracz->knight_ani_timer = 0.0;
        gracz->czas_ataku_R = 0.0;
        gracz->count_bufor = 0;
        return;
    }
}

void ADD_combo_key(PLAYER * gracz , SDL_Surface * sprite , int which_action)
{
	if (gracz->bufor_timer >DEFbufor_timer)
	{
		gracz->count_bufor = 0 ; // kiedy minie czasz na akcje combo wyrzucamy wszsykei poprzenie klawisze 
	}

	gracz->bufor[gracz->count_bufor] = which_action;
	gracz->count_bufor++;
	gracz->bufor_timer = 0.0 ;
	combo_handle(gracz , sprite);
}

void input_player(PLAYER * gracz, SDL_Event * event, int * quit , double * czas_gry , SDL_Surface *sprite , CAMERA * camera , ENEMY *wrogowie ) 
{
    switch (event->type) {
    case SDL_KEYDOWN:
        if (event->key.keysym.sym == SDLK_ESCAPE) { *quit = 1; }
        if (event->key.keysym.sym == SDLK_n) {
            ResetGame(gracz, wrogowie, camera, czas_gry);
        } 

        // Ruch
        if (event->key.keysym.sym == SDLK_w || event->key.keysym.sym == SDLK_UP)    { gracz->directory_y = -1; }
		if (event->key.keysym.sym == SDLK_s || event->key.keysym.sym == SDLK_DOWN)  { gracz->directory_y = 1; }
		if (event->key.keysym.sym == SDLK_a || event->key.keysym.sym == SDLK_LEFT)  { gracz->directory_x = -1; }
		if (event->key.keysym.sym == SDLK_d || event->key.keysym.sym == SDLK_RIGHT) { gracz->directory_x = 1; }
        
        // JUMP
        if (event->key.keysym.sym == SDLK_SPACE) {
            if (gracz->faza_skoku == NO_jump) {
                gracz->faza_skoku = YES_jump; 
            }
        } 

        if (event->key.repeat == 0) 
    {
        if (event->key.keysym.sym == SDLK_a || event->key.keysym.sym == SDLK_LEFT)  { 
            ADD_combo_key(gracz,sprite, AA_dash); 
        }
        if (event->key.keysym.sym == SDLK_d || event->key.keysym.sym == SDLK_RIGHT) { 
            ADD_combo_key(gracz,sprite, DD_dash); 
        }
        
        // Ataki też warto zabezpieczyć, żeby trzymanie E nie spamowało atakami
        if (event->key.keysym.sym == SDLK_e) 
		{
            ADD_combo_key(gracz,sprite, EEE_Atack); 
            if (gracz->faza_ataku == 0) 
			{ 
                gracz->czas_ataku_E = 0.0;  
                gracz->faza_ataku = atak_E;    
                gracz->klatka_animacji = 0; 
                strcpy(gracz->current_action, "Atak E");
            }
        }

        if (event->key.keysym.sym == SDLK_r) 
		{
            ADD_combo_key(gracz,sprite, ER_Atack); 
            if (gracz->faza_ataku == 0) 
			{ 
                gracz->czas_ataku_R = 0.0;  
                gracz->faza_ataku = atak_R;    
                gracz->klatka_animacji = 0; 
                strcpy(gracz->current_action, "Atak R");
            }
        }
		if (event->key.keysym.sym == SDLK_o) 
		{ 
            gracz->czy_capture_dev = !gracz->czy_capture_dev; 
        }
	}
        break;

    case SDL_KEYUP:
        if ((event->key.keysym.sym == SDLK_w || event->key.keysym.sym == SDLK_UP)    && gracz->directory_y == -1) { gracz->directory_y = 0; }
        if ((event->key.keysym.sym == SDLK_s || event->key.keysym.sym == SDLK_DOWN)  && gracz->directory_y ==  1) { gracz->directory_y = 0; }
        if ((event->key.keysym.sym == SDLK_a || event->key.keysym.sym == SDLK_LEFT)  && gracz->directory_x == -1) { gracz->directory_x = 0; }
        if ((event->key.keysym.sym == SDLK_d || event->key.keysym.sym == SDLK_RIGHT) && gracz->directory_x ==  1) { gracz->directory_x = 0; }
        break;
    
    case SDL_QUIT:
        *quit = QUIT;
        break;
    }
}

void atack_handle(PLAYER * gracz , double delta)
{
    int ilosc_klatek = ATAK_FRAMES;
    double czas_trwaniaE = DURATION_ATAK_E;
	double czas_trwaniaR = DURATION_ATAK_R;
    
    if (gracz->faza_ataku == atak_E) 
	{
            gracz->czas_ataku_E += delta; 
            
            // Obliczamy klatkę na podstawie czasu (to zapewnia ruch animacji)
            gracz->klatka_animacji = (int)((gracz->czas_ataku_E / czas_trwaniaE) * ilosc_klatek);
            
            // Zabezpieczenie przed wyjściem poza tablicę (klatki 0-7)
            if (gracz->klatka_animacji >= ilosc_klatek) 
			{
                gracz->klatka_animacji = ilosc_klatek - 1;
            }

            // Koniec ataku
            if (gracz->czas_ataku_E >= czas_trwaniaE)
            { 
                gracz->faza_ataku = 0; // Wracamy do chodzenia
                gracz->czas_ataku_E = 0.0;
                gracz->klatka_animacji = 0;
            }
        }


		if (gracz->faza_ataku == atak_R) 
		{
			
            gracz->czas_ataku_R += delta; 
            
            // Obliczamy klatkę na podstawie czasu 
            gracz->klatka_animacji = (int)((gracz->czas_ataku_R / czas_trwaniaR) * ilosc_klatek);
            
            // Zabezpieczenie przed wyjściem poza tablicę (klatki 0-7)
            if (gracz->klatka_animacji >= ilosc_klatek) 
			{
                gracz->klatka_animacji = ilosc_klatek - 1;
            }

            // Koniec ataku
            if (gracz->czas_ataku_R >= czas_trwaniaR)
            { 
                gracz->faza_ataku = 0; // Wracamy do chodzenia
                gracz->czas_ataku_R = 0.0;
                gracz->klatka_animacji = 0;
            }
        }
}
void SaveResult(double time, int score, const char* result) {
    FILE *fp = fopen("wyniki.txt", "a"); // "a" dopisuje do pliku
    if (fp != NULL) {
        fprintf(fp, "Gra: %s | Czas: %.2f | Wynik: %d\n", result, time, score);
        fclose(fp);
    }
}

void update_camera(CAMERA *cam, PLAYER *gracz) {
    
    cam->current_x = (int)gracz->x_c_p - SCREEN_WIDTH / 2;


    if (cam->current_x < cam->max_Left) 
	{
        cam->current_x = cam->max_Left;
    }


    if (cam->current_x > cam->max_Right) 
	{
        cam->current_x = cam->max_Right;
    }
}



void DrawString(SDL_Surface *screen, int x, int y, const char *text, SDL_Surface *charset) {
	int px, py, c;
	SDL_Rect s, d;
	s.w = 8; s.h = 8; d.w = 8; d.h = 8;
	while(*text) {
		c = *text & 255;
		px = (c % 16) * 8;
		py = (c / 16) * 8;
		s.x = px; s.y = py;
		d.x = x; d.y = y;
		SDL_BlitSurface(charset, &s, screen, &d);
		x += 8; text++;
	};
};

void DrawSurface(SDL_Surface *screen, SDL_Surface *sprite, int x, int y) 
{
	SDL_Rect dest;
	dest.x = x - sprite->w / 2;
	dest.y = y - sprite->h / 2;
	dest.w = sprite->w;
	dest.h = sprite->h;
	SDL_BlitSurface(sprite, NULL, screen, &dest);
};

void DrawSurfaceScaled(SDL_Surface *screen, SDL_Surface *sprite, int x, int y, int height) {
    SDL_Rect dest;
    dest.h = height; // wysokosc wysalowanego obiektu to poprostu wysokosc podana z obliczenia go po zeskalowaniu 
    double ratio = (double)sprite->w / (double)sprite->h; //teraz liczymy jakie jest ratio mojej ramki tutaj to kwadrat wiec 
    dest.w = (int)(height * ratio); //zachowujemy proporcje rwniez dla szerokosci 
    
    dest.x = x - dest.w / 2;  // Przesuwamy punkt rysowania w lewo, żeby X i Y wypadł idealnie na środku postaci
    dest.y = y - dest.h / 2;

    SDL_BlitScaled(sprite, NULL, screen, &dest);
}

void DrawTLO(SDL_Surface *screen, SDL_Surface *sprite, int x, int y, int w, int h)
{
	SDL_Rect dest;
    dest.x = x;
    dest.y = y;
    dest.w = w;
    dest.h = h;
    SDL_BlitScaled(sprite, NULL, screen, &dest);

}
#define RZEDY 4
void Draw_with_Animation(SDL_Surface *screen, SDL_Surface *sprite, int x, int y, int height, int klatka, int rzad , int ilosc_klatek)
{
	//wymiary jednej klatki (jednego wzorka) 
	int frame_w = sprite->w / ilosc_klatek; 
    int frame_h = sprite->h / RZEDY;
	SDL_Rect src;
	src.x = klatka * frame_w;  
    src.y = rzad * frame_h;    
    src.w = frame_w;
    src.h = frame_h;
	SDL_Rect dest;
    dest.h = height;
	double ratio = (double)frame_w / (double)frame_h;
    dest.w = (int)(height * ratio);
	dest.x = x - dest.w / 2;
    dest.y = y - dest.h / 2;
	SDL_BlitScaled(sprite, &src, screen, &dest);
}

void DrawPixel(SDL_Surface *surface, int x, int y, Uint32 color) {
	int bpp = surface->format->BytesPerPixel;
	Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
	*(Uint32 *)p = color;
};

void DrawLine(SDL_Surface *screen, int x, int y, int l, int dx, int dy, Uint32 color) {
	for(int i = 0; i < l; i++) {
		DrawPixel(screen, x, y, color);
		x += dx; y += dy;
	};
};

void DrawRectangle(SDL_Surface *screen, int x, int y, int l, int k, Uint32 outlineColor, Uint32 fillColor) {
	int i;
	DrawLine(screen, x, y, k, 0, 1, outlineColor);
	DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
	DrawLine(screen, x, y, l, 1, 0, outlineColor);
	DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
	for(i = y + 1; i < y + k - 1; i++)
		DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
};
//paski zycia graczy 
void DrawHUD(SDL_Surface *screen, SDL_Surface *charset, PLAYER *gracz, ENEMY *wrogowie) {
    int czarny = SDL_MapRGB(screen->format, 0x00, 0x00, 0x00);
    int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);
    int zielony = SDL_MapRGB(screen->format, 0x00, 0xFF, 0x00);
    int bialy = SDL_MapRGB(screen->format, 0xFF, 0xFF, 0xFF);
	//dodalem to lokalnie zeby mogla z tego byc funckja 

    DrawString(screen, HUD_MARGIN_X, HUD_TEXT_Y, "PLAYER", charset); //pasek gracza 
    
    
    DrawRectangle(screen, HUD_MARGIN_X, HUD_BAR_Y, BAR_WIDTH, BAR_HEIGHT, czarny, czerwony); //najpierw rysuje czerwone tlo i czarna ramke 

    int hp_player = gracz->curruent_hp; //na tym rysuje zielony pasek i jak traci zycie to znika zielony masek i zosrtaje czerwony 
    
    if (hp_player > 0) 
	{
        DrawRectangle(screen, HUD_MARGIN_X + BAR_BORDER, HUD_BAR_Y + BAR_BORDER, hp_player, BAR_INNER_HEIGHT, zielony, zielony);
    
    }

    //to samo robie dla enemysa
    int enemy_lifebar_pos = SCREEN_WIDTH - 124; 
    
    if (!wrogowie[0].czy_dead) {
        DrawString(screen, enemy_lifebar_pos, HUD_TEXT_Y, "ENEMY", charset);
        

        DrawRectangle(screen, enemy_lifebar_pos, HUD_BAR_Y, BAR_WIDTH, BAR_HEIGHT, czarny, czerwony);
        

        int hp_enemy = wrogowie[0].current_hp;
        if (hp_enemy < 0) hp_enemy = 0;
        
        if (hp_enemy > 0) {
            DrawRectangle(screen, enemy_lifebar_pos + BAR_BORDER, HUD_BAR_Y + BAR_BORDER,  hp_enemy, BAR_INNER_HEIGHT, zielony, zielony);
        }
    } 


}
//funckja okna buforowego pod draw stirng bo wyswieta 
void DrawDebugInfo(SDL_Surface *screen, SDL_Surface *charset, PLAYER *gracz) {
    if (gracz->czy_capture_dev) {
        char bufor_str[100] = "Bufor: ";
        
        for (int i = 0; i < gracz->count_bufor; i++) {
            int key = gracz->bufor[i];
            if (key == EEE_Atack) strcat(bufor_str, "E ");
            else if (key == ER_Atack) strcat(bufor_str, "R ");
            else if (key == AA_dash) strcat(bufor_str, "A ");
            else if (key == DD_dash) strcat(bufor_str, "D ");
        }
        SDL_SetSurfaceColorMod(charset, 255, 0, 0);
        DrawString(screen, DEBUG_POS_X, DEBUG_POS_Y_TITLE, "TRYB DEWELOPERSKI", charset);
        DrawString(screen, DEBUG_POS_X, DEBUG_POS_Y_BUFFER, bufor_str, charset);
        
        char akcja_str[DEBUG_ACTION_SIZE];
        sprintf(akcja_str, "Ostatnia akcja: %s", gracz->current_action);
        DrawString(screen, DEBUG_POS_X, DEBUG_POS_Y_ACTION, akcja_str, charset);
		SDL_SetSurfaceColorMod(charset, 255, 255, 255);
    }
}

// --- MAIN ---
#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char **argv) {
	srand(time(NULL));
	int t1, t2, quit, frames, rc;
	double delta, worldTime, fpsTimer, fps;
	SDL_Event event;
	SDL_Surface *screen, *charset;
	SDL_Surface *ludzik;
	SDL_Surface *ludzik_atak;
	SDL_Surface *tlo;
	SDL_Surface *floor;
	SDL_Texture *scrtex;
	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_Surface* knight;
	SDL_Surface* combo;

	

	if(SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		printf("SDL_Init error: %s\n", SDL_GetError());
		return 1;
	}
	
	rc = SDL_CreateWindowAndRenderer(SCREEN_WIDTH*1.5, SCREEN_HEIGHT*1.5, 0, &window, &renderer);
	
	if(rc != 0) {
		SDL_Quit();
		printf("SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
		return 1;
	};
	
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_SetWindowTitle(window, "Szablon do zdania drugiego 2017");

	screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
	                              0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	scrtex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
	                           SDL_TEXTUREACCESS_STREAMING,
	                           SCREEN_WIDTH, SCREEN_HEIGHT);

	SDL_ShowCursor(SDL_DISABLE);
	tlo = SDL_LoadBMP("./tlo.bmp");
	floor = SDL_LoadBMP("./floor.bmp");
	combo = SDL_LoadBMP("./combo.bmp");

	//wczytywanie animacji do atkau
	ludzik_atak= SDL_LoadBMP("./liteHit.bmp");
    if(ludzik_atak == NULL) {
        printf("Blad wczytywania ataku: %s\n", SDL_GetError());
        return 1;
    }
	SDL_SetColorKey(ludzik_atak, true, 0x000000);

	charset = SDL_LoadBMP("./cs8x8.bmp");
	if(charset == NULL) {
		printf("SDL_LoadBMP(cs8x8.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(screen);
		SDL_DestroyTexture(scrtex);
		SDL_DestroyWindow(window);
		SDL_DestroyRenderer(renderer);
		SDL_Quit();
		return 1;
		};
	SDL_SetColorKey(charset, true, 0x000000);

	ludzik = SDL_LoadBMP("./walk.bmp");
	if(ludzik == NULL) {
		printf("SDL_LoadBMP(walk.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(charset);
		SDL_FreeSurface(screen);
		SDL_DestroyTexture(scrtex);
		SDL_DestroyWindow(window);
		SDL_DestroyRenderer(renderer);
		SDL_Quit();
		return 1;
		};
	

	knight = SDL_LoadBMP("./noDMG.bmp");
	if(ludzik == NULL) {
		printf("SDL_LoadBMP(noDMG.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(charset);
		SDL_FreeSurface(screen);
		SDL_DestroyTexture(scrtex);
		SDL_DestroyWindow(window);
		SDL_DestroyRenderer(renderer);
		SDL_Quit();
		return 1;
		};	

	char text[128];
	int czarny = SDL_MapRGB(screen->format, 0x00, 0x00, 0x00);
	int czerwony = SDL_MapRGB(screen->format, 0xFF, 0x00, 0x00);
	int niebieski = SDL_MapRGB(screen->format, 0x11, 0x11, 0xCC);
	int zielony = SDL_MapRGB(screen->format, 0x00, 0x88, 0x00);

	t1 = SDL_GetTicks();
	frames = 0;
	fpsTimer = 0;
	fps = 0;
	quit = 0;
	worldTime = 0;
	const char* nazwy_kierunkow[] = {"DOL", "LEWO", "PRAWO", "GORA"};
    PLAYER gracz;
	CAMERA camera;
	ENEMY  wrogowie[2];
    player_Init(&gracz);
	camera_Init(&camera);


	Init_enemy(&wrogowie[0], 0, INITIAL_POS_X_0, INITIAL_POS_Y_0);
    Init_enemy(&wrogowie[1], 1, INITIAL_POS_X_1, INITIAL_POS_Y_1);

	while(!quit) {
		t2 = SDL_GetTicks();
		delta = (t2 - t1) * 0.001;
		t1 = t2;
		worldTime += delta;

        
		update_camera(&camera , &gracz);
		jump_hadling(&gracz , delta);
		atack_handle(&gracz , delta);
		for (int i = 0 ; i < 2 ; i++)
		update_enemy(&wrogowie[i], &gracz, delta);
		

		SDL_FillRect(screen, NULL, czarny);
		

		DrawRectangle(screen, 0 - camera.current_x, GORNA_GRANICA, FULL_WIDTH, 5, czerwony, czerwony);
		DrawTLO(screen, tlo, 0 - camera.current_x, 0, FULL_WIDTH, GORNA_GRANICA);
		DrawTLO(screen, floor, 0 - camera.current_x, GORNA_GRANICA+1, FULL_WIDTH, 360);
		//DrawRectangle(screen, 0, 121, SCREEN_WIDTH, 360, zielony, zielony);
		//rysowanie multi
		if (gracz.mulitplier > 2)
		{
			DrawSurfaceScaled(screen, combo, 60, 80, 60);
		}

		SDL_Surface *current_sprite;
		int ilosc_klatek_w_obrazku = 0 ; 
		SDL_SetSurfaceColorMod(ludzik_atak, 255, 50, 50);
		if (gracz.knight_ani == 1 ) {
            current_sprite = knight;
            ilosc_klatek_w_obrazku = 6; 
        }
		else if(gracz.faza_ataku==1)
		{
			current_sprite = ludzik_atak;
			ilosc_klatek_w_obrazku = 8;
		}
		else if (gracz.faza_ataku == 2) {
            current_sprite = ludzik_atak;
            ilosc_klatek_w_obrazku = 8;

            SDL_SetSurfaceColorMod(ludzik_atak, 255, 50, 50);
        }
		else 
		{
			current_sprite = ludzik; 
			ilosc_klatek_w_obrazku = 6;
			
		}


		//zmeiniamy wysokosc dla rycerze , poniewaz , rycerz jest wieskzy niz ludek. jednak inny ludek 
		int curren_hight = gracz.scale_height;
		


		move_player(&gracz, delta , current_sprite);

		if (gracz.faza_ataku == atak_R) 
		{
			SDL_SetSurfaceColorMod(ludzik_atak, 255, 50, 50);
		}

		Draw_with_Animation(screen, current_sprite, (int)(gracz.x_c_p - camera.current_x), (int)gracz.y_c_p - gracz.coordinates_of_jump,
		 curren_hight, gracz.klatka_animacji, gracz.kierunek ,ilosc_klatek_w_obrazku );
		 //draw enemy 
		 for (int i = 0 ; i < 2 ; i++)
         {
				// WYBIERAMY ODPOWIEDNI SPRITE
				SDL_Surface* aktualny_sprite;
				
				if (wrogowie[i].type == 0) {
					aktualny_sprite = wrogowie[i].sprite;
				} else {
					aktualny_sprite = wrogowie[i].sprite_FAST;
				}
				damage_handle(&gracz, &wrogowie[i], delta);
				if (wrogowie[0].czy_dead == 1) 
				{
					printf("WYGRALES! GLOWNY BOSS POKONANY.\n");
					SaveResult(worldTime, gracz.curruent_hp, "WYGRANA"); 
					quit = 1; // Wyjście z gry
				}
				if (gracz.curruent_hp <= 0) 
				{
					printf("PRZEGRALES! KONIEC GRY.\n");
					SaveResult(worldTime, gracz.curruent_hp, "PRZEGRANA");
					quit = 1; // Wyjście z gry
				}
				if (wrogowie[i].czy_dead) continue;
				if (wrogowie[i].hit_timer > 0.0) {
                    SDL_SetSurfaceColorMod(aktualny_sprite, 255, 0, 0); 
                } else {
                    SDL_SetSurfaceColorMod(aktualny_sprite, 255, 255, 255); 
                }

             Draw_with_Animation(screen, 
                                aktualny_sprite, 
                                (int)(wrogowie[i].x_Enemy - camera.current_x), 
                                (int)wrogowie[i].y_Enemy, 
                                wrogowie[i].scale_height, 
                                wrogowie[i].klatka_animacji, 
                                wrogowie[i].kierunek,  
                                6);
         }

		fpsTimer += delta;
		if(fpsTimer > 0.5) {
			fps = frames * 2;
			frames = 0;
			fpsTimer -= 0.5;
		};

		DrawRectangle(screen, 4, 4, SCREEN_WIDTH - 8, 36, czerwony, niebieski);
		sprintf(text, "Czas: %.1lf s  X: %.0f  Kierunek: %s", worldTime, gracz.x_c_p, nazwy_kierunkow[gracz.kierunek]);
		DrawString(screen, screen->w / 2 - strlen(text) * 8 / 2, 10, text, charset);
        
		sprintf(text, "Esc - wyjscie | N - reset | WASD - ruch");
		DrawString(screen, screen->w / 2 - strlen(text) * 8 / 2, 26, text, charset);
		SDL_SetSurfaceColorMod(charset, 255, 255, 0);
		DrawString(screen, 10, 50, "WYMAGANIA OBOWIAZKOWE:", charset);
        DrawString(screen, 10, 62, "1. Czas i Grafika ", charset);
        DrawString(screen, 10, 74, "2. Ruch i Scena ", charset);
        DrawString(screen, 10, 86, "3. Obsluga Esc/N ", charset);
        DrawString(screen, 10, 105, "WYMAGANIA DODATKOWE:", charset);
        DrawString(screen, 10, 117, "A. Ataki: E i R", charset);
        DrawString(screen, 10, 129, "B. Combo: A-A / D-D / E-E-E", charset);
        DrawString(screen, 10, 141, "C. Hitboxy i Mnoznik punktow", charset);
        DrawString(screen, 10, 153, "D. Animacje i Wizualizacja Combo", charset);
        DrawString(screen, 10, 165, "E. Przeciwnicy ", charset);
		SDL_SetSurfaceColorMod(charset, 255, 255, 255);
		DrawHUD(screen, charset, &gracz, wrogowie);
		DrawDebugInfo(screen, charset, &gracz);
		SDL_UpdateTexture(scrtex, NULL, screen->pixels, screen->pitch);
		SDL_RenderCopy(renderer, scrtex, NULL, NULL);
		SDL_RenderPresent(renderer);

		while(SDL_PollEvent(&event)) {
            input_player(&gracz, &event, &quit, &worldTime , ludzik , &camera ,wrogowie );
		};
		frames++;
	};

	SDL_FreeSurface(charset);
	SDL_FreeSurface(screen);
    SDL_FreeSurface(ludzik);
	SDL_FreeSurface(ludzik_atak);
	SDL_DestroyTexture(scrtex);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_FreeSurface(tlo);
	SDL_FreeSurface(floor);
	SDL_FreeSurface(knight);
	SDL_FreeSurface(combo);
	for (int i = 0; i < 2; i++) {
        if (wrogowie[i].sprite) {
            SDL_FreeSurface(wrogowie[i].sprite);
            wrogowie[i].sprite = NULL; 
        }

        if (wrogowie[i].sprite_FAST) {
            SDL_FreeSurface(wrogowie[i].sprite_FAST);
            wrogowie[i].sprite_FAST = NULL;
        }
    }

	SDL_Quit();
	return 0;
};