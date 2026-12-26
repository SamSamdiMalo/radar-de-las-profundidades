#include "foons.hpp"
// #include <cmath>
#include <cmath>
#include <iostream>
#include <math.h>
using namespace std;

int entidades_fuera = 0;
void capturar_esenciales(float &xr, float &yr, int &ent, int &turn, int &r) {
  cin >> xr >> yr;
  cin >> ent;
  cin >> turn;
  cin >> r;
}

void capturar_entidades(float &xe, float &ye, int &oi, float &ei) {
  cin >> xe >> ye;
  cin >> oi >> ei;
}

void reiniciar_valores_de_entidad(float &xe, float &ye, int &oi, float &ei) {
  xe = 0;
  ye = 0;
  oi = 0;
  ei = 0;
}

bool en_rango(float xr, float yr, float xe, float ye, int r) {
  if (pow((xe - xr),2) + pow((ye - yr),2)  <= pow(r, 2)) {
    return true;
  } else {
    return false;
  }
}

float mover_entidad(int oi, float ei, int turn, float &xe, float &ye) {
  float mov =  (ei * turn) / sqrt(2);
  switch (oi) {
    case 1:
      ye = (turn * ei) + ye;
      break;
    case 2: 
      xe = xe + mov;
      ye = ye + mov;
      break; 
    case 3:
      xe = (turn * ei) + xe;
      break;
    case 4: 
      xe = xe + mov;
      ye = ye - mov;
      break; 
    case 5:
      ye = ye - (turn * ei);
      break;
    case 6: 
      xe = xe - mov;
      ye = ye - mov;
      break; 
    case 7:
      xe = xe - (turn * ei);
      break;
    case 8: 
      xe = xe - mov;
      ye = ye + mov;
      break; 
    default:
      return -1;
  }
  return mov;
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
    case 8:
      return "noroeste";
      break;
    default:
      return "error";
  }
}


int radar(float xr, float yr, int ent, int turn, int r, int count) {
  if (count > ent) {
   if (entidades_fuera == ent) {
     cout << "Profundidades limpias.";
     return 0;
   } else {
     return 0;
   }
  }
  float xe = 0;
  float ye = 0;
  int oi = 0;
  float ei = 0;
  reiniciar_valores_de_entidad(xe, ye, oi, ei);
  capturar_entidades(xe, ye, oi, ei);
  if (en_rango(xr, yr, xe, ye, r)) {
    float aux_x = xe;
    float aux_y = ye;
    float Di = mover_entidad(oi, ei, turn, xe, ye);
    if (en_rango(xr, yr, xe, ye, r)){
      string Pi = orientacion_respecto_radar(xr, yr, xe, ye);
      cout << "Entidad " << count << ", " << Di << " unidades orientacion " << orientacion_de_movimiento(oi) << ", " << Pi << " del radar.";
      radar(xr, yr, ent, turn, r, count + 1);
    } else {
      float dx = (xe - aux_x) / turn;
      float dy = (ye - aux_y) / turn;
      float x = aux_x - xr;
      float y = aux_y - yr;
      float a = (dx * dx) + (dy * dy);
      float b = 2 * (x * dx + y * dy);
      float c = (x * x) + (y * y) - (r * r);
      int i = (-b + sqrt((b * b) - 4 * a * c)) / (2 * a);
      float xu = aux_x + dx * i;
      float yu = aux_y + dy * i;
      cout << "Entidad " << count << "MiA, ultima posicion " << xu << ", " << yu << " en el turno " << i;
      radar(xr, yr, ent, turn, r, count + 1);
    }
  } else {
    entidades_fuera++;
    radar(xr, yr, ent, turn, r, count + 1);
  }
  return 0;
}


void ejec() {
  float xr = 0;
  float yr = 0;
  int ent = 0;
  int turn = 0;
  int r = 0;
  capturar_esenciales(xr, yr, ent, turn, r);
  int count = 1;
  radar(xr, yr, ent, turn, r, count);
}
