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

La altura objetivo por botón es 48 dp, convertida con la escala de
pantalla y la densidad de píxeles de SDL y el escalado del viewport. La
superficie adicional crece hacia arriba dentro de cada botón, con el
píxel de separación entre sprites libre. Para confirmar un toque se
requiere levantar el mismo dedo en el mismo botón o segmento. Un
desplazamiento superior a 8 dp en cualquier eje, otro dedo o una
cancelación descartan el toque.

En el mapa y las estaciones de vista exterior, la superficie adicional
cede al área de la estación. En las demás estaciones cede a sus hotspots
activos. Las capturas del plóter conservan su propio flujo de entrada,
incluida la salida absoluta a CONN. Estas prioridades pueden reducir la
altura disponible para algunos botones.

## Galaxy S23 en horizontal

| Prueba | Resultado inicial |
| --- | --- |
| Hora completamente visible en esquina izquierda | NOT TESTED |
| Botón extremo derecho fácil de pulsar | NOT TESTED |
| Todos los botones inferiores responden cómodamente | NOT TESTED |
| Pulsación ligeramente por encima de cada botón, donde la estación lo permite | NOT TESTED |
| Sin activaciones del botón vecino | NOT TESTED |
| ORDERS y compresión temporal correctos | NOT TESTED |
| CONN y telégrafo sin interferencias | NOT TESTED |
| PERISCOPE y gestos sin interferencias | NOT TESTED |
| CHART, Plot Course y Chart Tools intactos, incluidos CLICK, cruceta, zoom y desplazamiento | NOT TESTED |
| Iluminación roja correcta | NOT TESTED |
| Estaciones centradas y panorámicas correctas | NOT TESTED |
| Partidas guardadas y carga sin regresiones | NOT TESTED |

Consultar la [compatibilidad de firma y los pasos de preservación de
partidas](../RELEASING.md#android-signing-and-migration) antes de instalar
una APK experimental. Para una firma distinta, utilizar un segundo
dispositivo o un emulador y conservar la instalación existente.
