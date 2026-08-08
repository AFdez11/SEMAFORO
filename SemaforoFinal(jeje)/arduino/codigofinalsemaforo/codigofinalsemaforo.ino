/*
=========================================================
 PROYECTO: CONTROL DE SEMAFORO - ARDUINO MEGA
 (Vehicular original + Peatonal agregado)
=========================================================

A = Via Secundaria
B = Via Secundaria
C = Via Principal
D = Via Principal
E = Giro Este -> Sur
F = Giro Oeste -> Norte
G = Giro Norte -> Este
H = Giro Sur -> Oeste

Estado:
[0] = Rojo
[1] = Amarillo
[2] = Verde

---------------------------------------------------------
MAPEO PEATONAL (confirmado con el usuario, considerando el
carril que SI ocupa el auto que gira):

  Cada giro tiene un "poste cercano" (sin autos cruzando, cruce
  peatonal COMPLETO en ambos sentidos por sus 2 breaks) y un
  "poste lejano" (diagonal opuesto), donde el auto que gira SI
  pasa, asi que el peaton solo llega hasta la isla/break (o sale
  de la isla), en ambos sentidos, pero NUNCA completa hacia el
  poste lateral del otro extremo de ese break.

    E (Este->Sur)    -> cercano Poste 1 (completo: Break1-2, Break1-3)
                        lejano  Poste 4 (mitad:    Break2-4, Break3-4)
    F (Oeste->Norte) -> cercano Poste 4 (completo: Break3-4, Break2-4)
                        lejano  Poste 1 (mitad:    Break1-2, Break1-3)
    G (Norte->Este)  -> cercano Poste 3 (completo: Break1-3, Break3-4)
                        lejano  Poste 2 (mitad:    Break1-2, Break2-4)
    H (Sur->Oeste)   -> cercano Poste 2 (completo: Break1-2, Break2-4)
                        lejano  Poste 3 (mitad:    Break1-3, Break3-4)

  Cada poste es "cercano" en exactamente uno de los 4 giros.

NOTA: los pines 0 y 1 (B2a4P2R / B2a4P2V) son RX0/TX0 en el Mega.
Como este sketch no usa Serial, no hay conflicto en Proteus, pero
si luego agregas Serial.begin() para depurar, cambia esos 2 pines.
*/

//=======================
// TIEMPOS
//=======================

const unsigned long VERDE_PRINCIPAL = 15000;
const unsigned long VERDE_SECUNDARIA = 15000;
const unsigned long VERDE_GIRO = 8000;

const unsigned long AMARILLO = 3000;

const int PARPADEOS = 5;
const int TIEMPO_PARPADEO = 500;


//=======================
// PINES VEHICULARES (original, sin tocar)
//=======================

//           R   A   V
int A[] = {22,23,24};
int B[] = {25,26,27};
int C[] = {28,29,30};
int D[] = {31,32,33};
int E[] = {34,35,36};
int F[] = {37,38,39};
int G[] = {40,41,42};
int H[] = {43,44,45};

int* semaforos[] = {A,B,C,D,E,F,G,H};


//=======================
// PINES PEATONALES (nuevo)
//=======================

//              {ROJO, VERDE}
int P1B2[] = {46,47};   // Poste1, llegada desde break 1-2
int P1B3[] = {48,49};   // Poste1, llegada desde break 1-3
int P2B1[] = {50,51};   // Poste2, llegada desde break 1-2
int P2B4[] = {52,53};   // Poste2, llegada desde break 2-4
int P3B1[] = {54,55};   // Poste3, llegada desde break 1-3
int P3B4[] = {56,57};   // Poste3, llegada desde break 3-4
int P4B2[] = {58,59};   // Poste4, llegada desde break 2-4
int P4B3[] = {60,61};   // Poste4, llegada desde break 3-4

int B1a2_P1[] = {62,63}; // Break 1-2 visto desde Poste1
int B1a2_P2[] = {64,65}; // Break 1-2 visto desde Poste2
int B1a3_P1[] = {66,67}; // Break 1-3 visto desde Poste1
int B1a3_P3[] = {68,69}; // Break 1-3 visto desde Poste3
int B2a4_P2[] = {1,2};   // Break 2-4 visto desde Poste2
int B2a4_P4[] = {3,4};   // Break 2-4 visto desde Poste4
int B3a4_P3[] = {5,6};   // Break 3-4 visto desde Poste3
int B3a4_P4[] = {7,8};   // Break 3-4 visto desde Poste4

// CRUCE COMPLETO (poste cercano): las 2 breaks de ese poste, en ambos
// sentidos -> 8 pares = 16 pines
int CompletoPoste1[8][2] = { {46,47},{50,51},{62,63},{64,65},   // Break1-2
                              {48,49},{54,55},{66,67},{68,69} };// Break1-3

int CompletoPoste2[8][2] = { {46,47},{50,51},{62,63},{64,65},   // Break1-2
                              {52,53},{58,59},{1,2},{3,4} };    // Break2-4

int CompletoPoste3[8][2] = { {48,49},{54,55},{66,67},{68,69},   // Break1-3
                              {56,57},{60,61},{5,6},{7,8} };    // Break3-4

int CompletoPoste4[8][2] = { {52,53},{58,59},{1,2},{3,4},       // Break2-4
                              {56,57},{60,61},{5,6},{7,8} };    // Break3-4

// CRUCE A LA MITAD (poste lejano): solo el lado de ESE poste en sus
// 2 breaks (llegada + salida hacia/desde la isla), en ambos sentidos
// -> 4 pares = 8 pines. El poste lateral del otro extremo queda en rojo.
int Poste1_Lejano[4][2] = { {46,47},{62,63},   // lado Poste1 de Break1-2
                             {48,49},{66,67} };// lado Poste1 de Break1-3

int Poste2_Lejano[4][2] = { {50,51},{64,65},   // lado Poste2 de Break1-2
                             {52,53},{1,2} };  // lado Poste2 de Break2-4

int Poste3_Lejano[4][2] = { {54,55},{68,69},   // lado Poste3 de Break1-3
                             {56,57},{5,6} };  // lado Poste3 de Break3-4

int Poste4_Lejano[4][2] = { {58,59},{3,4},     // lado Poste4 de Break2-4
                             {60,61},{7,8} };  // lado Poste4 de Break3-4


//====================================================

void setup()
{
    for(int i=22;i<=45;i++)
    {
        pinMode(i,OUTPUT);
    }

    // Pines peatonales
    int pinesPeaton[] = {46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,
                          62,63,64,65,66,67,68,69,1,2,3,4,5,6,7,8};
    for(int i=0;i<32;i++)
    {
        pinMode(pinesPeaton[i], OUTPUT);
    }

    todosRojo();
    todosPeatonesRojo();
}

//====================================================

void loop()
{

    // VIA PRINCIPAL
    faseDoble(C,D,VERDE_PRINCIPAL);

    // VIA SECUNDARIA
    faseDoble(A,B,VERDE_SECUNDARIA);

    // GIRO ESTE -> SUR: completo Poste1, a la mitad Poste4
    faseSimpleConPeaton(E,VERDE_GIRO, CompletoPoste1, 8, Poste4_Lejano, 4);

    // GIRO OESTE -> NORTE: completo Poste4, a la mitad Poste1
    faseSimpleConPeaton(F,VERDE_GIRO, CompletoPoste4, 8, Poste1_Lejano, 4);

    // GIRO NORTE -> ESTE: completo Poste3, a la mitad Poste2
    faseSimpleConPeaton(G,VERDE_GIRO, CompletoPoste3, 8, Poste2_Lejano, 4);

    // GIRO SUR -> OESTE: completo Poste2, a la mitad Poste3
    faseSimpleConPeaton(H,VERDE_GIRO, CompletoPoste2, 8, Poste3_Lejano, 4);

}

//====================================================
// FUNCIONES VEHICULARES (originales, sin tocar)
//====================================================

void todosRojo()
{
    for(int i=0;i<8;i++)
    {
        digitalWrite(semaforos[i][0],HIGH); // rojo
        digitalWrite(semaforos[i][1],LOW);  // amarillo
        digitalWrite(semaforos[i][2],LOW);  // verde
    }
}

//====================================================

void rojoAmarillo(int sem[])
{
    digitalWrite(sem[0],HIGH);
    digitalWrite(sem[1],HIGH);
    digitalWrite(sem[2],LOW);
}

//====================================================

void verde(int sem[])
{
    digitalWrite(sem[0],LOW);
    digitalWrite(sem[1],LOW);
    digitalWrite(sem[2],HIGH);
}

//====================================================

void amarillo(int sem[])
{
    digitalWrite(sem[0],LOW);
    digitalWrite(sem[1],HIGH);
    digitalWrite(sem[2],LOW);
}

//====================================================

void rojo(int sem[])
{
    digitalWrite(sem[0],HIGH);
    digitalWrite(sem[1],LOW);
    digitalWrite(sem[2],LOW);
}

//====================================================

void parpadearVerde(int sem[])
{
    for(int i=0;i<PARPADEOS;i++)
    {
        digitalWrite(sem[2],LOW);
        delay(TIEMPO_PARPADEO);

        digitalWrite(sem[2],HIGH);
        delay(TIEMPO_PARPADEO);
    }
}

//====================================================

void faseSimple(int sem[], unsigned long tiempo)
{
    todosRojo();

    rojoAmarillo(sem);
    delay(1000);

    verde(sem);
    delay(tiempo);

    parpadearVerde(sem);

    amarillo(sem);
    delay(AMARILLO);

    rojo(sem);
}

//====================================================

void faseDoble(int sem1[], int sem2[], unsigned long tiempo)
{
    todosRojo();

    rojoAmarillo(sem1);
    rojoAmarillo(sem2);
    delay(1000);

    verde(sem1);
    verde(sem2);
    delay(tiempo);

    for(int i=0;i<PARPADEOS;i++)
    {
        digitalWrite(sem1[2],LOW);
        digitalWrite(sem2[2],LOW);
        delay(TIEMPO_PARPADEO);

        digitalWrite(sem1[2],HIGH);
        digitalWrite(sem2[2],HIGH);
        delay(TIEMPO_PARPADEO);
    }

    amarillo(sem1);
    amarillo(sem2);
    delay(AMARILLO);

    rojo(sem1);
    rojo(sem2);
}


//====================================================
// FUNCIONES PEATONALES (nuevo)
//====================================================

void todosPeatonesRojo()
{
    int pinesPeaton[] = {46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,
                          62,63,64,65,66,67,68,69,1,2,3,4,5,6,7,8};
    for(int i=0;i<32;i+=2)
    {
        digitalWrite(pinesPeaton[i],HIGH);   // rojo
        digitalWrite(pinesPeaton[i+1],LOW);  // verde apagado
    }
}

//====================================================

void peatonRojo(int grupo[][2], int n)
{
    for(int i=0;i<n;i++)
    {
        digitalWrite(grupo[i][0], HIGH); // rojo
        digitalWrite(grupo[i][1], LOW);  // verde
    }
}

//====================================================

void peatonVerde(int grupo[][2], int n)
{
    for(int i=0;i<n;i++)
    {
        digitalWrite(grupo[i][0], LOW);  // rojo
        digitalWrite(grupo[i][1], HIGH); // verde
    }
}

//====================================================
// Fase de giro (E,F,G,H) con semaforo peatonal sincronizado
// - grupoCompleto: poste cercano, cruce completo en ambos sentidos
// - grupoMedio: poste lejano, solo llega/sale hacia la isla (no
//   completa hacia el poste lateral, porque el auto que gira
//   todavia ocupa ese tramo)
// - Ambos se ponen verdes junto con el vehiculo, parpadean juntos
//   como aviso, y vuelven a rojo cuando el vehiculo pasa a amarillo
//====================================================

void faseSimpleConPeaton(int sem[], unsigned long tiempo,
                          int grupoCompleto[][2], int nCompleto,
                          int grupoMedio[][2], int nMedio)
{
    todosRojo();
    peatonRojo(grupoCompleto, nCompleto);
    peatonRojo(grupoMedio, nMedio);

    // ROJO + AMARILLO (vehicular)
    rojoAmarillo(sem);
    delay(1000);

    // VERDE vehicular + peatonal (completo y a la mitad)
    verde(sem);
    peatonVerde(grupoCompleto, nCompleto);
    peatonVerde(grupoMedio, nMedio);

    delay(tiempo);

    // PARPADEO sincronizado (vehiculo y ambos grupos peatonales)
    for(int i=0;i<PARPADEOS;i++)
    {
        digitalWrite(sem[2],LOW);
        for(int j=0;j<nCompleto;j++) digitalWrite(grupoCompleto[j][1],LOW);
        for(int j=0;j<nMedio;j++)    digitalWrite(grupoMedio[j][1],LOW);
        delay(TIEMPO_PARPADEO);

        digitalWrite(sem[2],HIGH);
        for(int j=0;j<nCompleto;j++) digitalWrite(grupoCompleto[j][1],HIGH);
        for(int j=0;j<nMedio;j++)    digitalWrite(grupoMedio[j][1],HIGH);
        delay(TIEMPO_PARPADEO);
    }

    // AMARILLO vehicular / peaton ya en rojo (no debe seguir cruzando)
    amarillo(sem);
    peatonRojo(grupoCompleto, nCompleto);
    peatonRojo(grupoMedio, nMedio);
    delay(AMARILLO);

    // ROJO
    rojo(sem);
}
