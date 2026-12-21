#include "foons.hpp"
#include <cmath>
#include <iostream>
#include <math.h>
using namespace std;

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
  xe = 0.0;
  ye = 0.0;
  oi = 0;
  ei = 0.0;
}

bool en_rango(float xr, float yr, float xe, float ye, int r) {
  if (pow((xe - xr),2) - pow((ye - yr),2)  == pow(r, 2)) {
    return true;
  } else {
    return false;
  }
}

int mover_entidad(int oi, float ei, int turn, float &xe, float &ye) {
  int mov =  pow((ei * turn), 2) / 2;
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
  }
  return mov;
}


int orientacion_respecto_radar(float xr, float yr, float xe, float ye) {
  float dx = xe - xr;
  float dy = ye - yr;
  if (dx == 0 && dy > 0){
    return 1;
  } else if (dx == 0 && dy < 0){
    return 5;
  } else if (dx > 0 && dy == 0){
    return 3;
  } else if (dx < 0 && dy == 0){
    return 7;
  } else if (dx > 0 && dy > 0){
    return 2;
  } else if (dx < 0 && dy > 0){
    return 8;
  } else if (dx > 0 && dy < 0){
    return 4;
  } else if (dx < 0 && dy < 0){
    return 6;
  } else {
    return 0;
  }
}
