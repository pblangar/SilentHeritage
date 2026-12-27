# Bottom Bar Touch V1 (UX-012)

Android Extended mantiene los sprites de la barra en la fila lógica 459.
El reloj y el grupo de botones se desplazan horizontalmente. La tira de
mensajes y la zona de Crew Log quedan entre ambos.

El área segura horizontal de SDL se proyecta sobre el ancho lógico de la
barra, incluida su extensión por los laterales de una estación centrada.
Se descuentan primero las bandas de letterbox. Se utilizan al menos 16
píxeles lógicos a cada lado cuando hay espacio, también como respaldo
cuando SDL devuelve toda la ventana. Si los márgenes dejan poco espacio,
se reducen para conservar las dimensiones del reloj y los botones.

## Precisión táctil (UX-014)

La altura objetivo sigue siendo 48 dp, medida con la escala y densidad de
SDL y el escalado del viewport. Los botones dibujados mantienen sus 72 ×
20 píxeles lógicos y la separación de un píxel.

| | UX-012 | UX-014 |
| --- | --- | --- |
| Altura | Filas libres hasta el objetivo, con la última fila en 478 | Mismo alcance superior donde es seguro y fila 479 incluida |
| Bordes laterales | Exactamente el ancho del sprite | Hasta 4 dp hacia el espacio libre, con al menos 12 píxeles lógicos hasta los bordes de la barra y el área segura de SDL como límite |
| Separación | Un píxel sin asignar entre sprites | Se mantiene sin asignar cuando está a la misma distancia de ambos |
| Vistas exteriores | Se reservaba todo el ancho de la escena por encima de la barra | Se reservan las zonas reales de arrastre y los hotspots de instrumentos |
| Soltar | En el mismo botón o segmento, dentro de 8 dp en cada eje | Dentro de un radio de 12 dp desde el inicio. Se confirma el botón o segmento capturado al apoyar el dedo |

El radio de 12 dp admite movimientos de 5 y 10 dp propios del ajuste del
pulgar y descarta 15 dp. Al medir el desplazamiento total, un movimiento
de 9 dp en cada eje cancela. Cruzar el límite del radio en cualquier
momento, añadir un segundo dedo, perder el foco o cambiar el contexto
del botón cancela el toque. Dentro del radio, deslizar hacia otro botón
o segmento sigue confirmando únicamente el original. Estos límites se
prueban con eventos SDL y quedan pendientes de validación física.

La extensión cede a los hotspots activos, al mapa y a las zonas reales
de giro y arrastre de cada estación. Crew Log conserva su área y los
modales su prioridad. Las capturas del plóter conservan su propio flujo,
incluida la salida absoluta a CONN. En CHART normal, la barra comparte
la ampliación superior con el mapa libre bajo cada botón. Un toque breve
activa el botón inicial. Un arrastre en esa franja se entrega al mapa y
el segundo dedo cancela el toque de barra para permitir el pellizco.
Los paneles, la colocación de la lupa y los modos de trazado mantienen
su prioridad.

## Galaxy S23 en horizontal

| Prueba | Resultado inicial |
| --- | --- |
| Hora completamente visible en esquina izquierda | NOT TESTED |
| Botón extremo derecho fácil de pulsar | NOT TESTED |
| Todos los botones inferiores responden cómodamente | NOT TESTED |
| Pulsación ligeramente por encima de cada botón, donde la estación lo permite | NOT TESTED |
| Un toque en el hueco entre botones no acciona ninguno | NOT TESTED |
| Deriva leve hacia un vecino conserva el botón original | NOT TESTED |
| Un arrastre, segundo dedo o pérdida de foco cancela la pulsación | NOT TESTED |
| ORDERS, Crew Log y los tres segmentos de compresión correctos | NOT TESTED |
| Deriva de dedo entre segmentos conserva la orden inicial | NOT TESTED |
| CONN y telégrafo sin interferencias | NOT TESTED |
| PERISCOPE, BRIDGE, TBT, prismáticos y mandos de vista sin interferencias | NOT TESTED |
| Ambas orientaciones horizontales, con y sin pantalla ancha | NOT TESTED |
| Un toque sobre los botones en CHART funciona también justo encima de la barra | NOT TESTED |
| Un arrastre o pellizco que comience en esa franja mueve o amplía el mapa sin accionar la barra | NOT TESTED |
| Plot Course y Chart Tools intactos, incluidos CLICK, cruceta, zoom y desplazamiento | NOT TESTED |
| Iluminación roja correcta | NOT TESTED |
| Estaciones centradas y panorámicas correctas | NOT TESTED |
| Partidas guardadas y carga sin regresiones | NOT TESTED |

Consultar la [compatibilidad de firma y los pasos de preservación de
partidas](../RELEASING.md#android-signing-and-migration) antes de instalar
una APK experimental. Para una firma distinta, utilizar un segundo
dispositivo o un emulador y conservar la instalación existente.
