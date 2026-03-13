<p align="center">
  <img src="imgs/bb.png" alt="Black Box" width="600"/>
</p>

<h1 align="center">🛫 Black Box</h1>

<p align="center">
  <em>Gamificá tu desconexión del celular</em>
</p>

<p align="center">
  <a href="#-el-problema">El Problema</a> •
  <a href="#-qué-es-black-box">Qué es</a> •
  <a href="#-cómo-funciona">Cómo funciona</a> •
  <a href="#-por-qué-gamificación">Gamificación</a> •
  <a href="#-estructura-del-proyecto">Estructura</a> •
  <a href="#-licencia">Licencia</a>
</p>

---

## 📱 El Problema

Vivimos pegados al celular. Lo consultamos por inercia, sin motivo real, solo porque está ahí. Esa costumbre nos lleva a caer en redes sociales diseñadas específicamente para retenernos haciendo scroll infinito, consumiendo contenido que no elegimos conscientemente.

El celular se convirtió en una extensión de nuestro cuerpo. Lo llevamos a todos lados, lo tocamos cientos de veces al día y sentimos ansiedad si no lo tenemos cerca. Es como si se tratara de un nuevo órgano vital: no podemos funcionar sin él, y su ausencia genera una incomodidad casi física.

Estudios muestran que el uso excesivo del smartphone está asociado a:

- 📉 **Menor capacidad de concentración** — las notificaciones constantes fragmentan nuestra atención.
- 😰 **Mayor ansiedad y estrés** — la comparación social y la sobreestimulación generan malestar.
- 😴 **Alteraciones del sueño** — la luz azul y el scroll nocturno afectan nuestros ciclos de descanso.
- 🔄 **Conductas compulsivas** — los mecanismos de recompensa variable (likes, notificaciones) generan dependencia.

El problema no es la tecnología en sí, sino **la falta de herramientas que nos ayuden a crear mejores hábitos** de uso.

> 📚 **Lectura recomendada:** [*La Generación Ansiosa* de Jonathan Haidt](https://www.goodreads.com/book/show/209302880-la-generaci-n-ansiosa?from_search=true&from_srp=true&qid=4w6jVc9FuH&rank=1) — un libro que profundiza en cómo la hiperconectividad está afectando nuestra salud mental y la de las nuevas generaciones.

---

## 📦 Qué es Black Box

**Black Box** es un dispositivo open source impreso en 3D que te ayuda a reducir la dependencia del celular usando gamificación.

Se trata de una caja con una ranura donde dejás tu celular. Al introducirlo, se activa automáticamente una pantalla OLED que muestra un avión volando a través de nubes animadas. Mientras tu celular permanece en la caja, el avión acumula kilómetros.

### 🎯 El objetivo

- Cada **30 minutos** con el celular en la caja se suman **425 km**.
- Al llegar a **40.000 km**, completás una **vuelta al mundo** 🌍.
- El desafío: acumular la mayor cantidad de vueltas al mundo posible.

**Pero hay una trampa**: si sacás el celular antes de que se cumplan los 30 minutos, no sumás los kilómetros de ese ciclo. Esto genera un incentivo para "abandonar" el celular en la caja y romper el ciclo de dependencia.

---

## ⚙️ Cómo funciona

1. **Introducís el celular** en la ranura de la caja.
2. Se presiona un **botón** que activa el circuito y enciende la pantalla.
3. La pantalla OLED muestra:
   - Un ✈️ **avión animado** volando entre nubes.
   - Los **kilómetros acumulados** en la esquina superior derecha.
   - Las **vueltas al mundo completadas** con un ícono 🌍 en la esquina superior izquierda.
4. Cada 30 minutos se suman 425 km y el progreso se guarda en la **EEPROM** con wear leveling.
5. Al encender, muestra tus **estadísticas acumuladas** antes de iniciar la animación.

<p align="center">
  <img src="imgs/anim.gif" alt="Animación de Black Box" width="600"/>
</p>

---

## 🎮 ¿Por qué gamificación?

La gamificación es una de las estrategias más efectivas para **modificar conductas** porque aprovecha los mismos mecanismos psicológicos que nos atrapan en las redes sociales, pero los redirige hacia hábitos positivos:

### 🏆 Recompensa por logro
En lugar de recibir dopamina por un like o un scroll, la recibís al ver que tu avión sumó kilómetros. El ciclo de recompensa se invierte: **te sentís bien por NO usar el celular**.

### 📊 Progreso visible
Ver los kilómetros crecer y acercarte a una vuelta al mundo genera un sentido de avance. Es el mismo efecto de una barra de progreso en un videojuego, pero aplicado a un hábito saludable.

### 🎯 Metas claras
40.000 km = 1 vuelta al mundo. Es un objetivo concreto, alcanzable y motivador. Las metas claras son fundamentales para la formación de nuevos hábitos.

### ⏳ Consistencia premiada
El sistema de 30 minutos obliga a mantener el celular guardado durante períodos significativos. Esto es clave: **los hábitos se construyen con repetición consistente**, no con esfuerzos esporádicos.

### 😤 Costo por abandonar
No sumar kilómetros al sacar el celular antes de tiempo genera una leve "penalización" emocional que desincentiva la conducta impulsiva de revisarlo.

---

## 🗂 Estructura del proyecto

```
Black Box/
├── 📁 code/          → Código fuente Arduino
├── 📁 print/         → Archivos de impresión 3D
├── 📁 imgs/          → Imágenes del proyecto
└── 📄 README.md      → Este archivo
```

| Carpeta | Descripción | README |
|---------|-------------|--------|
| [`code/`](code/) | Código Arduino para el Arduino Nano + pantalla OLED SH1106 | [📖 Ver documentación](code/README.md) |
| [`print/`](print/) | Archivos 3MF y STL para impresión 3D | [📖 Ver documentación](print/README.md) |

---

## 🌐 Más información

Si querés más información sobre este u otros proyectos, podés visitar mi sitio web: [ezesoler.com](http://ezesoler.com).

---

## 📄 Licencia

This work is licensed under
Creative Commons Attribution-ShareAlike 4.0 International (CC BY-SA 4.0)
https://creativecommons.org/licenses/by-sa/4.0/

---

<p align="center">
  <strong>Dejá el celular. ✈️🌍</strong>
</p>
