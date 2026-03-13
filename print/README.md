# 🖨️ Black Box — Impresión 3D

Este directorio contiene todos los archivos necesarios para imprimir la caja del proyecto **Black Box**.

---

## 📁 Archivos incluidos

```
print/
├── BlackBox.3mf      → Proyecto completo listo para imprimir (todas las piezas)
└── stls/             → STL individuales de cada pieza
    ├── Base.stl
    ├── Box.stl
    ├── Front.stl
    ├── Screen_Frame.stl
    ├── Slot_Frame.stl
    ├── Top_Left_Corner.stl
    ├── Top_Right_Corner.stl
    ├── Bottom_Left_Corner.stl
    ├── Bottom_Right_Corner.stl
    └── Buttom_Trigger.stl
```

---

## 🏭 Configuración de impresión

El proyecto fue impreso con los siguientes parámetros:

| Parámetro | Valor |
|-----------|-------|
| **Material** | PLA |
| **Altura de capa** | 0.2 mm |
| **Relleno** | 15% |

> [!TIP]
> El archivo `BlackBox.3mf` contiene todas las piezas ya organizadas y listas para imprimir. Si tu slicer soporta 3MF (Bambu Studio, PrusaSlicer, Cura, etc.), este es el archivo más conveniente para usar directamente.

> [!NOTE]
> En la carpeta `stls/` están los STL por separado, por si necesitás reimprimir una pieza individual o ajustar la orientación de impresión de alguna parte específica.

---

## 🔩 Ferretería necesaria

Para el ensamblaje de la caja necesitarás:

| Componente | Cantidad | Especificación |
|------------|----------|---------------|
| Tornillos | **6** | M3 x 10 mm |
| Insertos roscados | **6** | M3 (para termofusión) |

> [!TIP]
> Los insertos roscados se colocan con un soldador caliente directamente en los agujeros del PLA. Se recomienda usar una temperatura de ~220°C y presionar lentamente para que el inserto quede alineado y firme.

![Instalación de insertos roscados](../imgs/insert.png)

---

## 🧩 Descripción de las piezas

| Pieza | Descripción |
|-------|-------------|
| `Base.stl` | Base inferior de la caja |
| `Box.stl` | Cuerpo principal de la caja |
| `Front.stl` | Panel frontal |
| `Screen_Frame.stl` | Marco para la pantalla OLED |
| `Slot_Frame.stl` | Marco de la ranura donde se introduce el celular |
| `Top_Left_Corner.stl` | Esquina superior izquierda |
| `Top_Right_Corner.stl` | Esquina superior derecha |
| `Bottom_Left_Corner.stl` | Esquina inferior izquierda |
| `Bottom_Right_Corner.stl` | Esquina inferior derecha |
| `Buttom_Trigger.stl` | Trigger/mecanismo inferior (activación del sensor) |

---

## 🛠️ Montaje


![Proceso de montaje - Paso 1](../imgs/assembly_2.png)
![Proceso de montaje - Paso 2](../imgs/assembly.png)
![Detalle del switch Hotswap](../imgs/key_hole.png)

---

<p align="center">
  <a href="../README.md">⬅️ Volver al README principal</a>
</p>
