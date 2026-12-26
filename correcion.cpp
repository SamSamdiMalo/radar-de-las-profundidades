#include <iostream>
#include <math.h>
#include <sstream>
using namespace std;

void capturar_esenciales(float &xr, float &yr, int &ent, int &turn, int &r) {
  cin >> xr >> yr;
  cin >> ent;
  cin >> turn;
  cin >> r;
  return;
}

void leer_coor_ent(int indice , float &x1, float &y1, float &x2, float &y2, float &x3, float &y3, float &x4, float &y4) {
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

void leer_entidades(int ent_actual, int ent_total, float &x1, float &y1, float &x2, float &y2, float &x3, float &y3, float &x4, float &y4) {
  if (ent_actual > ent_total) {
    return;
  }
  leer_coor_ent(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4);
  leer_entidades(ent_actual + 1, ent_total, x1, y1, x2, y2, x3, y3, x4, y4);
}

float mover_entidad(int oi, float ei, float &xe, float &ye) {
  float mov =  ei / sqrt(2);
  switch (oi) {
    case 1:
      ye = ei + ye;
      break;
    case 2: 
      xe = xe + mov;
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
  return mov;
}

bool en_rango(float xr, float yr, float xe, float ye, int r) {
  if (pow((xe - xr),2) + pow((ye - yr),2)  <= pow(r, 2)) {
    return true;
  } else {
    return false;
  }
}

string orientacion_respecto_radar(float xr, float yr, float xe, float ye) {
  float dx = xe - xr;
  float dy = ye - yr;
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
  } else if (dx < 0 && dy < 0){
    return "suroeste";
  } else {
    return "superpuesto";
  }
}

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


int sim_turn(int indice , float &x1, float &y1, float &x2, float &y2, float &x3, float &y3, float &x4, float &y4, int &oi, float &ei, int turn, string &ori_mov, string &ori_radar, float xr, float yr, int r, bool &mia1, bool &mia2, bool &mia3, bool &mia4, float &aux_x, float &aux_y) {
  if (indice == 1) {
    if (!en_rango(xr, yr, x1, y1, r)) mia1 = true;
    if (mia1) return 0;
    cin >> oi >> ei;
    aux_x = x1;
    aux_y = y1;
    mover_entidad(oi, ei, x1, y1);
    if (!en_rango(xr, yr, x1, y1, r)) {
      mia1 = true;
      return 1;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x1, y1);
    return 2;
  } else if (indice == 2) {
    if (!en_rango(xr, yr, x2, y2, r)) mia2 = true;
    if (mia2) return 0;
    cin >> oi >> ei;
    aux_x = x2;
    aux_y = y2;
    mover_entidad(oi, ei, x2, y2);
    if (!en_rango(xr, yr, x2, y2, r)) {
      mia2 = true;
      return 1;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x2, y2);
    return 2;
  } else if (indice == 3) {
    if (!en_rango(xr, yr, x2, y2, r)) mia3 = true;
    if (mia3) return 0;
    cin >> oi >> ei;
    aux_x = x3;
    aux_y = y3;
    mover_entidad(oi, ei, x3, y3);
    if (!en_rango(xr, yr, x3, y3, r)) {
      mia3 = true;
      return 1;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x3, y3);
    return 2;
  } else {
    if (!en_rango(xr, yr, x2, y2, r)) mia4 = true;
    if (mia4) return 0;
    cin >> oi >> ei;
    aux_x = x4;
    aux_y = y4;
    mover_entidad(oi, ei, x4, y4);
    if (!en_rango(xr, yr, x4, y4, r)) {
      mia4 = true;
      return 1;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x4, y4);
    return 2;
  }
}

string trackeo_turnos(int ent_actual, float &x1, float &y1, float &x2, float &y2, float &x3, float &y3, float &x4, float &y4, int oi, float ei, int turn, string &reporte, int ite, string ori_mov, string ori_radar, float xr, float yr, int r, int ent, bool mia1, bool mia2, bool mia3, bool mia4, float &aux_x, float &aux_y) {
  if (ite > turn) return reporte;
  if (mia1 && mia2 && mia3 && mia4) return "Profundidades limpias\n";
  if (ent_actual > ent) {
    ent_actual = 1;
    ite++;
  }
  if (sim_turn(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, ori_mov, ori_radar, xr, yr, r, mia1, mia2, mia3, mia4, aux_x, aux_y) == 1) {
    ostringstream ss;
    ss << "Entidad " << ent_actual << " MiA, ultima posicion " << aux_x << "," << aux_y << " en el turno " << ite << endl; 
    reporte += ss.str();
  } else if (sim_turn(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, ori_mov, ori_radar, xr, yr, r, mia1, mia2, mia3, mia4, aux_x, aux_y) == 2) {

    ostringstream ss;
    ss << "Entidad " << ent_actual << ", " << ei << " unidades orientacion " << ori_mov << ", " << ori_radar << " del radar" << endl;
    reporte += ss.str();
  }
  return trackeo_turnos(ent_actual + 1, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite, ori_mov, ori_radar, xr, yr, r, ent, mia1, mia2, mia3, mia4, aux_x, aux_y);
}

void ejec() {
  float xr = 0;
  float yr = 0;
  int ent = 0;
  int turn = 1;
  int r = 0;
  int ent_actual = 1;
  float x1 = 0;
  float y1 = 0;
  float x2 = 0;
  float y2 = 0;
  float x3 = 0;
  float y3 = 0;
  float x4 = 0;
  float y4 = 0;
  int oi = 0;
  float ei = 0;
  string reporte = "";
  int ite = 1;
  string ori_mov = "";
  string ori_radar = "";
  bool mia1 = false;
  bool mia2 = false;
  bool mia3 = false;
  bool mia4 = false;
  float aux_x = 0;
  float aux_y = 0;
  capturar_esenciales(xr, yr, ent, turn, r);
  leer_entidades(ent_actual, ent, x1, y1, x2, y2, x3, y3, x4, y4);
  trackeo_turnos(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite, ori_mov, ori_radar, xr, yr, r, ent, mia1, mia2, mia3, mia4, aux_x, aux_y);
  cout << reporte << endl;
  return;
}
