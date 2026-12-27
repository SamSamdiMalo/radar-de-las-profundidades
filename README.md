# radar-de-las-profundidades

# Simulación de Radar: Decisiones, Técnicas y Léxico

## 1. Orientación Respecto al Radar

La orientación respecto al radar indica en qué dirección cardinal o diagonal se encuentra una entidad tomando como referencia la posición del radar (`xr`, `yr`).

### Cálculo de Desplazamientos Relativos

Se calculan las diferencias entre la posición actual de la entidad y la del radar:

* `dx = xe - xr`
* `dy = ye - yr`

### Direcciones Según los Signos de `dx` y `dy`

* **Ejes exactos (una componente en `0`):**
  * `dx == 0` y `dy > 0` $\rightarrow$ **norte**
  * `dx == 0` y `dy < 0` $\rightarrow$ **sur**
  * `dx > 0` y `dy == 0` $\rightarrow$ **este**
  * `dx < 0` y `dy == 0` $\rightarrow$ **oeste**
* **Cuadrantes (ambas componentes distintas de `0`):**
  * `dx > 0` y `dy > 0` $\rightarrow$ **noreste**
  * `dx < 0` y `dy > 0` $\rightarrow$ **noroeste**
  * `dx > 0` y `dy < 0` $\rightarrow$ **sureste**
  * `dx < 0` y `dy < 0` $\rightarrow$ **suroeste**

### ¿Por Qué se Usa Este Enfoque?

* Permite saber en qué sector se ubica la entidad tras desplazarse sin usar trigonometría compleja.
* Se evalúa después de mover la entidad para reflejar su ubicación al finalizar el paso.

---

## 2. Técnicas y Herramientas Utilizadas

### Recursión en Lugar de Bucles

* Se utilizó recursión para avanzar por entidades y turnos llevando el estado actual (`ent_actual`, `ite`) en los argumentos hasta alcanzar los casos base.
* **Cuidados:** definir bien las condiciones de parada y actualizar correctamente los contadores/índices en cada llamada para evitar bucles infinitos.

### Construcción del Reporte con `<sstream>`, `ostringstream` (`ss`) y `reporte`

* `<sstream>` aporta `ostringstream`, un flujo de salida en memoria similar a `cout`, pero orientado a construir cadenas de texto.
* `ss` es el objeto `ostringstream` usado para armar cada línea combinando texto y variables con `<<`, extraer el resultado con `.str()` y sumarlo (`+=`) al `reporte` acumulado antes de imprimirlo.

### Redondeo de Movimientos Diagonales (`round(ei / sqrt(2))`)

* En desplazamientos diagonales, `round(ei / sqrt(2))` se empleó para que las coordenadas y orientaciones resultantes coincidan con las convenciones de los casos de prueba.
* **Cuidados:** tener presente que el redondeo aproxima valores decimales, por lo que conviene documentar este ajuste en el código y las pruebas.

### Paso por Referencia (`&`) y Control de Estados

* Las referencias (`&`) permiten que las funciones actualicen directamente coordenadas, banderas (`mia1..mia4`) y el texto de `reporte`.
* El control de estado evita duplicar reportes de entidades que ya salieron (`MiA`) o que permanecen fuera del alcance, y muestra `"Profundidades limpias"` cuando no hay detecciones en la simulación.

---

## 3. Léxico del Proyecto

| Término / Variable | Significado en el Código |
| :--- | :--- |
| `xr`, `yr` | Coordenadas `(x, y)` del radar |
| `x1..x4`, `y1..y4` / `xe`, `ye` | Coordenadas de las entidades |
| `aux_x`, `aux_y` | Posición previa de la entidad antes de moverse en el turno |
| `ent`, `ent_actual` | Total de entidades y entidad evaluada actualmente |
| `turn`, `ite` | Total de turnos de la simulación y turno actual |
| `r` | Radio de alcance del radar |
| `oi`, `ei` | Código de dirección y magnitud del movimiento |
| `mov` | Magnitud de desplazamiento aplicada (con ajuste diagonal) |
| `dx`, `dy` | Diferencia de posición de la entidad respecto al radar |
| `ori_mov`, `ori_radar` | Orientación del movimiento y ubicación respecto al radar |
| `mia`, `turno_reporte` | Estado de salida del radar y turno mostrado en el reporte `MiA` |
| `ss`, `reporte` | Flujo `ostringstream` para armar líneas y cadena final acumulada |
