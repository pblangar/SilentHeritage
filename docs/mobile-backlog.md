# Silent Heritage Mobile — Backlog de mejoras

> **Documento vivo** · Última revisión: **18 de diciembre de 2026** · Repositorio de trabajo: [pblangar/SilentHeritage](https://github.com/pblangar/SilentHeritage) · Rama estable: `main`.
>
> **Propósito:** registrar ideas, problemas, decisiones y criterios de aceptación. **No** es un plan cerrado de releases. Cada mejora se asignará a una versión cuando se conozca su alcance, dependencia y resultado de pruebas.

## 1. Convenciones y forma de trabajo

**Estados:** `Idea` → `Por investigar` → `Definido` → `En desarrollo` → `APK disponible` → `Validación en S23` → `Aceptado` → `Integrado`. También `Aplazado` o `Descartado`.

**Prioridades orientativas:** `P0` bloqueante / corregir de inmediato; `P1` mejora muy valiosa o ampliamente utilizada; `P2` conveniente; `P3` exploratoria. **No son fechas ni compromisos de release.**

**Categorías:** `UX` controles y ergonomía; `AUD` música y ambientación sonora; `VIS` representación visual; `CAR` carrera y progresión; `SIM` simulación; `AND` plataforma Android; `PUB` publicación y derechos; `QA` calidad y versiones.

**Reglas:**
1. Inspeccionar código y recursos antes de diseñar cambios.
2. Implementaciones pequeñas, comprobables, reversibles y en rama de desarrollo.
3. Compilar APK mediante GitHub Actions (`.github/workflows/build-extended-apk.yml`) y probar en Galaxy S23 antes de aceptar.
4. No mezclar correcciones táctiles con grandes cambios de carrera o renderizado.
5. Mantener el comportamiento Classic y la compatibilidad con partidas guardadas siempre que sea posible.
6. No cambiar física, detección, balística, IA o reglas de campaña como efecto colateral de un cambio puramente visual.
7. Los activos originales de Silent Hunter están sujetos a derechos independientes del código MIT: no redistribuirlos sin autorización.

### Estado técnico constatado al crear este archivo

- `main`: `799cbe07d5d8baf199251006ce26e64b6bab096e`.
- `feature/mobile-touch-plotter`: `7abbd27eeccd30157184861141c8c9d44224e6e1`.
- GitHub Actions **completado con éxito** para esa rama: [run 50085937518](https://github.com/pblangar/SilentHeritage/actions/runs/50085937518).
- No se detectaron nuevos commits ni evidencia de que el paquete de ajustes **V0.1a.3** se haya integrado. Las etiquetas V0.1a.* utilizadas en las conversaciones son identificadores de trabajo, **no se presuponen tags oficiales**.
- Según la prueba comunicada por el usuario, el **cursor relativo y CLICK invisible** de la iteración anterior funcionaron satisfactoriamente en S23; conviene conservar pruebas de regresión.

## 2. Vista general del backlog

| ID | Área | Mejora / resultado esperado | Prio. | Estado | Release |
|---|---|---|---|---|---|
| UX-001 | UX | Cursor relativo y botón CLICK virtual para trazado de mapa | P1 | **Validado por usuario** en rama experimental; pendiente integración estable | Por decidir |
| UX-002 | UX | Toque directo sobre botones de CHART TOOLS | P1 | Definido, pendiente de desarrollo/verificación | Por decidir |
| UX-003 | UX | Ampliación de zona CLICK inferior izquierda | P1 | Definido, pendiente de desarrollo/verificación | Por decidir |
| UX-004 | UX | Botones de salida/regreso al puente con toque absoluto | P1 | Definido, pendiente de desarrollo/verificación | Por decidir |
| UX-005 | UX | Corrección: arrastre horizontal por órdenes discretas en TELÉGRAFO, indicador amarillo; velocímetro solo lectura | P1 | Incidencia reportada en última APK; pendiente corrección | Iteración táctil (corrección) |
| UX-006 | UX | Afinar mando táctil de rumbo, timón, profundidad y telégrafo | P2 | Idea / revisión sobre controles precisos existentes | Por decidir |
| UX-007 | UX | Lupa de precisión para anotaciones y waypoints del mapa | P2 | Idea | Por decidir |
| UX-008 | UX | Acceso ergonómico a compresión temporal | P2 | Idea | Por decidir |
| UX-010 | UX | Muesca lateral desplegable de navegación entre estaciones, sin interferir con plóter activo | P1 | Definido conceptualmente; prototipo pendiente | Por decidir |
| UX-011 | UX | Evaluar integración de botones flotantes secundarios en menú lateral y paneles contextuales | P2 | Idea / subordinada a UX-010 | Por decidir |
| UX-009 | UX | Estación de escucha / hidrófonos con rumbos acústicos y registros de contacto | P1 | Idea técnica; requiere prototipo y revisión UX | Por decidir |
| AUD-001 | AUD | Música ambiental naval: referencia BSO *La caza del Octubre Rojo* | P2 | Idea / revisar derechos y arquitectura de audio | Por decidir |
| VIS-001 | VIS | Estados de mar 0/1/2 visualmente reconocibles | P1 | Por investigar / prototipo | Por decidir |
| VIS-002 | VIS | Oleaje visible, espuma y crestas sin cambiar física | P1 | Por investigar | Por decidir |
| VIS-003 | VIS | Verificar y mejorar ocultación de buques por horizonte y oleaje | P1 | Por investigar; distinguir efectos | Por decidir |
| VIS-004 | VIS | Movimiento de vista asociado a mar, coherente con instrumentos | P2 | Por investigar | Por decidir |
| VIS-005 | VIS | Periscopio panorámico sin distorsión ni errores angulares | P1 | Idea técnica prioritaria; requiere estudio | Por decidir |
| VIS-006 | VIS | Mejoras de terreno, barcos, niebla e iluminación | P2 | Idea | Por decidir |
| VIS-008 | VIS | Cielo: nubes, amaneceres, iluminación y atmósfera | P2 | Por investigar | Por decidir |
| VIS-009 | VIS | Costas y terreno: texturas, sombreado y bruma | P2 | Por investigar | Por decidir |
| VIS-010 | VIS | Aviones invisibles o poco legibles en vistas exteriores móviles | P1 | Incidencia por diagnosticar | Por decidir |
| VIS-011 | VIS | Identidad visual del submarino del jugador según clase/modelo | P2 | Limitación confirmada en vistas compartidas; requiere diseño | Por decidir |
| VIS-007 | VIS | Sala principal panorámica conservando píxeles originales | P3 | **Aplazado**: escaso retorno jugable | Sin asignar |
| CAR-001 | CAR | War Diary: diario persistente de patrullas | P1 | Propuesta técnica | Por decidir |
| CAR-002 | CAR | Distinciones / challenges verificables y coleccionables | P1 | Propuesta de diseño | Por decidir |
| CAR-003 | CAR | Vitrina de condecoraciones oficiales + distinciones | P1 | Propuesta de diseño | Por decidir |
| CAR-004 | CAR | Hall of Honor: legado entre carreras | P2 | Idea | Por decidir |
| CAR-005 | CAR | Alto mando reactivo: informes, reconocimientos y respuestas a solicitudes | P1 | Propuesta de diseño | Por decidir |
| CAR-006 | CAR | Tripulación persistente ligera: oficiales clave con identidad e historial | P2 | Propuesta de diseño; alto riesgo de sobrealcance | Por decidir |
| CAR-007 | CAR | Eventos de carrera de tripulación y decisiones de personal | P2 | Idea / requiere reglas y datos | Por decidir |
| CAR-008 | CAR | Objetivos de patrulla más variados y consecuencias | P2 | Idea / analizar misiones ya existentes | Por decidir |
| CAR-009 | CAR | Contexto de guerra del Pacífico que evoluciona con el calendario | P2 | Idea | Por decidir |
| CAR-011 | CAR | Órdenes dinámicas, misiones secundarias y decisiones de patrulla | P1 | Idea / auditoría de campaña pendiente | Por decidir |
| CAR-010 | CAR | Camarote del capitán como espacio narrativo y centro de carrera | P2 | Propuesta conceptual, condicionada a otras funciones | Por decidir |
| SIM-001 | SIM | Persistencia de consecuencias en el mundo de campaña | P3 | Exploratorio / cambio mayor | Sin asignar |
| SIM-002 | SIM | Búsqueda antisubmarina de escoltas basada en incertidumbre y datos del contacto | P1 | Investigación / evaluación comparativa | Por decidir |
| SIM-003 | SIM | Respuestas de mercantes y convoyes más creíbles y variadas | P2 | Investigación | Por decidir |
| SIM-004 | SIM | Decisiones de ataque con cargas y abandono de persecución | P1 | Investigación / balance | Por decidir |
| SIM-005 | SIM | Coordinación acotada de escoltas, convoyes y aviones | P2 | Exploratorio / investigar comunicaciones | Por decidir |
| SIM-007 | SIM | Auditoría histórica de doctrina naval japonesa y estadounidense frente al comportamiento actual | P1 | Por investigar | Por decidir |
| SIM-006 | SIM | Variación de comportamiento enemigo por calidad, equipo y periodo | P2 | Investigación histórica y técnica | Por decidir |
| AND-001 | AND | Guardado, carga y reanudación robustos en Android | P1 | Idea / auditoría | Por decidir |
| AND-002 | AND | Legibilidad y compatibilidad con pantallas/resoluciones | P2 | Idea | Por decidir |
| AND-003 | AND | Rendimiento, consumo y gestión de interrupciones | P2 | Idea | Por decidir |
| QA-001 | QA | Matriz de regresión por estaciones, controles y partidas | P1 | Pendiente de formalización | Por decidir |
| PUB-001 | PUB | Separación legal de motor y recursos originales para posible Google Play | P1 antes de publicar | Pendiente | Sin asignar |

## 3. Fichas de mejoras

### Controles táctiles y mapa

#### UX-001 — Cursor relativo de precisión en el mapa
- **Objetivo:** usar el dedo como touchpad relativo, apuntar con cursor persistente y operar con botón `CLICK` invisible en la esquina inferior izquierda, incluidas pulsaciones sostenidas para dibujar.
- **Alcance actual:** CHART TOOLS / PLOT COURSE; conserva gesto de zoom/pan de dos dedos fuera de CLICK y distingue cursor en mapa y paneles.
- **Criterio de aceptación:** trazar con lápiz, situar waypoints, cambiar herramientas y navegar sin clics fantasma, en S23; no afectar Classic ni ratón físico.
- **Estado:** implementado en rama de trabajo y valorado positivamente por el usuario; pendiente de integración estable y regresión formal.

#### UX-002 — Toque sobre herramienta del panel
- **Problema:** cambiar la herramienta requiere pulsar CLICK izquierdo incluso si el cursor está sobre CHART TOOLS.
- **Solución:** toque breve del dedo derecho sobre botón del panel = clic; arrastre = movimiento relativo; fuera del panel el toque no crea marcas accidentales.
- **Pruebas:** umbral tap/drag, cambio de herramienta, mapa sin pulsaciones no deseadas, trazado con CLICK.

#### UX-003 — Zona CLICK más cómoda
- **Solución:** ampliar zona inferior izquierda (orientación inicial: ~50 % de dimensión adicional, ajustable por pruebas).
- **Pruebas:** no solapa otras acciones, mantiene zoom y pan multitáctil, confortable con pulgar izquierdo.

#### UX-004 — Salida inmediata de herramientas
- **Solución:** botones inferiores derechos para volver al puente detectan toque absoluto, prioritario sobre cursor relativo.
- **Pruebas:** salir con cursor en cualquier posición; limpiar estado de touchpad y pulsaciones pendientes; evitar clic fantasma al abandonar.

#### UX-005 — Corrección: deslizador discreto en el TELÉGRAFO (no en el velocímetro)
- **Corrección expresa del usuario (2026-12-18, tras probar APK):** la implementación actual puso un control de órdenes en el **velocímetro**; esto NO es lo solicitado. El control táctil debe estar sobre el **telégrafo original**, conservando su apariencia y disposición.
- **Interacción requerida:** tocar y mantener el telégrafo → mostrar una **flecha/marcador amarillo en la posición original de ese mismo instrumento**, análogo a la indicación de COURSE y DEPTH; deslizar horizontalmente a la derecha aumenta la orden de máquinas **un escalón discreto** por umbral de desplazamiento y a la izquierda la reduce; mantener visualmente el valor/orden preseleccionado y confirmar mediante la misma mecánica de `DialScrubber` que COURSE/DEPTH (verificar exactamente cuándo hace commit). No hay selección continua ni regulación arbitraria de nudos.
- **Orden y límites:** navegar únicamente las órdenes reales válidas para el modo diésel/eléctrico (incluyendo stop/reverse/silent running cuando proceda), sin saltar pasos involuntarios, y detenerse en límites. Preservar el toque original del telégrafo si el comportamiento táctil no entra en conflicto; sin regresiones en ratón/Classic.
- **Velocímetro:** devolverlo a su estado previo de solo lectura y **retirar** el dial/arco/selector de órdenes añadido allí; su aguja sigue representando exclusivamente la velocidad real.
- **Código observado en `feature/mobile-touch-plotter` SHA `f74a420d`:** `src/game/stations/nav_panel.cpp::place_scrub_targets()` asigna `scrub_index_[3]` a `layout_.speed.rect` (debe apuntar al área del telégrafo si no interfiere); `draw_speed()` dibuja el arco amarillo con `pending(scrub_index_[3])` (retirarlo); `draw_telegraph()` no representa `pending`; el callback `engine_order` y la selección discreta por 12 px ya existen y deberían reutilizarse. El cambio debe invalidar el control del telégrafo (`controls_[1]`), no el velocímetro (`controls_[3]`).
- **Pruebas de aceptación en S23:** tocar telégrafo activa indicador amarillo **en el telégrafo**; arrastrar derecha/izquierda cambia exactamente un escalón por umbral; orden visible corresponde al estado real tras soltar; sin selector emergente en velocímetro; se conserva comportamiento de COURSE, DEPTH, chart, gestos y control original.
- **Estado/prioridad:** P1 · Incidencia confirmada por usuario en última APK; corrección pendiente de probar y aceptar · Próxima corrección de la iteración táctil.

#### UX-006/007/008 — Ergonomía adicional
- Evaluar precisión y consistencia de ajustes de rumbo/timón/profundidad; evitar duplicar funcionalidad que ya aporta `DialScrubber`.
- Estudiar lupa temporal del mapa **solo si** el cursor relativo no proporciona suficiente precisión.
- Mejorar accesibilidad de compresión temporal sin crear un HUD persistente que perjudique la inmersión.

#### UX-009 — Estación de escucha / hidrófonos
- **Problema:** actualmente el jugador recibe señales/rumbos acústicos dibujados directamente sobre la carta de navegación, sin una estación de sonar/hidrófonos para interpretar los contactos.
- **Código constatado:** `src/sim/sonar.cpp` calcula escucha pasiva, mensajes de hélices (#41/#42), rumbos relativos y pings; `src/game/stations/chart.cpp::draw_sound_bearings` pinta esos rumbos en el mapa. `src/game/station.h` enumera las 11 estaciones existentes (no hay sonar). Radar ya dispone de pantalla propia; no confundirlo con hidrófonos.
- **Objetivo de experiencia:** una estación de escucha coherente con un submarino estadounidense de la época, que permita consultar contactos por rumbo relativo/absoluto, clase de sonido y hora de última escucha; opcionalmente tomar marcaciones y enviarlas a la carta como anotaciones, sin proporcionar distancia exacta obtenida de datos internos de simulación.
- **Diseño incremental:** 1) auditoría del origen, duración y fiabilidad de datos acústicos y presentación de chart; 2) prototipo de consola Extended que use los contactos **ya conocidos** (sin nuevos cálculos de detección); 3) integración en navegación entre estaciones y controles táctiles; 4) evaluar registro de marcaciones históricas o triangulación manual solo si los datos y reglas lo permiten.
- **Decisión pendiente:** mantener señales de contacto acústico automáticas como reporte del operador (posiblemente con opción), o desplazarlas parcialmente a la estación para ganar inmersión; evitar obligar al usuario a gestionar cada contacto manualmente.
- **Riesgos:** `StationId` / `kStationCount` / mapeo SH.EXE de 11 estaciones, guardados, accesos del CONN, ubicación gráfica de una estación nueva y derechos de recursos originales; considerar página secundaria de estación existente antes de añadir ID nuevo. No reutilizar la consola radar como si fuese sonar.
- **Aceptación:** lectura de rumbos correcta frente a heading del jugador; actualización y caducidad de contactos sin filtrar información no detectada; funcionamiento de sensores, IA, audio, chart y guardados intacto; experiencia táctil S23 validada.
- **Prioridad/estado/release:** P1 · Idea técnica, no implementada · Sin asignar.

#### UX-010 — Navegación global mediante muesca lateral (referencia Silent Hunter II/III)
- **Objetivo:** acceso rápido a estaciones desde una pequeña pestaña/muesca en el borde izquierdo, presente en las estaciones compatibles, que abre un menú vertical con iconos y nombres; seleccionar destino cambia de estación y cierra el panel; pulsar fuera lo cierra.
- **Exclusión esencial:** en el modo activo de herramientas del plóter, la muesca debe desaparecer o quedar completamente deshabilitada y no interceptar ningún gesto, trazo, CLICK, zoom ni selección. No alterar la interfaz ni la lógica del plóter durante su uso.
- **Implementación:** reutilizar navegación y StationId existentes; capa de UI común y reversible, sin tocar imágenes centrales ni hotspots originales cuando esté cerrada. Verificar entrada/salida del modo de herramientas, rotación/resoluciones, cambio de estación y pulsaciones simultáneas.
- **Aceptación:** navegación fiable entre estaciones; ningún toque perdido en plóter activo; panel cerrado discreto; sin regresiones en Classic, ratón o guardados; validar en Galaxy S23.
- **Plan:** prototipo después del paquete táctil UX-002 a UX-005; no mezclar en V0.1a.3.
- **Prioridad/estado/release:** P1 · Diseño conceptual acordado · Sin asignar.

#### UX-011 — Consolidación opcional de controles flotantes
- **Idea:** evaluar qué botones flotantes añadidos por Extended pueden integrarse en el menú desplegable para mejorar limpieza visual. Separar navegación de herramientas táctiles; no ocultar controles imprescindibles durante trazado.
- **Condición:** probar primero UX-010 y conservar funcionalidad actual hasta validar alternativa; no retirar ni mover controles del plóter activo.
- **Prioridad/estado/release:** P2 · Idea dependiente de UX-010 · Sin asignar.

### Música y ambientación sonora

#### AUD-001 — BSO de *La caza del Octubre Rojo* como referencia ambiental
- **Idea del usuario:** incorporar música de atmósfera naval como la BSO de la película *La caza del Octubre Rojo* para reforzar inmersión, tensión y sensación de aislamiento.
- **Pendiente de decisión:** si se pretende reproducción opcional de archivos que el usuario aporta legítimamente (sin distribuirlos en la APK), integración de música compuesta/licenciada para el juego o solo dirección estética/musical inspirada en la atmósfera. No asumir permiso de distribución por tener copia de la película, disco o juego.
- **Propiedad intelectual:** no incluir ni descargar pistas, grabaciones, melodías o arreglos reconocibles de la BSO comercial en el repositorio/APK sin licencia adecuada. Si se comercializa, usar música original o expresamente licenciada; mantener atribuciones y pruebas documentales.
- **Diseño:** música opcional en menú/puerto o momentos narrativos, evitando cubrir sonidos tácticos vitales (hélices, sonar, motores, avisos); controles independientes de volumen/mute; considerar que el silencio también es un recurso de inmersión.
- **Código a revisar:** `src/audio/`, `src/app/sound_system.cpp`, `src/game/engine_sounds.cpp` y política Android de reproducción/interrupciones. No afirmar soporte de bandas sonoras externas sin probarlo.
- **Pruebas:** no impedir escuchar contactos acústicos; funcionamiento con auriculares, interrupciones Android, volumen y consumo; sin alterar la simulación.
- **Prioridad/estado/release:** P2 · Idea, no implementada · Sin asignar.

### Representación del mar y vistas exteriores

#### VIS-001 — Estado de mar perceptible
- **Problema:** Calm/Moderate/Heavy no se diferencian suficientemente a simple vista pese a que el estado del mar tiene consecuencias en el juego.
- **Código conocido:** `src/sim/weather.cpp` mantiene `sea_state` en `0, 1, 2`; `src/view/world_view.cpp` usa `sea_drift_step`; `src/view/backdrop.cpp` dibuja el plano de mar texturizado con `ART/SEA.PCC` y paletas `.ENV`.
- **Solución incremental:** distinguir patrones de agua, intensidad de crestas, espuma y cadencia de animación para los tres estados sin sustituir el motor.
- **Aceptación:** capturas y vídeos de **la misma escena** con estados 0/1/2 permiten identificarlos claramente sin un indicador numérico; coherente de día, noche y con niebla.
- **Restricción:** sin cambios en velocidad, hidrodinámica, probabilidades, detección o balística.

#### VIS-002 — Oleaje visible y espuma
- Empezar por olas visuales cercanas y espuma, usando el renderizado y paletas existentes.
- No incorporar geometría 3D de océano ni dependencias nuevas salvo que un prototipo demuestre que es imprescindible.
- Comprobar coste en S23, especialmente con aceleración de tiempo.

#### VIS-003 — Horizonte, hull-down y oclusión
- **Hallazgo confirmado:** en `src/view/object_draw.cpp`, `draw_ship` aplica hundimiento aparente del casco por distancia (`hull_down_start_yards`/`hull_down_end_yards`) y recorte a la línea de flotación.
- **Hipótesis del usuario:** en mar bravo los barcos lejanos parecen quedar detrás del mar.
- **Pendiente:** comprobar si la diferencia entre estados procede de ese efecto, de la oscilación de cámara, de la visibilidad o de otro mecanismo. **No asumir** que `hull-down` depende de `sea_state`: no se ha demostrado.
- **Prueba:** misma posición de barco y cámara, diferentes estados del mar; comparar capturas cuadro a cuadro, recortes y horizonte.
- **Evolución opcional:** oclusión temporal por crestas de olas, calculada de modo compatible con observación, referencias angulares y silueta real del barco.

#### VIS-004 — Movimiento coherente de cámara
- Investigar el `bob` y `world_view_window` antes de aumentar la oscilación.
- En el periscopio no desplazar marcadores y horizontes de forma inconsistente con la geometría de puntería.
- Considerar opción de reducir balanceo visual por accesibilidad y confort.

#### VIS-005 — Periscopio panorámico
- Aprovechar anchura de Android sin estirar objetos ni modificar relaciones angulares.
- Recalcular/validar coordenadas de interfaz, máscaras y marcadores; pruebas numéricas de rumbos y FOV en varias relaciones de aspecto.
- Sin cambios en detección ni precisión de torpedos por el mero cambio de formato.

#### VIS-006 — Barcos, terreno y condiciones atmosféricas
- Mejorar progresivamente claridad de barcos, tierra, niebla, iluminación y mar conservando el lenguaje gráfico clásico.
- Investigar los recursos, la profundidad de color y las limitaciones de paleta antes de elegir técnica.

#### VIS-008 — Cielo atmosférico y nubes de mayor calidad
- **Problema:** cielo panorámico de baja resolución, nubes poco expresivas y transiciones atmosféricas limitadas.
- **Código:** `src/view/backdrop.cpp` usa panorama `1280 x 65`, duplicado verticalmente; `src/view/world_palette.cpp` aplica luz diurna/nocturna y niebla; `src/view/world_view.cpp` carga la imagen desde `.ENV`.
- **Propuesta incremental:** evaluar mejor muestreo y resolución, variación visual de nubosidad coherente con weather, gradientes de horizonte/amanecer/atardecer y, solo después, capas de nubes con movimiento lento.
- **Restricciones:** no distorsionar azimut, referencias angulares, sol, luna u horizonte; no modificar detección, visibilidad física ni clima de simulación. Recursos originales sin redistribución no autorizada; cambios reversibles.
- **Pruebas:** comparación fija por clima, rumbo y hora (día/noche/amanecer); coste en S23; coherencia con paleta y mar.
- **Prioridad/estado/release:** P2 · Idea por investigar · Sin asignar.

#### VIS-009 — Costas, relieve y texturas terrestres
- **Problema:** superficies de tierra y siluetas costeras visualmente simples a diferentes distancias.
- **Código:** `src/view/terrain.cpp` triangula el mapa de alturas `.WLD` (dos triángulos por celda) y utiliza sombreado solar; `src/view/world_view.cpp` carga `ART/TTEXT.PCC` y tablas de sombras de la paleta.
- **Propuesta incremental:** mejorar textura y sombreado de superficies, profundidad por distancia/bruma y tratamiento visual de la línea de costa; evaluar objetos y rompientes sin modificar alturas del terreno.
- **Restricciones:** preservar coordenadas de costa, colisiones y visibilidad existentes; evitar añadir geometría o vegetación que falsifique observación/identificación; rendimiento Android.
- **Pruebas:** misma escena/cámara con antes-después en costa próxima y lejana, distintos niveles del mar, iluminación y niebla; perfilado en S23.
- **Prioridad/estado/release:** P2 · Idea por investigar · Sin asignar.

#### VIS-010 — Aviones visibles y contactos aéreos legibles en Android
- **Problema comunicado por el usuario:** actualmente no se distinguen los aviones en la vista exterior del móvil. Determinar si es ausencia real de renderizado, fallo de avistamiento o representación demasiado pequeña / de bajo contraste.
- **Código constatado:** `src/game/world_view_adapter.cpp` solo añade aeronaves individuales con `airborne() && sighted()` y formaciones `sighted()`; `src/view/object_draw.cpp` dibuja sprites por orientación (`draw_aircraft`) y formaciones como puntos de un píxel (`draw_air_group`); `src/sim/aircraft.cpp` gestiona avistamiento/actividad; `tests/airview_test.cpp` prueba el recorrido avión avistado → objeto de escena.
- **Primero diagnosticar:** comprobar generación/presencia de aviones, bandera de avistamiento, filtro de escena, rangos de proyección, cuadro de sprite y color/paleta; reproducir en el puente, periscopio y según corresponda en estaciones exteriores con condiciones controladas, de día y noche.
- **Propuesta si se confirma problema visual:** mejorar contraste y silueta de aeronaves detectadas, mínimo de legibilidad visual a distancias justificadas, iconografía de contacto lejano solo si es coherente con la detección y estética original; preservar escala angular y orientación.
- **No alterar:** IA, frecuencia de ataques, detección, alcance visual real, balística, colisiones, posiciones, ni mostrar blancos no detectados. No confundir mejora de visualización con revelación de amenazas ocultas.
- **Aceptación:** avión conocido y avistado visible en capturas reproducibles y en Galaxy S23 a distancias pertinentes; no visible antes de avistamiento; referencias de posición y tamaño consistentes; no regresiones en Classic/periscopio ni pérdida sustancial de FPS.
- **Pruebas:** ampliar `tests/airview_test.cpp` con aserciones visuales/píxeles según distancia y fondos claros/oscuros; APK de prueba mediante GitHub Actions y verificación manual en S23.
- **Prioridad/estado/release:** P1 · Incidencia por diagnosticar · Sin asignar.

#### VIS-011 — Diferenciación gráfica por modelo de submarino
- **Problema comunicado:** el submarino del jugador se ve esencialmente igual en diferentes clases/modelos, restando identidad al cambio de buque y al progreso de carrera.
- **Hallazgo verificado:** el puente carga `ART/BRIDGE.PCX` y `ART/BRIDGE.SHP` de forma fija (`src/game/stations/bridge.cpp`); la sala principal carga `CONN.PCX`, `CONN.PAL`, `CONN.SHP` de forma fija (`src/game/stations/conn.cpp`); la estación de cañón carga `ART/DECKGUN.PCX` / `ART/DECKGUN.SHP` fijos. Por otro lado, `src/assets/dat_tables.h::SubClass` ya tiene nombres de recursos de silueta y perfil (`sprite_silhouette`, `sprite_profile`), además de dimensiones/equipamiento particulares; esto **no** significa que existan recursos gráficos originales de todas las estaciones por cada clase.
- **Objetivo:** que Gato/Balao/Tambor y otras clases representadas se distingan visualmente donde tenga sentido: cubierta, silueta, torreta, armamento y elementos visibles desde el puente; nunca cambios cosméticos que contradigan el modelo real.
- **Fase 1 / auditoría:** inventariar clases en `SUBS.DAT`, imágenes `SUBPICS.SHP` y recursos de puente/deckgun; identificar modelos verdaderamente distintos y configuraciones de época, con referencias históricas.
- **Fase 2 / prototipo:** variaciones de cubierta/torreta/cañones en la vista exterior a partir de recursos disponibles o arte nuevo autorizado; conservar proyección y puntos de referencia. Interiores solo con variantes reales documentadas y retorno visual suficiente.
- **No hacer:** estirar geometría de cubierta para simular una clase distinta; recolorear sin rigor como sustituto; reemplazar `CONN.PCX` por recreaciones genéricas; distribuir recursos de Silent Hunter protegidos en APK pública.
- **Aceptación:** dos clases seleccionadas muestran diferencias verificables en su estructura visible al cambiar de submarino; los elementos corresponden a su configuración; no alterar físicas, vista angular, puntería, hotspots, guardado ni comportamiento Classic; verificar S23.
- **Prioridad/estado/release:** P2 · Diseño por explorar · Sin asignar.

#### VIS-007 — Sala principal panorámica [APLAZADA]
- Propuesta considerada, pero el usuario **no percibe suficiente mejora jugable** al extender los laterales.
- **Decisión:** no priorizar ni añadir cuadros de instrumentos redundantes que eviten recorrer el submarino.
- Si algún día se retoma: mantener **intactos los píxeles centrales** de `CONN.PCX`, adaptar `CONN.SHP`/hotspots con verificación pixel a pixel y justificar la utilidad real.

### Carrera, progresión y coleccionismo (Career Enhanced)

**Principio transversal:** mantener el tono de simulación histórica. La progresión debe dejar recuerdos, reconocimiento y decisiones; **no** introducir árboles de habilidades o bonificaciones mágicas que aumenten el daño o la precisión.

#### CAR-001 — War Diary
- Guardar cada patrulla completada con fecha, submarino, zona, duración, buques, tonelaje, daños, resultado y eventos **realmente registrados**.
- Añadir una pantalla de historial consultable desde la base, sin sustituir informes originales.
- **Fuente:** `career_patrol_flow.cpp` recibe `MissionResults` y agrega hundimientos; `career.h` conserva resumen e historial de hundimientos.
- **Persistencia:** archivo auxiliar Extended versionado, aislado de `ROSTER<n>.SAV`; gestionar lectura sin archivo, borrado y backup/restauración.
- **Aceptación:** no duplicar patrullas al recargar, historial visible tras cerrar/reabrir, carreras antiguas cargan normalmente y solo muestran datos antiguos realmente disponibles.

#### CAR-002 — Challenges / distinciones
- Crear **distinciones de carrera** (diferentes de las medallas oficiales) por logros verificables.
- Categorías iniciales: combate, supervivencia, navegación, operaciones especiales y trayectoria.
- Ejemplos conceptuales: **First Blood** (primer hundimiento), **Silent Hunter** (patrulla con hundimientos y sin daño), **Against All Odds** (regresar tras daños críticos), **Master Navigator** (varias patrullas con realismo de navegación); **definir condiciones precisas** antes de codificar.
- Alcance inicial sugerido: 10–15 desafíos comprobables con telemetría existente; catálogo ampliable a 25–40 después.
- **No** crear desafíos imposibles de verificar o fácilmente explotables cambiando realismo al final.
- Guardar ID estable, fecha, patrulla y nivel; evitar premios duplicados y mantener compatibilidad futura.

#### CAR-003 — Vitrina de medallas y distinciones
- Pantalla `DECORATIONS & DISTINCTIONS` desde `VIEW CAREER`.
- Mostrar por separado medallas oficiales ya concedidas y nuevos challenges, con detalles de obtención y elementos bloqueados/pendientes.
- Preservar criterios originales de Bronze Star, Silver Star, Navy Cross, DSM, Medal of Honor y citaciones; no conceder condecoraciones reales por logros inventados.
- Diseño acorde al juego: expediente/estuche militar, navegación táctil sencilla y buena legibilidad.

#### CAR-004 — Hall of Honor
- Colección **global del jugador** separada del expediente de cada comandante: conserva distinciones obtenidas entre carreras, incluso tras la muerte del personaje.
- La carrera individual conserva su propio historial y premios.
- Definir política de importación, reinicio/backup y evitar mezclas entre perfiles o instalaciones.

#### CAR-005 — Alto mando y reputación
- Dar visibilidad y narrativa a eventos existentes: ascensos, nuevas unidades, transferencias, equipamiento, cartas de advertencia y solicitudes `REQUESTS`.
- Explicar por qué una solicitud se concede/rechaza y qué posibilidad se abre; **no** crear sistema de reputación numérico hasta comprobar si las reglas actuales cubren la necesidad.
- Referencias: `career_rules.cpp`, `career_requests.cpp`, `career_letters.cpp` y flujo de puerto.
- Las consecuencias deben seguir siendo las que computa el motor, salvo evolución diseñada explícitamente.

#### CAR-006 — Tripulación persistente ligera
- **Visión:** 5–6 personas clave, con nombre, rol, experiencia cualitativa (Green/Trained/Experienced/Veteran), estado e historial; el resto de la dotación sigue agregado.
- Posibles puestos: segundo comandante, sonar, máquinas, torpedos, navegación y radio.
- Integrar `CREW ROSTER` en el puerto, sin minijuego obligatorio ni gestión de 50 marineros.
- **Código existente:** resultado de misión con `crew` agregado y mensajes `CrewReport`, pero no se ha identificado un roster persistente individual.
- Primera fase **narrativa**; no multiplicadores arbitrarios de detección, precisión o reparación.
- Persistencia propia Extended; definir qué ocurre al cambiar de submarino.

#### CAR-007 — Acontecimientos y decisiones de tripulación
- Traslados, reemplazos, condecoraciones/reconocimientos y, solo si hay soporte suficiente, heridas o bajas.
- Eventos justificados por datos y reglas, no generados por texto que contradiga la simulación.
- Algunas decisiones desde puerto: solicitar retención de un veterano, aceptar sustituto o mantener parte de la tripulación al cambiar de barco.
- No añadir acciones obligatorias cada patrulla.

#### CAR-008 — Operaciones más variadas
- Analizar primero las misiones de rescate, reconocimiento y patrulla que ya soporta el juego; presentar objetivos y resultados con mayor continuidad.
- Considerar objetivos secundarios opcionales que introduzcan verdaderos dilemas de riesgo, combustible, torpedos y exposición.
- No premiar solo tonelaje hundido.

#### CAR-011 — Misiones y órdenes dinámicas de patrulla
- **Problema:** patrullas de carrera repetitivas centradas en permanecer en un área y hundir tonelaje.
- **Diseño:** combinar interdicción histórica con reconocimiento, vigilancia, rescate de aviadores, recogida/desembarco de personal y operaciones especiales, solo donde existan sistemas o se justifique ampliarlos. Distinguir objetivos principales, secundarios y oportunidades emergentes.
- **Dinamismo:** órdenes de radio durante la patrulla, inteligencia incompleta sobre rutas/convoyes, cambios plausibles de destino, ventanas temporales y decisiones sobre combustible, torpedos, riesgo y regreso a base; no garantizar encuentros artificialmente.
- **Evaluación:** valorar cumplimiento, información obtenida, supervivencia y retorno, además de tonelaje; consecuencias narrativas/carrera coherentes con CAR-001/005/008/009.
- **Primero auditar:** generación de misiones, eventos, comunicaciones, condiciones de victoria, resultados y persistencia en Extended; separar capacidades existentes de nuevas. Evitar sobrecargar de eventos o alterar ritmo de navegación.
- **Aceptación:** patrullas con decisiones significativas y resultados verificables; no crear objetivos imposibles por falta de mecánica; reproducibilidad, compatibilidad de guardados y pruebas en S23.
- **Prioridad/estado/release:** P1 · Idea por investigar · Sin asignar.

#### CAR-009 — Una guerra que progresa
- Primera etapa: contexto histórico y boletines del Pacífico acordes con fecha y zona, cambios en recursos y amenazas ya modeladas.
- Segunda etapa (opcional): eventos de campaña que condicionan futuras operaciones.
- Diferenciar claramente datos históricos, información conocida por el jugador y eventos inventados para la ficción.

##### CAR-010 — Camarote del capitán como centro narrativo de carrera
- **Problema:** el camarote aporta actualmente poca utilidad y se percibe como una sala decorativa.
- **Propuesta:** integrar progresivamente diario de guerra (CAR-001), cartas y órdenes (CAR-005), medallas y distinciones (CAR-002/003), roster de oficiales (CAR-006), y solicitudes existentes, con objetos interactivos en escritorio, pared o archivador.
- **Principio:** preservar la inmersión de recorrer estaciones; no convertir la estancia en HUD universal de rumbo, velocidad, profundidad o estado de combate, ni añadir microgestión constante.
- **Implementación por fases:** (1) accesos funcionales reutilizando pantalla y hotspots existentes; (2) pequeños elementos visuales persistentes reflejando logros; (3) decisiones de carrera únicamente cuando los sistemas subyacentes estén implementados.
- **Código a revisar:** `src/game/stations/cabin.cpp`, `src/game/stations/conn.cpp` y navegación/guardado de carrera; recursos originales obligatorios como referencia y derechos independientes.
- **Prioridad/estado/release:** P2 · Propuesta conceptual dependiente de CAR-001/003/005/006 · Sin asignar.

### SIM-001 — Persistencia real del mundo de guerra [EXPLORATORIO]
- Posible consecuencia a largo plazo de convoyes interceptados, bases, actividad enemiga y resultados de patrulla.
- Exige estudiar generación de encuentros, IA y guardado de campaña; **no** asumir que cabe como extensión menor de UI.
- Posponer hasta validar War Diary, challenges y progresión de puerto.

### Inteligencia enemiga — investigación y mejoras incrementales

**Diagnóstico inicial de `main` (2026-12-18):** `src/sim/ai_ship.h/.cpp` ya contienen 23 estados de IA naval: persecución, investigación, búsqueda, ataque, lanzamiento de cargas, reagrupación y evasión. Hay zigzag de convoyes, breakaway de mercantes y manejo de contactos. `src/sim/sonar.cpp` modela ecos activos/pasivos con mar, ruido y tripulación; `src/sim/aircraft.cpp` contiene patrulla y ataques. Existen `tests/sim_ai_test.cpp` y `tests/sim_air_test.cpp`. Son capacidades ya existentes, **no funcionalidades nuevas por implementar**.

#### SIM-002 — Búsqueda de escoltas basada en contacto e incertidumbre
- **Objetivo:** tácticas de investigación y búsqueda plausibles, sin acceso a la posición real de un submarino no detectado; búsqueda alrededor de datum y sus últimas estimaciones, condicionada por calidad/antigüedad del contacto.
- **Auditar:** modos `kHunt`, `kSearch`, `kInvestigate`, `kCircleSearch`, actualización de `ShipAiContact`, difusión entre unidades, uso de sonares y sectores ciegos.
- **Prueba:** escenarios repetibles con igual semilla y diferentes velocidades/profundidades/baffles; comparar tiempo de reacquisición, trayectorias y tasa de supervivencia con original.
- **Prioridad/estado/release:** P1 · Investigación, sin cambios implementados · Sin asignar.

#### SIM-003 — Evasión y protección de convoyes
- **Objetivo:** respuesta táctica variada a avistamientos, torpedos y barcos alcanzados sin ruptura artificial de formaciones o telepatía entre buques.
- **Auditar:** planes zigzag y breakaway que ya existen, alertas, escoltas que abandonan formación, retorno de escoltas y transferencia de mando del convoy.
- **Pruebas:** escolta presente/ausente, ataque frontal/lateral, convoy nocturno y múltiples blancos; sin encallamientos ni loops de navegación.
- **Prioridad/estado/release:** P2 · Investigación · Sin asignar.

#### SIM-004 — Ataques antisubmarinos y abandono
- **Objetivo:** que lanzamiento de cargas, reataque, profundidades estimadas y desistimiento respondan al estado del contacto y las capacidades del escolta; evitar ataques mecánicos o precisión omnisciente.
- **Auditar:** `depth_charge_run`, `kAttackRun`, `kOpening`, `kReturn`, estimación de profundidad, munición y búsqueda tras pérdida de contacto, sin destruir el equilibrio.
- **Pruebas:** ataques con contacto firme, perdido o falso; limitación de munición, cambios de profundidad y distractores. Registrar y comparar métricas con base `main`.
- **Prioridad/estado/release:** P1 · Investigación y balance · Sin asignar.

#### SIM-005 — Coordinación realista de fuerzas enemigas
- **Objetivo:** evaluar la transmisión plausible de alertas entre escoltas/convoyes y posible intervención aérea, respetando conocimiento local, radio, condiciones y distancias.
- **Auditar:** `broadcast_contact`, `contact_group`, alertas y `aircraft.cpp`; distinguir mecanismos actuales de comportamientos no existentes.
- **Riesgos:** coordinación excesiva vuelve al enemigo omnisciente y cambia muy fuertemente la dificultad.
- **Prioridad/estado/release:** P2 · Exploratorio · Sin asignar.

#### SIM-006 — Doctrina, calidad y periodo
- **Objetivo:** diversidad perceptible y plausible por unidad, entrenamiento, equipamiento y calendario de guerra, sin atributos arbitrarios ni homogeneización.
- **Auditar:** parámetros de tripulación/clase, rangos de sonar, generación de fuerzas, disponibilidad histórica y ajustes de dificultad actuales.
- **Prueba:** mismo encuentro contra distintos tipos y niveles, sin introducir capacidades históricamente anacrónicas.
- **Prioridad/estado/release:** P2 · Investigación · Sin asignar.

#### SIM-007 — Auditoría de doctrina naval histórica y comportamiento simulado
- **Alcance:** investigar tácticas documentadas de escoltas y convoyes japoneses, patrullas aéreas y procedimientos de la tripulación submarina estadounidense; contrastar manuales, informes de patrulla y fuentes primarias con estados y decisiones reales del motor.
- **Método:** matriz fuente histórica → conducta observada en código/escenario → diferencia demostrada → propuesta de regla y pruebas. Separar evidencia, inferencia y elección de diseño; considerar equipamiento, año, errores humanos y límites de información.
- **Primer caso:** pérdida de contacto acústico: última marcación, antigüedad, incertidumbre, decisiones de búsqueda, reataque o retorno al convoy. Verificar primero si la simplificación existe.
- **Restricciones:** no introducir LLM en tiempo real ni mejorar dificultad mediante omnisciencia; no cambiar física o sensores salvo iniciativa aparte. Prototipos Extended y regresión frente a IA original.
- **Prioridad/estado/release:** P1 · Investigación histórica/técnica · Sin asignar.

**Regla de desarrollo IA:** no incorporar ML/LLM como controlador operativo; empezar por instrumentar trazas de estados, registrar semilla y escenarios de referencia, hacer una modificación acotada por vez y comparar dificultad, coherencia, rendimiento, guardado/carga y regresión en Classic. Cualquier nueva regla, Extended-only y controlada por configuración, evitando introducir nuevos campos en `ROSTER<n>.SAV` sin plan de compatibilidad.

### Plataforma, QA y publicación

#### AND-001 — Persistencia y reanudación Android
- Verificar guardado/carga después de suspensión, cierre, actualización de APK y falta de recursos; proteger partidas antes de instalar builds con firma diferente.

#### AND-002 — Resoluciones y legibilidad
- Pruebas en S23 y posteriormente otras relaciones de aspecto/tabletas; textos y objetivos táctiles legibles sin quitar inmersión.

#### AND-003 — Rendimiento y batería
- Medir consumo y frames en mar, estaciones y compresión temporal; evitar renderizado caro que no sea necesario cuando se está en una estación estática.

#### QA-001 — Regresión y aceptación
- Checklist mínima por release: Chart Tools, Plot Course, multitouch, ratón, controles de navegación, puente, periscopio, guardado/carga, carrera y Classic.
- Conservar SHA, run de GitHub Actions, APK, pruebas automatizadas y resultado de instalación en S23.

#### PUB-001 — Distribución
- El código del motor es MIT, pero los recursos de Silent Hunter tienen derechos independientes.
- Antes de publicar en Google Play, separar motor/recursos, verificar licencias y atribuciones, dependencias, obligaciones de la plataforma, firma y política de distribución.

## 4. Dependencias y orden sugerido de exploración (no releases)

1. **Cerrar controles táctiles**: UX-002 → UX-003 → UX-004 → UX-005; validar sobre UX-001.
2. **Navegación lateral**: prototipo UX-010 tras validar UX-002 a UX-005; UX-011 solo si no perjudica plóter.
3. **Prototipo visual comparativo del mar**: VIS-001 + investigar VIS-003; luego VIS-002/VIS-004 si aportan valor.
4. **Progresión de carrera de bajo riesgo**: CAR-001 (historial) → CAR-002/CAR-003 (desafíos y colección) → CAR-005 (alto mando).
5. **Progresión profunda**: CAR-006/CAR-007 (tripulación), CAR-008/CAR-009 (operaciones/guerra), evaluar SIM-001 más adelante.
6. **Periscopio**: VIS-005 se puede estudiar en paralelo con la línea visual, con pruebas geométricas específicas.

## 5. Registro de decisiones

| Fecha | Decisión |
|---|---|
| 2026-12-17 | Mantener el cursor relativo y CLICK virtual como base de precisión del mapa; tres fixes pendientes de toque directo, área CLICK y salida absoluta. |
| 2026-12-17 | Se acordó seleccionar solo órdenes discretas de máquinas; referencia inicial al reloj de velocidad, ahora corregida expresamente por feedback de uso del 18/12. |
| 2026-12-18 | **UX-005 rectificado:** marcador amarillo y deslizador discreto pertenecen al TELÉGRAFO, no al velocímetro. Retirar selector del velocímetro. Derecha sube órdenes, izquierda baja, como Course/Depth pero en pasos. |
| 2026-12-17 | **Aplazar la sala principal panorámica**: aumentar anchura o poner dashboards redundantes no justifica la pérdida de inmersión al recorrer estaciones. |
| 2026-12-17 | Career Enhanced debe aportar memoria, desafíos coleccionables, reconocimiento y consecuencias; evitar gamificación superficial. |
| 2026-12-17 | Tripulación persistente: pocos oficiales y mínima microgestión; efectos sobre simulación únicamente tras diseño y validación específica. |
| 2026-12-17 | Priorizar que los tres estados del mar sean distinguibles; investigar primero render actual, oclusión/horizonte y oscilación sin asumir su relación causal. |
| 2026-12-17 | No fijar todavía asignación de features a releases: backlog primero, planificación después. |
| 2026-12-17 | Estudiar cielo (VIS-008) y terreno/costas (VIS-009) por mejoras graduales de render sin cambiar visibilidad, geometría navegable ni simulación. |
| 2026-12-17 | Investigar la ausencia visual de aeronaves (VIS-010) antes de rediseñar sprites; mantener filtros de avistamiento y no revelar contactos no detectados. |
| 2026-12-17 | Explorar una estación de escucha (UX-009) que reinterprete los contactos acústicos existentes sin alterar detección; camarote como hub narrativo (CAR-010), condicionado a funcionalidades reales de carrera. |
| 2026-12-18 | IA enemiga: primero medir búsqueda, ataques y reacción de convoyes ya existentes; evitar enemigos omniscientes, cambios a Classic o aumentos indiscriminados de agresividad. |
| 2026-12-18 | Explorar música ambiental inspirada en la atmósfera de *La caza del Octubre Rojo* (AUD-001); la BSO comercial no se incluirá en una APK pública sin licencia. |
| 2026-12-18 | Investigar identidad visual del submarino por clase (VIS-011), empezando por cubierta/torreta/armamento y sin rediseñar interiores genéricos sin evidencia. |

| 2026-12-18 | Menú lateral de navegación UX-010 inspirado en SH II/III: muesca izquierda en estaciones, completamente inactiva durante uso de herramientas del plóter; no incluir en siguiente paquete V0.1a.3. UX-011 evalúa posteriormente retirar controles flotantes redundantes. |
| 2026-12-18 | Auditar doctrina histórica (SIM-007) y simplificación de incertidumbre tras pérdida de contacto antes de modificar IA; evaluar plausibilidad, no solo agresividad. |
| 2026-12-18 | Carrera: estudiar misiones más variadas y órdenes dinámicas (CAR-011), inteligencia incompleta, decisiones de riesgo y evaluación más allá de tonelaje, sin convertir cada patrulla en cadena de eventos. |

## 6. Registro de releases (pendiente de planificación)

| Release | Rama/commit | Alcance (IDs) | APK/Actions | Pruebas S23 | Estado |
|---|---|---|---|---|---|
| Iteración experimental del plotter | `feature/mobile-touch-plotter` / `7abbd27e` | UX-001 | [Actions 50085937518](https://github.com/pblangar/SilentHeritage/actions/runs/50085937518) | Éxito comunicado por usuario, sin acta de QA formal | No integrado en `main` |
| Próxima release | Por decidir | Por decidir | — | — | Sin planificar |

## 7. Plantilla para nuevas ideas

```markdown
### [ID] — Título
- **Problema / oportunidad:**
- **Experiencia deseada:**
- **Alcance y exclusiones:**
- **Código o recursos relacionados:**
- **Hipótesis a verificar:**
- **Criterios de aceptación:**
- **Pruebas / riesgos / compatibilidad:**
- **Prioridad:** P1/P2/P3
- **Estado:** Idea/Por investigar/Definido/En desarrollo/...
- **Release:** Sin asignar
```

## 8. Cómo mantenerlo actualizado

- Archivo recomendado en el repositorio: `docs/mobile-backlog.md` (nombre editable).
- Tras cada sesión: añadir ideas y decisiones; no cambiar `Estado` a «Integrado» sin confirmar commit en `main`.
- Al abrir una rama o tarea Codex: vincular IDs de backlog, commit y pruebas. Al cerrar: actualizar criterios, estado y lecciones aprendidas.
- Asignar IDs a releases **solo al planificarlas**, no al capturar ideas.