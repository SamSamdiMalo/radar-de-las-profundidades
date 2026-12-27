#include <iostream>
#include <math.h>
#include <sstream>
using namespace std;

void capturar_esenciales(double &xr, double &yr, int &ent, int &turn, int &r) {
  cin >> xr >> yr;
  cin >> ent;
  cin >> turn;
  cin >> r;
  return;
}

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

void leer_entidades(int ent_actual, int ent_total, double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4) {
  if (ent_actual > ent_total) {
    return;
  }
  leer_coor_ent(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4);
  leer_entidades(ent_actual + 1, ent_total, x1, y1, x2, y2, x3, y3, x4, y4);
}

void mover_entidad(int oi, double ei, double &xe, double &ye) {
  double mov = round(ei / sqrt(2));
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
  return;
}

bool en_rango(double xr, double yr, double xe, double ye, int r) {
  if (pow((xe - xr),2) + pow((ye - yr),2)  <= pow(r, 2)) {
    return true;
  } else {
    return false;
  }
}

string orientacion_respecto_radar(double xr, double yr, double xe, double ye) {
  double dx = xe - xr;
  double dy = ye - yr;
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


int sim_turn(int indice , double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4, int &oi, double &ei, int turn, string &ori_mov, string &ori_radar, double xr, double yr, int r, bool &mia1, bool &mia2, bool &mia3, bool &mia4, double &aux_x, double &aux_y) {
  if (indice == 1) {
    cin >> oi >> ei;
    bool estaba_dentro = en_rango(xr, yr, x1, y1, r);
    if (mia1) return 0;
    aux_x = x1;
    aux_y = y1;
    mover_entidad(oi, ei,x1, y1);
    bool sigue_dentro = en_rango(xr, yr, x1, y1, r);

    if (estaba_dentro && !sigue_dentro) {
      mia1 = true;
      return 1;
    }
    if (!sigue_dentro) {
      return 0;
    }
    ori_mov = orientacion_de_movimiento(oi);
    ori_radar = orientacion_respecto_radar( xr, yr, x1, y1);
    return 2;
  } else if (indice == 2) {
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

string trackeo_turnos(int ent_actual, double &x1, double &y1, double &x2, double &y2, double &x3, double &y3, double &x4, double &y4, int oi, double ei, int turn, string &reporte, int &ite, string &ori_mov, string &ori_radar, double xr, double yr, int r, int ent, bool &mia1, bool &mia2, bool &mia3, bool &mia4, double &aux_x, double &aux_y) {
  if (ent_actual > ent) {
    ent_actual = 1;
    ite++;
  }
  if (ite > turn) {
    if (reporte == "") return "Profundidades limpias\n";
    return reporte;
  }
  int estado = sim_turn(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, ori_mov, ori_radar, xr, yr, r, mia1, mia2, mia3, mia4, aux_x, aux_y);
  if (estado == 1) {
    int turno_reporte = (ite > 1) ? ite -1 : 1;
    ostringstream ss;
    ss << "Entidad " << ent_actual << " MiA, ultima posicion " << aux_x << "," << aux_y << " en el turno " << turno_reporte << endl; 
    reporte += ss.str();
  } else if (estado == 2) {

    ostringstream ss;
    ss << "Entidad " << ent_actual << ", " << ei << " unidades orientacion " << ori_mov << ", " << ori_radar << " del radar" << endl;
    reporte += ss.str();
  }
  return trackeo_turnos(ent_actual + 1, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite, ori_mov, ori_radar, xr, yr, r, ent, mia1, mia2, mia3, mia4, aux_x, aux_y);
}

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
  capturar_esenciales(xr, yr, ent, turn, r);
  leer_entidades(ent_actual, ent, x1, y1, x2, y2, x3, y3, x4, y4);
  reporte = trackeo_turnos(ent_actual, x1, y1, x2, y2, x3, y3, x4, y4, oi, ei, turn, reporte, ite, ori_mov, ori_radar, xr, yr, r, ent, mia1, mia2, mia3, mia4, aux_x, aux_y);
  cout << reporte;
  return;
}
