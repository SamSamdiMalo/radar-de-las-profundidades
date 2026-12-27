#include <iostream>
#include <math.h>
#include <sstream>
using namespace std;


// Funcion encargada de recibir los datos del radar, turnos y entidades
void capturar_esenciales(double &xr, double &yr, int &ent, int &turn, int &r) {
  cin >> xr >> yr;
  cin >> ent;
  cin >> turn;
  cin >> r;
  return;
}

// Dependiendo del indice que recibe guarda las coordenadas en el par ordenado de la entidad correspondiente
void leer_coor_ent(int indice , double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4) {
  if (indice == 1) {
  cin >> x1 >> y1;
  } else if (indice == 2) {
    cin >> x2 >> y2;
  } else if (indice == 3) {
    cin >> x3 >> y3;
  } else if (indice == 4) {
    cin >> x4 >> y4;
  }
  return;
}

// Esta es la encarga de simular un bucle for e ir cambiando el indice, asi se reciben las N coordenadas de las entidades
void leer_entidades(int ent_actual, int ent_total, double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4) {
  if (ent_actual > ent_total) { // Caso base: cuando termina el bucle
    return;
  }
  leer_coor_ent(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4);
  leer_entidades(ent_actual + 1, ent_total, x1, y1, x2, y2, x3, y3, x4, y4);
}

// Encargada de la logica del movimiento de las entidades por turno
void mover_entidad(int oi, double ei, double &xe, double &ye) {
  double mov = round(ei / sqrt(2)); // Formula para obtener el movimiento diagonal, ya que se mueve solo en 45, 135, 215 y 315 cuando  
  switch (oi) {                        // la dirreccion no es una coordenada cardinal pura, la formula sale de el teorema de pitagoras
    case 1:
      ye = ei + ye;
      break;
    case 2: 
      xe = xe + mov;     // Lo que se va a hacer en cada caso sale de la dirreccion de su movimiento y que coordenadas suben o bajan
      ye = ye + mov;
      break; 
    case 3:
      xe = ei + xe;
      break;
    case 4: 
      xe = xe + mov;
      ye = ye - mov;
      break; 
    case 5:
      ye = ye - ei;
      break;
    case 6: 
      xe = xe - mov;
      ye = ye - mov;
      break; 
    case 7:
      xe = xe - ei;
      break;
    default: 
      xe = xe - mov;
      ye = ye + mov;
      break; 
  }
  return;
}

// Evaluar si las coordenadas dadas estan dentro del rango del radar
bool en_rango(double xr, double yr, double xe, double ye, int r) {
  if (pow((xe - xr),2) + pow((ye - yr),2)  <= pow(r, 2)) {
    return true;
  } else {
    return false;
  }
}

// Esta saca la orientacion tomando al radar como el punto de origen del plano y evalua en que cuadrante se encuentra la entidad, dependiendo
// de si esta sobre los ejes o en los cuadrantes
// Cuadrante I es noreste, II noroeste, III suroeste... y asi
// Si se encuentra en el eje de las x positivas es este, lo contrario, oeste...
string orientacion_respecto_radar(double xr, double yr, double xe, double ye) {
  double dx = xe - xr; // En vez de utilizar la formula de pendiente y realizar una division, se opto por sacar las diferencias dx y dy
  double dy = ye - yr; // Y comparar sus valores para devolver en que cuadrante esta, o en que eje se encuentra
  if (dx == 0 && dy > 0){
    return "norte";
  } else if (dx == 0 && dy < 0){
    return "sur";
  } else if (dx > 0 && dy == 0){
    return "este";
  } else if (dx < 0 && dy == 0){
    return "oeste";
  } else if (dx > 0 && dy > 0){
    return "noreste";
  } else if (dx < 0 && dy > 0){
    return "noroeste";
  } else if (dx > 0 && dy < 0){
    return "sureste";
  } else {
    return "suroeste";
  }
}

// Seleccion multiple con los casos sacados directamente del pdf del proyecto
string orientacion_de_movimiento(int oi){
  switch (oi) {
    case 1:
      return "norte";
      break;
    case 2:
      return "noreste";
      break;
    case 3:
      return "este";
      break;
    case 4:
      return "sureste";
      break;
    case 5:
      return "sur";
      break;
    case 6:
      return "suroeste";
      break;
    case 7:
      return "oeste";
      break;
    default:
      return "noroeste";
      break;
  }
}

// Corazon del programa, el simulador de turnos que se encarga de orquestar todas las funciones anteriores
int sim_turn(
             int indice , double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4, int &oi, double &ei, int turn, string &ori_mov, string &ori_radar, double xr, double yr, int r, bool &mia1, bool &mia2, bool &mia3, bool &mia4, double &aux_x, double &aux_y) {

  // Dependiendo del indice (como en la funcion leer_coor_ent) mueve una entidad u otra 
  if (indice == 1) {
    cin >> oi >> ei; // Recibe la entrada de datos oi y ei
    bool estaba_dentro = en_rango(xr, yr, x1, y1, r); // Evalua si esta dentro de rango
    if (mia1) return 0; // mia es una variable de control que permite marcar una entidad como fuera de rango y no volver a moverla, si es true no hace nada y termina con esa entidad por este turno, sin desfasar las entradas de las demas entidades
    aux_x = x1; // Variables auxiliares para no perder las coordenadas antes del movimiento por si la entidad se sale
    aux_y = y1;
    mover_entidad(oi, ei,x1, y1); // Mover la entidad con los valores dados
    bool sigue_dentro = en_rango(xr, yr, x1, y1, r); // Ver si aun sigue dentro

    if (estaba_dentro && !sigue_dentro) { // Estaba dentro y salio
      mia1 = true;
      return 1; // 1 en el return indica este caso, que estaba en rango pero salio de el
    }
    if (!sigue_dentro) { // Si no estaba dentro y no sigue dentro significa que siempre estuvo afuera, se pensaria que deberiamos 
      return 0;          // evaluar unicamente si estaba dentro, pero si ocurre que estaba afuera y al moverla queda dentro?
    }                    // como ese caso no esta especificado, la logica queda asi para evitar ese fenomeno. El return 0 significa que al inicio no estuvo dentro
    ori_mov = orientacion_de_movimiento(oi); // Saca la orientacion del movimiento con la seleccion multiple anterior
    ori_radar = orientacion_respecto_radar( xr, yr, x1, y1); // La orientacion con respecto al radar luego del movimiento
    return 2; // Retorna 2 si la entidad estaba adentro y sigue adentro
  } else if (indice == 2) {  // La misma logica se repite para cada una de las entidades posibles
    cin >> oi >> ei;
    bool estaba_dentro = en_rango(xr, yr, x2, y2, r);
    if (mia2) return 0;
    aux_x = x2;
    aux_y = y2;
    mover_entidad(oi, ei,x2, y2);
    bool sigue_dentro = en_rango(xr, yr, x2, y2, r);

    if (estaba_dentro && !sigue_dentro) {
      mia2 = true;
      return 1;
    }
    if (!sigue_dentro) {
      return 0;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x2, y2);
    return 2;
  } else if (indice == 3) {
    cin >> oi >> ei;
    bool estaba_dentro = en_rango(xr, yr, x3, y3, r);
    if (mia3) return 0;
    aux_x = x3;
    aux_y = y3;
    mover_entidad(oi, ei,x3, y3);
    bool sigue_dentro = en_rango(xr, yr, x3, y3, r);

    if (estaba_dentro && !sigue_dentro) {
      mia3 = true;
      return 1;
    }
    if (!sigue_dentro) {
      return 0;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x3, y3);
    return 2;
  } else {
    cin >> oi >> ei;
    bool estaba_dentro = en_rango(xr, yr, x4, y4, r);
    if (mia4) return 0;
    aux_x = x4;
    aux_y = y4;
    mover_entidad(oi, ei,x4, y4);
    bool sigue_dentro = en_rango(xr, yr, x4, y4, r);

    if (estaba_dentro && !sigue_dentro) {
      mia4 = true;
      return 1;
    }
    if (!sigue_dentro) {
      return 0;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x4, y4);
    return 2;
  }
}

// La funcion que se encarga de generar toda la salida y pasarle los datos al simulador
string trackeo_turnos(
                      int ent_actual, double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4, int oi, double ei, int turn, string &reporte, int &ite, string &ori_mov, string &ori_radar, double xr, double yr, int r, int ent, bool &mia1, bool &mia2, bool &mia3, bool &mia4, double &aux_x, double &aux_y) {
  if (ent_actual > ent) {  // En cada ciclo aumenta el indice de la entidad actual, si ocurre este caso es que se completo un turno completo
    ent_actual = 1;        // Asi que reinicia el contador de entidades y suma 1 a los turnos realizados (ite++)
    ite++;
  }
  if (ite > turn) {       // Final de la funcion, cuando se completan todos los turnos, devuelve el reporte que es el string con toda la salida
    if (reporte == "") return "Profundidades limpias\n";  // Si el reporte esta vacio es que no hubieron entidades en rango asi que devuelve el mensaje definidio para esto
    return reporte;
  }

  // Llamada al simulador  
  int estado = sim_turn(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, ori_mov, ori_radar, xr, yr, r, mia1, mia2, mia3, mia4, aux_x, aux_y);

  // Si es 1  (definido anteriormente) devuelve el siguiente mensaje
  if (estado == 1) {
    int turno_reporte = (ite > 1) ? ite -1 : 1; // Para devolver siempre en ultimo turno donde estuvo dentro, pero nunca puede ser 0
    ostringstream ss;
    ss << "Entidad " << ent_actual << " MiA, ultima posicion " << aux_x << "," << aux_y << " en el turno " << turno_reporte << endl; 
    // Creacion de informe por turno y guardado al final del string reporte
    reporte += ss.str();

    // Si es 2...
  } else if (estado == 2) {

    ostringstream ss;
    // Mismo procedimiento
    ss << "Entidad " << ent_actual << ", " << ei << " unidades orientacion " << ori_mov << ", " << ori_radar << " del radar" << endl;
    reporte += ss.str();
  }
  // Retorna la funcion y repitiendo el ciclo, cambiando unicamente el indice de la ent_actual
  return trackeo_turnos(ent_actual + 1, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite, ori_mov, ori_radar, xr, yr, r, ent, mia1, mia2, mia3, mia4, aux_x, aux_y);
}

// Funcion a ser llamada por main(), encargada de inicializar todo y establecer el flujo
void ejec() {
  double xr = 0;
  double yr = 0;
  int ent = 0;
  int turn = 1;
  int r = 0;
  int ent_actual = 1;
  double x1 = 0;
  double y1 = 0;
  double x2 = 0;
  double y2 = 0;
  double x3 = 0;
  double y3 = 0;
  double x4 = 0;
  double y4 = 0;
  int oi = 0;
  double ei = 0;
  string reporte = "";
  int ite = 1;
  string ori_mov = "";
  string ori_radar = "";
  bool mia1 = false;
  bool mia2 = false;
  bool mia3 = false;
  bool mia4 = false;
  double aux_x = 0;
  double aux_y = 0;
  capturar_esenciales(xr, yr, ent, turn, r); // Coordenadas del radas, turnos y entidades
  leer_entidades(ent_actual, ent, x1, y1, x2, y2, x3, y3, x4, y4); // Leer las coordenadas de las N entidades
  reporte = trackeo_turnos(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite, ori_mov, ori_radar, xr, yr, r, ent, mia1, mia2, mia3, mia4, aux_x, aux_y); // Logica para la salida
  cout << reporte; // Imprimir el reporte final
  return;
}
