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


bool sim_turn(int indice , float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, int oi, float ei, int turn, string &ori_mov, string &ori_radar, float xr, float yr, int r) {
  if (indice == 1) {
    cin >> oi >> ei;
    float aux_x = x1;
    float aux_y = y1;
    mover_entidad(oi, ei, x1, y1);
    if (!en_rango(xr, yr, x1, y1, r)) {
      x1 = aux_x;
      y1 = aux_y;
      return false;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x1, y1);
    return true;
  } else if (indice == 2) {
    cin >> oi >> ei;
    float aux_x = x2;
    float aux_y = y2;
    mover_entidad(oi, ei, x2, y2);
    if (!en_rango(xr, yr, x2, y2, r)) {
      x2 = aux_x;
      y2 = aux_y;
      return false;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x2, y2);
    return true;
  } else if (indice == 3) {
    cin >> oi >> ei;
    float aux_x = x3;
    float aux_y = y3;
    mover_entidad(oi, ei, x3, y3);
    if (!en_rango(xr, yr, x3, y3, r)) {
      x3 = aux_x;
      y3 = aux_y;
      return false;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x3, y3);
    return true;
  } else {
    cin >> oi >> ei;
    float aux_x = x4;
    float aux_y = y4;
    mover_entidad(oi, ei, x4, y4);
    if (!en_rango(xr, yr, x4, y4, r)) {
      x4 = aux_x;
      y4 = aux_y;
      return false;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x4, y4);
    return true;
  }
}

string trackeo_turnos(int ent_actual, float &x1, float &y1, float &x2, float &y2, float &x3, float &y3, float &x4, float &y4, int oi, float ei, int turn, string &reporte, int ite, string ori_mov, string ori_radar, float xr, float yr, int r, int ent) {
  if (ite > turn) return reporte;
  if (ent_actual > ent) ent_actual = 1;
  sim_turn(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, ori_mov, ori_radar, xr, yr, r);

  ostringstream ss;
  ss << "Entidad " << ent_actual << ", " << ei << " unidades orientacion " << ori_mov << ", " << ori_radar << " del radar" << endl;
  reporte += ss.str();

  trackeo_turnos(ent_actual + 1, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite + 1, ori_mov, ori_radar, xr, yr, r, ent);
}

