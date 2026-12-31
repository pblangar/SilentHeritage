# Silent Heritage Mobile — Backlog de mejoras

> **Documento vivo** · Última revisión: **30 de diciembre de 2026** · Repositorio de trabajo: [pblangar/SilentHeritage](https://github.com/pblangar/SilentHeritage) · Rama estable: `main`.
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

### Estado técnico al revisar el backlog

- Base revisada de `main`: `53562bb`, que incorpora la gestión de releases y la gobernanza de las PR [#3](https://github.com/pblangar/SilentHeritage/pull/3) y [#4](https://github.com/pblangar/SilentHeritage/pull/4).
- UX-001 a UX-005 se validaron en Galaxy S23 y se integraron mediante la [PR #2](https://github.com/pblangar/SilentHeritage/pull/2). El commit de integración es `58dd7c8`. La [APK experimental de main](https://github.com/pblangar/SilentHeritage/actions/runs/50481111224) se compiló desde ese commit.
- El [roadmap](../ROADMAP.md) identifica `v0.9.0` como base táctil. Bottom Bar Touch V1 está previsto para `v1.0.0-rc.1` y candidatas posteriores, antes de la primera estable `v1.0.0`. Esta planificación no representa tags o publicaciones existentes. El procedimiento está en [RELEASING.md](../RELEASING.md).

## 2. Vista general del backlog

| ID | Área | Mejora / resultado esperado | Prio. | Estado | Release |
|---|---|---|---|---|---|
| UX-001 | UX | Cursor relativo y botón CLICK virtual para trazado de mapa | P1 | Integrado y validado en S23 | Base v0.9.0 |
| UX-002 | UX | Toque directo sobre botones de CHART TOOLS | P1 | Integrado y validado en S23 | Base v0.9.0 |
| UX-003 | UX | Ampliación de zona CLICK inferior izquierda | P1 | Integrado y validado en S23 | Base v0.9.0 |
| UX-004 | UX | Botones de salida/regreso al puente con toque directo | P1 | Integrado y validado en S23 | Base v0.9.0 |
| UX-005 | UX | Arrastre horizontal por órdenes discretas en el telégrafo y flecha amarilla en iluminación normal y roja | P1 | Integrado y validado en S23 | Base v0.9.0 |
| UX-006 | UX | Afinar mando táctil de rumbo, timón, profundidad y telégrafo | P2 | Idea / revisión sobre controles precisos existentes | Por decidir |
| UX-007 | UX | Lupa de precisión para anotaciones y waypoints del mapa | P2 | Idea | Por decidir |
| UX-008 | UX | Acceso ergonómico a compresión temporal | P2 | Idea | Por decidir |
| UX-010 | UX | Navigation Panel V1 | P1 | Descartado por decisión de producto | — |
| UX-011 | UX | Evaluar integración de botones flotantes secundarios en menú lateral y paneles contextuales | P2 | En pausa tras el descarte de UX-010 | Por decidir |
| UX-012 | UX | Bottom Bar Touch V1 para Android Extended | P1 | Integrado en main (PR #6); ergonomía aceptada con UX-014 | v1.0.0, pendiente de publicación |
| UX-013 | UX | Corregir el bloqueo de arrastre de Chart Tools en Android | P1 | Integrado en main (PR #9); prueba específica en S23 no registrada | v1.0.0, pendiente de publicación |
| UX-014 | UX | Mejorar la precisión táctil de la barra inferior de Android Extended | P1 | Integrado en main y validado en Galaxy S23 | v1.0.0, pendiente de publicación |
| UX-009 | UX | Estación de escucha / hidrófonos con rumbos acústicos y registros de contacto | P1 | Idea técnica; requiere prototipo y revisión UX | Por decidir |
| AUD-001 | AUD | Música ambiental naval: referencia BSO *La caza del Octubre Rojo* | P2 | Idea / revisar derechos y arquitectura de audio | Por decidir |
| VIS-001 | VIS | Estados de mar 0/1/2 visualmente reconocibles | P1 | Por investigar / prototipo | Por decidir |
| VIS-002 | VIS | Oleaje visible, espuma y crestas sin cambiar física | P1 | Por investigar | Por decidir |
| VIS-003 | VIS | Verificar y mejorar ocultación de buques por horizonte y oleaje | P1 | Por investigar; distinguir efectos | Por decidir |
| VIS-004 | VIS | Movimiento de vista asociado a mar, coherente con instrumentos | P2 | Por investigar | Por decidir |
| VIS-005 | VIS | Periscopio panorámico sin distorsión ni errores angulares | P1 | Idea técnica prioritaria; requiere estudio | Por decidir |
| VIS-006 | VIS | Mejoras de terreno, barcos, niebla e iluminación | P2 | Idea | Por decidir |
| VIS-008 | VIS | Bridge Atmosphere Pass: cielo, iluminación, horizonte y atmósfera | P2 | Diseño preliminar / validación técnica pendiente | Por decidir |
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
| SIM-001 | SIM | Tráfico marítimo persistente en Carrera: conservar convoyes, rutas, barcos y consecuencias entre encuentros | P1 | Investigación arquitectónica; diseño por fases, sin implementar | Por decidir |
| SIM-002 | SIM | Búsqueda antisubmarina de escoltas basada en incertidumbre y datos del contacto | P1 | Investigación / evaluación comparativa | Por decidir |
| SIM-003 | SIM | Evasión de convoyes: máxima potencia, recuperación de velocidad de crucero y ruta (especialmente Carrera) | P1 | Auditoría parcial de código; diseño y pruebas pendientes | Por decidir |
| SIM-004 | SIM | Decisiones de ataque con cargas y abandono de persecución | P1 | Investigación / balance | Por decidir |
| SIM-005 | SIM | Alerta operacional: avisos, respuesta naval/aérea y vigilancia estratégica de rutas | P1 | Auditoría parcial: alerta por ruta existente; refuerzos dirigidos pendientes | Por decidir |
| SIM-007 | SIM | Auditoría histórica de doctrina naval japonesa y estadounidense frente al comportamiento actual | P1 | Por investigar | Por decidir |
| SIM-006 | SIM | Variación de comportamiento enemigo por calidad, equipo y periodo | P2 | Investigación histórica y técnica | Por decidir |
| SIM-008 | SIM | Adquisición inicial de contacto en encuentros nocturnos | P1 | Integrado en main (PR #12); prueba específica en S23 no registrada | v1.0.0, pendiente de publicación |
| AND-001 | AND | Guardado, carga y reanudación robustos en Android | P1 | Idea / auditoría | Por decidir |
| AND-002 | AND | Legibilidad y compatibilidad con pantallas/resoluciones | P2 | Idea | Por decidir |
| AND-003 | AND | Rendimiento, consumo y gestión de interrupciones | P2 | Idea | Por decidir |
| AND-004 | AND | Firma persistente y versionado Android para desarrollo y releases | P1 | Integrado en main y validado en S23 con actualización sin pérdida de partidas | Infraestructura para v1.0.0 |
| QA-001 | QA | Matriz de regresión por estaciones, controles y partidas | P1 | Pendiente de formalización | Por decidir |
| PUB-001 | PUB | Separación legal de motor y recursos originales para posible Google Play | P1 antes de publicar | Pendiente | Sin asignar |

## 3. Fichas de mejoras

### Controles táctiles y mapa

#### UX-001 — Cursor relativo de precisión en el mapa
- **Integrado:** cursor relativo persistente con CLICK virtual, incluida pulsación sostenida para dibujar. El zoom y el desplazamiento con dos dedos se conservan cuando ambos empiezan fuera de CLICK.
- **Regresión:** comprobar trazos, waypoints, cambios de herramienta y que Classic y el ratón mantienen su manejo.

#### UX-002 — Toque sobre herramienta del panel
- **Integrado:** un toque breve sobre CHART TOOLS selecciona la herramienta. El arrastre mueve el cursor. Un toque en el mapa no crea una marca.
- **Regresión:** comprobar el umbral entre toque y arrastre y el trazado mediante CLICK.

#### UX-003 — Zona CLICK más cómoda
- **Integrado:** la zona virtual inferior izquierda aumenta un 50 % en superficie respecto al prototipo anterior.
- **Regresión:** comprobar los gestos iniciados cerca del borde de CLICK y el uso de dos dedos fuera de la zona.

#### UX-004 — Salida inmediata de herramientas
- **Integrado:** EXIT en PLOT COURSE y CONN en la barra de mandos admiten toque directo.
- **Regresión:** salir con el cursor en cualquier posición y verificar que se cancelan las pulsaciones pendientes.

#### UX-005 — Órdenes discretas en el telégrafo
- **Integrado:** mantener el telégrafo activa la preselección. El arrastre horizontal avanza o retrocede una orden discreta por umbral y al soltar se confirma. La flecha amarilla se dibuja sobre el instrumento también en el panel rojo. El velocímetro indica la velocidad real.
- **Regresión:** comprobar límites, órdenes válidas, cancelación, iluminación normal y roja, COURSE, DEPTH y Classic.
- **Evidencia:** corrección en `610be8d`, integrada en la PR #2 tras la validación del propietario. Véase la [guía del plóter y del telégrafo](mobile-plotter.md).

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

#### UX-010 — Navigation Panel V1
- **Objetivo:** acceso rápido a estaciones mediante una muesca lateral que abre un panel de cinco botones. Al elegir un destino, se cambia de estación y se cierra el panel. El toque fuera lo cierra.
- **Exclusión:** mientras estén activas las herramientas del plóter, el panel y su activador quedan fuera de la interacción. No interceptan selección, trazo, CLICK, zoom ni desplazamiento.
- **Diseño:** reutilizar la navegación y los identificadores de estación existentes. Los destinos y su orden se documentarán en la propuesta técnica con la especificación aprobada.
- **Aceptación:** verificar los cinco botones, cierre, cambio de estación, resolución y rotación, y ausencia de regresiones en el plóter, Classic, ratón y guardados. Validar en Galaxy S23.
- **Estado:** Descartado. Se conserva la navegación original para mantener la inmersión y se prioriza mejorar su ergonomía táctil (UX-012). La [PR #5](https://github.com/pblangar/SilentHeritage/pull/5) se cerró sin integrar.

#### UX-011 — Consolidación opcional de controles flotantes
- **Idea:** evaluar qué botones flotantes añadidos por Extended pueden integrarse en el menú desplegable para mejorar limpieza visual. Separar navegación de herramientas táctiles; no ocultar controles imprescindibles durante trazado.
- **Prioridad/estado/release:** P2 · En pausa tras el descarte de UX-010 · Sin asignar.

#### UX-012 — Bottom Bar Touch V1
- **Objetivo:** ajustar los márgenes del reloj y de los botones inferiores en Android Extended y ampliar sus zonas táctiles donde la estación permita hacerlo.
- **Aceptación:** conservar la posición y los gráficos de la barra, mantener la prioridad del plóter y de los instrumentos, y validar la comodidad en Galaxy S23 horizontal. [Cálculo y checklist](mobile-bottom-bar-touch.md).

#### UX-013 — Bloqueo de arrastre de Chart Tools en Android
- **Problema:** la caja de herramientas puede quedarse con el cursor de desplazamiento y dejar de aceptar sus controles.
- **Causa reproducida:** la lógica anterior iniciaba el arrastre al observar el botón izquierdo pulsado sobre la cabecera, incluso si CLICK se había pulsado sobre otro control. También podía omitir un `LeftUp` seguido de otro `LeftDown` antes del siguiente fotograma y retener el arrastre anterior. La activación directa de controles internos seguía un recorrido separado.
- **Alcance:** iniciar el arrastre únicamente con un `LeftDown` virtual en la cabecera, seguir los movimientos de ese gesto y soltar con `LeftUp`, cancelación o cambio de panel. Usar cursor relativo y CLICK para todos los controles internos. Conservar CONN y el EXIT directo de PLOT COURSE.
- **Aceptación:** confirmar en Galaxy S23 que se puede arrastrar repetidamente, que pulsar fuera de la cabecera no arma el arrastre y que levantar ambos dedos, cambiar de panel o salir de la aplicación restaura el cursor. Verificar selección de herramienta, tinta y símbolo, zoom, cambios de panel, pellizco, desplazamiento del mapa y barra inferior.
- **Estado:** integrado mediante la [PR #9](https://github.com/pblangar/SilentHeritage/pull/9). La prueba específica de arrastre en S23 no está registrada. Pendiente de publicación.

#### UX-014 — Precisión táctil de la barra inferior
- **Problema:** los recortes de superficie y la obligación de soltar dentro del mismo botón o segmento obligan a repetir toques con el pulgar.
- **Alcance:** ampliar el área libre alrededor de los botones y mantener al soltar el control elegido al apoyar, dentro de un radio de 12 dp. En Chart, compartir la franja sobre mapa libre con los botones, cediendo el arrastre y el pellizco al mapa. Conservar sprites, posiciones, Crew Log, la barra en escritorio y las rutas del mapa y sus herramientas.
- **Estado:** integrado mediante la [PR #10](https://github.com/pblangar/SilentHeritage/pull/10) y validado por el propietario en Galaxy S23, incluida la ampliación táctil en Chart. Pendiente de publicación.
- **Aceptación:** probar los bordes y los tres segmentos de compresión, incluida la deriva hacia un vecino, los arrastres, el segundo dedo y la pérdida de foco. Verificar los gestos de estación y la comodidad en ambas orientaciones horizontales del Galaxy S23. [Geometría y checklist](mobile-bottom-bar-touch.md#precisión-táctil-ux-014).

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

#### VIS-008 — Bridge Atmosphere Pass (cielo, iluminación y atmósfera)
- **Objetivo de experiencia:** que salir al puente aporte atmósfera y una percepción clara de hora, meteorología y mar abierto, manteniendo el pixel art, la composición del puente, los indicadores y la identidad de Silent Hunter.
- **Diagnóstico y recursos (diciembre de 2026):** `ART/BRIDGE.PCX` es el marco/panel fijo, `ART/BRIDGE.SHP` representa la cubierta/proa; el exterior se renderiza en tiempo de ejecución. Los `DATA/ENV-XX.ENV` contienen los panoramas originales de cielo (1280 × 65), paletas y colores marítimos. Se han inspeccionado muestras ENV-01 a ENV-10 y elaborado una **comparativa artística estática** con ENV-02 (día), ENV-04 (cubierto) y ENV-06 (luz cálida). **No es una prueba en el motor ni demuestra el resultado real de cada ENV.** No añadir los archivos propietarios ni sus imágenes derivadas al repositorio público.
- **Código relevante:** `src/view/backdrop.cpp` dibuja panorama, sol, luna, estrellas y mar; `src/view/world_palette.cpp` aplica iluminación diurna/nocturna, tintes y niebla; `src/view/world_view.cpp` carga el cielo desde `.ENV`; `src/sim/sky.cpp` calcula sol, luna y niebla; `src/sim/weather.cpp` regula tiempo y estado de mar; `src/game/stations/bridge.cpp` compone la estación. Auditar puntos de integración y el orden del render antes de modificar.
- **Incremento A — iluminación y profundidad (primero):** prototipo reversible de coherencia cromática entre cielo, mar y cubierta; tratamiento sutil del horizonte/bruma y transiciones de amanecer, día, atardecer y noche. Priorizar parámetros y lógica del render con recursos originales sin sustituir el arte; no alterar la visibilidad efectiva del simulador. Implementar cada efecto de forma aislable y contrastar con modo original.
- **Incremento B — atmósfera dinámica (después y sujeto a validación de A):** estudiar desplazamiento de nubes muy suave, lluvia pixelada y efectos ambientales discretos. Comprobar antes cómo se representan los cuatro estados meteorológicos; no inventar lluvia/tormenta como estado simulado sin una decisión explícita de diseño. Mantener el trabajo de olas, espuma y dinámica del mar en VIS-001/VIS-002 para evitar duplicidades.
- **Restricciones:** preservar el tamaño lógico de píxel y paletas retro (sin suavizados/efectos modernos), geometría y ángulos de observación, referencias de sol/luna, horizonte, detección, visibilidad física, IA y física. Compatibilidad con Classic y partidas existentes. Recursos originales de Silent Hunter sujetos a derechos independientes: no distribuirlos en APK pública ni introducirlos en el fork sin autorización.
- **Criterios de aceptación del incremento A:** (1) comparativas reproducibles antes/después con misma fecha/hora/posición/rumbo, para cielo despejado, cubierto y luz cálida; (2) puestas de sol y noches legibles pero no artificialmente luminosas; (3) ausencia de discontinuidades de color, bandas o cambios bruscos en transiciones; (4) sin cambios de avistamiento o distancias de detección; (5) rendimiento aceptable en Galaxy S23; (6) posibilidad de desactivar las mejoras y recuperar el aspecto original; (7) build Android y pruebas de regresión de puente, periscopio y vistas exteriores.
- **Entrega y gobernanza:** preparar especificación técnica acotada tras inspección del render; implementar en rama de desarrollo con PR, checks GitHub Actions y APK para validación manual en S23. Release Control decidirá asignación de versión y merge después de aceptación. No modificar `main` durante el diseño.
- **Prioridad/estado/release:** P2 · Diseño preliminar; pendiente de validación técnica · Sin asignar.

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

### SIM-001 — Tráfico marítimo persistente en Carrera (investigación prioritaria)
- **Visión:** reemplazar la desaparición de los convoyes tras un contacto táctico por tráfico marítimo con identidad y continuidad propias, que avance aunque el jugador esté lejos; permitir detectar, atacar, perder, rastrear y volver a interceptar al **mismo** convoy sin eventos inventados para facilitar el juego.
- **Diagnóstico confirmado en `main` (30-12-2026):** `src/game/patrol_contacts.cpp` ya maneja `ContactGroup` con posiciones, rutas/waypoints, velocidades, fechas, generación estadística, materialización de barcos y avance estratégico. `ContactGroups::dematerialize` marca los grupos `kRoute` como `finished` y la actualización posterior los elimina; **no conserva ese convoy al abandonar la simulación táctica**. La velocidad estratégica de convoy se genera como 9–11 kt normal o 14–16 kt rápido; es distinta de las órdenes de motor tácticas. El juego **sí simula tráfico estratégico temporal**, por lo que no se debe describir como ausencia absoluta de tráfico.
- **SIM-001A (P1; primera entrega por evaluar):** mantener una identidad de grupo persistente al salir de la simulación táctica y continuar actualizando posición, rumbo, waypoints, velocidad y fecha. Al volver a aproximarse, reconstruir el **mismo** grupo con número de buques, clases, daños y hundimientos preservados, sin duplicar, resucitar ni regenerar arbitrariamente buques; respetar límites físicos y pérdidas de contacto. Comprobar qué datos del estado táctico deben persistirse (incluyendo escoltas, carga, combustible y daños cuando realmente existan en el motor).
- **SIM-001B (P1 de estudio; no incluir automáticamente en A):** tráfico operacional continuo entre origen, destino y corredores históricos plausibles según fecha y región, con salidas, llegadas, tamaños, velocidades, escoltas y frecuencias coherentes; simulación estratégica ligera lejos del jugador, física/IA tácticas existentes cuando se aproxima. No simular físicamente todos los mercantes del Pacífico al mismo tiempo, ni asumir inventarios portuarios históricos completos.
- **SIM-001C (P2 exploratorio):** consecuencias logísticas de las pérdidas (rutas, abastecimiento, reacción del mando, inteligencia y reportes históricos). Separar de persistencia básica; evitar economía global ficticia u operaciones históricas deterministas presentadas como hechos.
- **Requisitos transversales:** entidades y eventos con estado determinista/reproducible, límites de población y coste CPU en compresión temporal, transiciones sin teletransporte, contactos no conocidos ocultos al jugador, interacción con alertas SIM-005 y evasión SIM-003, compatibilidad/versión de guardados, política de migración de partidas antiguas y comparación con Classic. Preferir cambio opcional en Extended si la compatibilidad con reglas originales lo requiere.
- **Auditar antes de diseñar:** `src/game/patrol_contacts.cpp/.h`, serialización de Carrera, `ContactSpawner`, `ScenarioGenerator`, límites de simulación, llegada/retirada de grupos y cambios de zonas. Dimensionar esfuerzo e identificar si el alcance A admite una implementación reversible.
- **Aceptación mínima A:** atacar grupo, perder contacto táctico, permitir su desmaterialización, navegar y redetectar al mismo grupo con posición coherente, composición y daños persistidos; probar llegada a fin de ruta, muerte de líder, hundimiento total, guardar/cargar, múltiples convoyes y compresión temporal sin degradación significativa.
- **Prioridad/estado/release:** P1 · Investigación arquitectónica, sin implementación ni fecha de release. No depende de completar antes War Diary o progresión de puerto.

### Inteligencia enemiga — investigación y mejoras incrementales

**Diagnóstico inicial de `main` (2026-12-18):** `src/sim/ai_ship.h/.cpp` ya contienen 23 estados de IA naval: persecución, investigación, búsqueda, ataque, lanzamiento de cargas, reagrupación y evasión. Hay zigzag de convoyes, breakaway de mercantes y manejo de contactos. `src/sim/sonar.cpp` modela ecos activos/pasivos con mar, ruido y tripulación; `src/sim/aircraft.cpp` contiene patrulla y ataques. Existen `tests/sim_ai_test.cpp` y `tests/sim_air_test.cpp`. Son capacidades ya existentes, **no funcionalidades nuevas por implementar**.

#### SIM-002 — Búsqueda de escoltas basada en contacto e incertidumbre
- **Objetivo:** tácticas de investigación y búsqueda plausibles, sin acceso a la posición real de un submarino no detectado; búsqueda alrededor de datum y sus últimas estimaciones, condicionada por calidad/antigüedad del contacto.
- **Auditar:** modos `kHunt`, `kSearch`, `kInvestigate`, `kCircleSearch`, actualización de `ShipAiContact`, difusión entre unidades, uso de sonares y sectores ciegos.
- **Prueba:** escenarios repetibles con igual semilla y diferentes velocidades/profundidades/baffles; comparar tiempo de reacquisición, trayectorias y tasa de supervivencia con original.
- **Prioridad/estado/release:** P1 · Investigación, sin cambios implementados · Sin asignar.

#### SIM-003 — Evasión y protección de convoyes (prioridad Carrera)
- **Problema observado (29-12-2026):** tras impactar un torpedo y fallar otro en Convoy Encounter, el convoy invirtió aproximadamente su rumbo, algunos mercantes pequeños se dispersaron en direcciones distintas y los supervivientes escaparon a unos 15 kt; el escenario terminó por pérdida de contacto. La evasión inmediata se considera plausible, pero mantener indefinidamente máxima potencia después de desaparecer la amenaza no representa bien la recuperación de una navegación comercial.
- **Decisión de producto:** conservar Convoy Encounter como partida táctica rápida y su finalización por pérdida de contacto; **no** abrir por defecto una persecución ilimitada ni garantizar un segundo ataque. En Carrera, priorizar que el convoy, una vez pasada la emergencia, reduzca velocidad y retome una ruta operativa, con opción táctica realista de nueva interceptación. Preferir una mejora común de IA antes que bifurcar reglas por modo, tras verificar sus efectos.
- **Auditoría de código confirmada (rama `main`, 29-12-2026):**
  - `src/sim/ai_ship.cpp::ai_ship_think` (aprox. L548–604): ante nueva alerta, líder o mercante independiente ordena `max_power` y rumbo de escape respecto al contacto, con ángulo aleatorio; la expiración de `alert.timer` no restaura explícitamente su potencia inicial. Volver a `ai_ship_navigate_orders` cambia navegación/rumbo pero no garantiza recuperación de velocidad. **No equivale a afirmar que jamás desacelere:** daños y otros eventos pueden alterarla.
  - El código contempla `breakaway` de algunos miembros con presupuesto y probabilidad, lo que explica la dispersión observada; los miembros que siguen en formación copian velocidad y orientación del líder (`ship_update_motion`). `src/sim/ship_combat.cpp` limita potencia por daños.
  - El bloque de huida revisado coincide con `conning-tower/SilentHeritage`: comportamiento heredado, no introducido por la adaptación Android.
  - `src/game/scengen.cpp` genera Convoy Encounter seleccionando una ruta activa de zona, perturbando sus waypoints y escogiendo aleatoriamente un tramo y sentido. **No es una trayectoria puramente aleatoria**, pero no se ha verificado un puerto de destino explícito. Un 25 % de encuentros selecciona convoy rápido, con mercantes de velocidad máxima al menos 15 kt; la velocidad inicial se fija por el más lento.
  - `src/sim/sensors.cpp`: en encuentros configurados con `end_on_lost_contact`, 60 s de juego sin contacto pueden provocar `Contact with enemy broken`; no se evalúa una posible interceptación futura. Carrera no usa esa misma regla de fin de misión.
- **SIM-003A — Primer incremento propuesto (P1; sin implementar):** modelar velocidad de navegación/crucero separada de potencia de emergencia, con recuperación progresiva una vez terminada la amenaza, y retorno a ruta apropiada. La duración de alerta deberá depender de la situación, no de un temporizador inventado que garantice al jugador recuperar contacto. Conservar evasión, zigzag, escoltas y dispersión existentes. Considerar que un líder no puede arrastrar físicamente a toda la formación por encima de las capacidades de sus miembros.
- **SIM-003B — Fase posterior (por investigar):** reunir mercantes dispersos de manera plausible, gestión de rezagados y escoltas, rutas alternativas y puntos de reunión; no introducir de inicio sistema nuevo de puertos ni campaña estratégica.
- **Auditoría pendiente antes de implementar:** revisar `src/game/patrol_contacts.cpp` y persistencia/representación de contactos estratégicos de Carrera (materialización/desmaterialización, velocidad y waypoints), fuentes de la alerta y lógica de restauración, límites por clase de `SHIPS.DAT`, guardados y efectos en Classic. Validar históricamente respuestas japonesas en el Pacífico y distinguir hechos documentados de parámetros de diseño. No se han ejecutado pruebas de simulación para medir duración real a máxima potencia.
- **Pruebas y aceptación:** escenario determinista sin y con impacto, líder y miembros, mercantes dispersos, daños, escoltas, sucesivos avisos y fin de alerta; registrar velocidad ordenada/real y rumbo a lo largo del tiempo; comprobar recuperación sin teletransporte, oscilaciones ni reagrupamientos irreales. Comparar Carrera/Encounter, Classic/Extended, partidas guardadas, CI y S23. No empeorar la adquisición nocturna de SIM-008.
- **Prioridad/estado/release:** P1 · Auditoría técnica parcial; diseño y pruebas pendientes; **ningún cambio de código** · Sin asignar.

#### SIM-004 — Ataques antisubmarinos y abandono
- **Objetivo:** que lanzamiento de cargas, reataque, profundidades estimadas y desistimiento respondan al estado del contacto y las capacidades del escolta; evitar ataques mecánicos o precisión omnisciente.
- **Auditar:** `depth_charge_run`, `kAttackRun`, `kOpening`, `kReturn`, estimación de profundidad, munición y búsqueda tras pérdida de contacto, sin destruir el equilibrio.
- **Pruebas:** ataques con contacto firme, perdido o falso; limitación de munición, cambios de profundidad y distractores. Registrar y comparar métricas con base `main`.
- **Prioridad/estado/release:** P1 · Investigación y balance · Sin asignar.

#### SIM-005 — Avisos operacionales y respuesta naval/aérea a ataques en rutas
- **Objetivo:** después de avistamientos/ataques correctamente comunicados, permitir que el enemigo adapte la protección de una ruta y, cuando haya recursos y datos suficientes, ordene una búsqueda naval o aérea **en torno a la última posición conocida**, sin conocimiento omnisciente del submarino. Prioridad de producto: Carrera; preservar Convoy Encounter como misión rápida.
- **Capacidades existentes confirmadas (30-12-2026):** `src/game/patrol_contacts.cpp` marca `ContactGroup.engaged` cuando un buque registra contacto con el jugador; una vez por grupo incrementa `RouteState.alert`. El nivel disminuye en una unidad por día; al llegar a tres, los nuevos grupos generados en esa ruta pasan a `kPatrol` y cambia su intervalo de generación. **Esto es reacción estadística del corredor**, no despacho de una unidad concreta a una posición de ataque. `g.aircraft` depende de cobertura aérea de zona y se incorpora al grupo generado; `src/sim/air_sorties.cpp` permite reactivación de aeronaves asignadas, pero no se ha identificado una orden de respuesta a una alarma estratégica. `broadcast_contact` existe para información táctica entre unidades, no prueba por sí mismo coordinación operacional de bases.
- **SIM-005A (P1; auditoría y estabilización):** documentar disparadores de `engaged` (avistamiento vs. impacto, explosión o mensaje), radio disponible, contador por ruta, duración de alertas, efecto real sobre frecuencia/tipo de patrullas, condiciones de dificultad y año; verificar en pruebas que el jugador no recibe información oculta. Mantener el comportamiento estratégico existente mientras se audita su plausibilidad.
- **SIM-005B (P1 de diseño; implementación posterior a una base de persistencia):** evento de informe enemigo con hora, posición estimada, incertidumbre, fuente, amenaza y fiabilidad; transmisión condicionada por capacidad de radio, supervivencia de emisor, alcance/infraestructura y retraso realista. Una base o mando operacional puede asignar unidades **existentes y disponibles** (cazasubmarinos, escoltas/kaibōkan o destructores cuando proceda; aviones cuando haya aeródromo, combustible, meteorología, luz y autonomía), con tiempo de alistamiento, tránsito y búsqueda. Informes envejecidos incrementan incertidumbre: nunca dirigir refuerzos a posición exacta actual sin detección nueva.
- **SIM-005C (P2 posterior):** órdenes más amplias de escolta, desvíos de ruta, reasignación sostenida de patrullas e impacto en el tráfico persistente SIM-001. No modelar automáticamente cada reacción como un contraataque; el mando puede no disponer de efectivos o decidir no intervenir.
- **Doctrina y realismo:** parametrizar según 1941–1945, ubicación, capacidades reales de unidades japonesas, recursos y entrenamiento; no igualar 'mayor vigilancia' a 'mayor precisión'. Un ataque sin mensaje recibido no debe activar por sí solo respuesta operacional informada, aunque otros medios puedan detectar actividad independientemente.
- **Pruebas/aceptación:** ataque sin detección, avistamiento sin ataque, impacto comunicado, transmisor hundido, radio fallida, base fuera de alcance, medio ocupado, noche/niebla, respuesta retardada y pérdida/recuperación del contacto. Verificar que no aparecen refuerzos instantáneos, que navegan/vuelan el trayecto, buscan en zona incierta y abandonan por autonomía/órdenes; comparar semillas y medir dificultad, CPU, Classic, Extended y guardados.
- **Dependencias:** integrar con SIM-001 (identidad, ubicación y disponibilidad persistentes), SIM-002 (búsqueda por datum), SIM-003 (convoy que escapa/reagrupa) y SIM-007 (evidencia documental histórica). No alterar sensores o spawn de unidades sin fase específica.
- **Prioridad/estado/release:** P1 · Auditoría parcial de sistema de alerta actual y diseño pendiente de refuerzos; sin implementación ni release.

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

#### SIM-008 — Adquisición inicial de contacto en encuentros nocturnos
- **Causa reproducida:** la colocación leía el 100 % de luz inicial del entorno de sensores aunque el cielo ya había calculado la iluminación nocturna. Con la semilla 4321, el convoy quedó fuera del alcance efectivo y la misión terminó al superar el minuto sin contacto.
- **Corrección:** sincronizar la iluminación ya calculada justo antes de colocar el submarino. Conservar las tiradas de niebla, el cálculo de alcance y el temporizador.
- **Aceptación:** adquirir contacto en un Convoy Encounter nocturno de diciembre de 1941 sin radar. Contrastar día, radar, niebla, cielo cubierto y Warship Encounter con la misma semilla. Confirmar que perder contacto durante la misión sigue provocando el final y validar la APK en Galaxy S23.

**Regla de desarrollo IA:** no incorporar ML/LLM como controlador operativo; empezar por instrumentar trazas de estados, registrar semilla y escenarios de referencia, hacer una modificación acotada por vez y comparar dificultad, coherencia, rendimiento, guardado/carga y regresión en Classic. Cualquier nueva regla, Extended-only y controlada por configuración, evitando introducir nuevos campos en `ROSTER<n>.SAV` sin plan de compatibilidad.

### Plataforma, QA y publicación

#### AND-001 — Persistencia y reanudación Android
- Verificar guardado/carga después de suspensión, cierre, actualización de APK y falta de recursos; proteger partidas antes de instalar builds con firma diferente.

#### AND-002 — Resoluciones y legibilidad
- Pruebas en S23 y posteriormente otras relaciones de aspecto/tabletas; textos y objetivos táctiles legibles sin quitar inmersión.

#### AND-003 — Rendimiento y batería
- Medir consumo y frames en mar, estaciones y compresión temporal; evitar renderizado caro que no sea necesario cuando se está en una estación estática.

#### AND-004 — Firma persistente y versionado Android
- Reservar una secuencia común de versionCode para APK dev, RC y estables autorizadas.
- Mantener la CI de PR sin acceso al keystore. Firmar desde main protegido, con aprobación del propietario y verificación del certificado.
- **Estado:** integrado mediante la [PR #13](https://github.com/pblangar/SilentHeritage/pull/13). El propietario confirmó que la actualización a [1.0.0-dev.45](https://github.com/pblangar/SilentHeritage/actions/runs/52390842159) en Galaxy S23 conservó las partidas sin desinstalar. Queda por comprobar la actualización a la estable.

#### QA-001 — Regresión y aceptación
- Checklist mínima por release: Chart Tools, Plot Course, multitouch, ratón, controles de navegación, puente, periscopio, guardado/carga, carrera y Classic.
- Conservar SHA, run de GitHub Actions, APK, pruebas automatizadas y resultado de instalación en S23.

#### PUB-001 — Distribución
- El código del motor es MIT, pero los recursos de Silent Hunter tienen derechos independientes.
- Antes de publicar en Google Play, separar motor/recursos, verificar licencias y atribuciones, dependencias, obligaciones de la plataforma, firma y política de distribución.

## 4. Dependencias y orden sugerido de exploración (no releases)

1. **Conservar la base táctil integrada** con las regresiones de UX-001 a UX-005.
2. **Bottom Bar Touch V1** (UX-012) sustituye a Navigation Panel V1 (UX-010) como siguiente hito. UX-011 queda en pausa.
3. **Prototipo visual comparativo del mar**: VIS-001 + investigar VIS-003; luego VIS-002/VIS-004 si aportan valor.
4. **Progresión de carrera de bajo riesgo**: CAR-001 (historial) → CAR-002/CAR-003 (desafíos y colección) → CAR-005 (alto mando).
5. **Tráfico de Carrera y respuesta naval** (investigación prioritaria, independiente del calendario de versiones): SIM-001A persistencia básica → SIM-003A recuperación de ruta/velocidad (puede estudiarse en paralelo) → SIM-005A auditoría de alertas → SIM-005B respuesta operacional cuando existan datos y medios persistentes. Ampliar SIM-001B/C y SIM-005C por fases, no de golpe.
6. **Progresión profunda**: CAR-006/CAR-007 (tripulación), CAR-008/CAR-009 (operaciones/guerra), sin bloquear SIM-001.
7. **Periscopio**: VIS-005 se puede estudiar en paralelo con la línea visual, con pruebas geométricas específicas.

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
| 2026-12-29 | SIM-003 (antes P2, ahora P1): conservar la huida/dispersión inicial; investigar y corregir recuperación de velocidad de crucero y ruta tras la emergencia, especialmente en Carrera. Mantener Convoy Encounter como experiencia rápida y su fin por pérdida de contacto; no garantizar nuevas interceptaciones. Auditoría de código parcial, sin implementación ni release asignada. |
| 2026-12-30 | SIM-001 pasa de P3 a P1 de investigación: tráfico real persistente en Carrera y posibilidad de reencontrar al mismo convoy tras perder contacto, con estado/destino/ruta conservados. Implementación progresiva A (identidad y estado) → B (orígenes, destinos y tráfico) → C (consecuencias logísticas); no simular toda la flota del Pacífico en física completa. |
| 2026-12-30 | SIM-005 pasa de P2 a P1 de investigación: mantener alertas existentes de ruta y estudiar avisos operacionales con informes de posición/tiempo/incertidumbre; respuestas opcionales con buques y aviones realmente disponibles y tránsito real, nunca refuerzos instantáneos omniscientes. Requiere auditoría histórica de la ASW japonesa y soporte estratégico persistente. |

| 2026-12-21 | Descartar UX-010 y cerrar la PR #5 sin integrar. Mejorar la barra inferior original (UX-012) para conservar la inmersión. Mantener la rama como referencia. |

## 6. Registro de builds y versiones

| Versión o build | Rama o commit | Alcance | Evidencia | Estado |
|---|---|---|---|---|
| V0.1a.3 experimental | `main` / `58dd7c8` | UX-001 a UX-005 | [APK Android de main](https://github.com/pblangar/SilentHeritage/actions/runs/50481111224) y [PR #2](https://github.com/pblangar/SilentHeritage/pull/2) | Cambios integrados tras validación en S23. |
| v0.9.0 | Base táctil de `main` | UX-001 a UX-005 | [Changelog](../CHANGELOG.md#mobile-090) | Base documentada. Tag y publicación pendientes de autorización. |
| v1.0.0-rc.1 | Commit definitivo aprobado de `main`, por determinar | Alcance de v1.0.0 | [Procedimiento](../RELEASING.md#approval-and-release-procedure) | Pendiente de autorización, compilación firmada y aceptación en S23. |
| v1.0.0 | Commit de la candidata aceptada, por determinar | Primera estable | [Notas](../CHANGELOG.md#mobile-100) | Hitos funcionales aceptados. Pendientes RC firmada, actualización a estable y autorización de publicación. |
| v1.1.0 y siguientes | Por determinar | Mejora visual y funcional | [Roadmap](../ROADMAP.md) | Plan provisional. |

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

## 9. Conversión a producto independiente (post-1.0)

**Actualización estratégica (31-12-2026):** [Visión de producto](product-vision.md) y [roadmap](../ROADMAP.md#post-10-independent-mobile-product-proposed-programme). Alcance posterior a la estable: no modifica los estados, prioridades ni asignaciones anteriores, ni el plan de release de la [PR #14](https://github.com/pblangar/SilentHeritage/pull/14). La sección 4 conserva el orden de exploración anterior para el legado; para el producto autónomo manda la secuencia siguiente. Los nuevos IDs amplían las categorías existentes, sin duplicar PUB-001.

### Vista general complementaria

| ID | Área | Mejora / resultado esperado | Prio. | Estado | Release |
|---|---|---|---|---|---|
| PUB-001 | PUB | Derechos y separación legal (requisito transversal existente; criterios ampliados aquí) | P1 antes de publicar | Pendiente | Sin asignar |
| PUB-002 | PUB | Inventario de dependencias originales, EXE y procedencia | P1 | Por investigar | Sin asignar |
| PUB-003 | PUB | Límite motor/contenido y PoC autónoma en Android | P1 | Por investigar | Sin asignar |
| PUB-004 | PUB | Identidad, nombre e icono diferenciados | P1 | Idea / candidatos | Sin asignar |
| VIS-012 | VIS | Dirección artística y prototipo de estación interior 2D original | P1 | Por investigar | Sin asignar |
| VIS-013 | VIS | Pipeline reproducible de sprites y conversión de assets originales | P1 | Por investigar | Sin asignar |
| PUB-005 | PUB | Corte vertical y conversión incremental del contenido / bucle jugable independiente | P1 | Idea / condicionado a G1-G2 | Sin asignar |
| PUB-006 | PUB | Validación comercial, edición independiente y puerta de distribución | P1 antes de publicar | Pendiente | Sin asignar |

Las prioridades son orientativas y se aplican tras G0; los bloqueantes efectivos de la release actual siguen primero. No se asigna ninguna tarea a Codex ni se inicia implementación con esta documentación.

### Fichas y criterios de aceptación

#### PUB-001 — Distribución (ampliación de criterios existentes)
- Mantener sus condiciones actuales. Diferenciar licencias del código, dependencias, recursos originales y material/datos extraídos o reconstruidos. La MIT no sanea derechos ajenos.
- **Aceptación previa a comercializar:** inventario y procedencia resueltos; avisos/atribuciones y licencias compatibles; revisión especializada de propiedad intelectual, marcas y requisitos de tienda; inspección de la APK limpia. Sin recursos del SH, fixtures derivados, música protegida ni datos de origen incierto incluidos. La compatibilidad legítima con instalación aportada por el jugador pertenece al legado.
- **Dependencias:** PUB-002/003/006. El derecho a comercializar no se da por confirmado con esta PR.

#### PUB-002 — Inventario de dependencias originales, EXE y procedencia
- **Alcance:** auditar arranque, loaders, tablas/constantes, EXE, formatos, assets y packaging; rutas iniciales `src/app/main.cpp`, `src/assets/game_exe.cpp`, `src/assets/dat_tables.cpp`, `tests/synthetic/`, `android/build_apk.sh`, `android/mobile_release.py`. Registrar también dependencias de terceros, código y avisos de licencia.
- **Aceptación:** matriz trazable fichero/familia → consumidor → requisito (arranque, misión u opcional) → origen y licencia → alternativa independiente → impacto/esfuerzo → estado. Distinguir fixtures de test de contenido comercial. Identificar bloqueantes e incertidumbre; no publicar datos extraídos como documentación. 
- **Salida:** estrategia y prueba acotada para PUB-003, estimación basada en cobertura real. 

#### PUB-003 — Límite motor/contenido y PoC autónoma en Android
- **Alcance:** estudiar proveedores/modos separados sobre un único motor; comprobar qué mecanismos de `tests/synthetic/` son aprovechables sin incorporar datos derivados. Diseñar nuevas tablas, valores y recursos de prueba de procedencia propia. No reescribir todo ni modificar la edición legado.
- **Aceptación:** APK de desarrollo instalada de cero sin SH.EXE, ISO, DATA, instalación anterior ni fallback; ejecutar misión mínima original con control/navegación, contacto básico, resultado y guardado/carga. Evidencia CI y S23; inspección de dependencias/recursos; regresión del modo legado. No se considera build comercial. Si no es viable, documentar bloqueantes y alternativas antes de aumentar alcance.
- **Dependencia:** PUB-002. Se autorizará por separado cualquier cambio de código, identificador Android o packaging.

#### PUB-004 — Identidad diferenciada
- Candidatos sin decisión final: **Unrestricted** y **Eighty Feet Below**. Investigar referencias a órdenes navales, códigos, lemas y manuales originales, sin apropiarse de material protegido.
- **Aceptación:** comparación de significado, disponibilidad/colisiones en marcas, tiendas y dominios; propuesta de nombre, icono, logotipo, paleta/tipografía y descripción coherentes con VIS-012. Decisión expresa del propietario y revisión de derechos antes de adoptar. No renombrar repo, app legado ni publicar ahora.

#### VIS-012 — Dirección artística y estación interior original
- **Alcance:** muestra original, 2D inmersiva, retro-realista, perspectiva de operador e instrumentos legibles. Contrastar render offline, ilustración técnica y estética analógica estilizada; diseñar composición y zonas táctiles propias, capas e iluminación normal/roja. No copiar ni retocar pantallas originales para el producto autónomo.
- **Aceptación:** propietario aprueba estilo/muestra con GUI diferenciada, legibilidad panorámica y táctil, representación históricamente plausible, funcionamiento de mandos y coste repetible; pruebas S23 en futura iteración. Registrar fuentes independientes y procedencia.
- **Relación:** VIS-007 sigue aplazada para legado; no es una reapertura. UX-009, VIS-005 y VIS-011 pueden aportar a la nueva dirección sin duplicar tareas.

#### VIS-013 — Pipeline reproducible de producción de recursos
- **Alcance:** estudiar formatos y render existentes; elegir entre IA de imagen/edición 2D y Blender offline automatizado por scripts; probar primero un mercante multiángulo y conversión/exportación de capas de VIS-012. No adoptar 3D runtime ni exigir que el propietario aprenda Blender.
- **Aceptación:** muestra original o con permiso comercial comprobado, proporciones/estilo coherentes en las vistas que realmente exige el motor, tamaños, registro, paletas/transparencia/offsets correctos, render verificable en S23; fuentes editables, instrucciones reproducibles, métricas de horas por activo y controles de procedencia. Estimar coste del conjunto antes de escalar. Audio bajo los mismos criterios de originalidad y derechos (AUD-001 solo como referencia de atmósfera, no musical reproducible).
- **Relación:** PUB-002, PUB-003 y VIS-012; VIS-001/006/008/009/011 se seleccionarán si son útiles en ambos productos.

#### PUB-005 — Corte vertical y conversión incremental
- **Alcance:** tras evidencia de independencia, convertir por familias y por bucle jugable, no por sustitución masiva de archivos; un submarino, zona acotada, pequeño conjunto de contactos, carta, control interior, periscopio, misión original con principio/fin y persistencia. Extras según necesidad real.
- **Aceptación:** la misión original se juega de principio a fin en S23 sin archivos propietarios, con interacción retro 2D y contenido trazable; pruebas de detección/control/resultado/guardado, regresión del legado. Estimar coste residual para una patrulla rejugable, onboarding y QA; no exigir toda la campaña histórica.
- **Dependencias:** PUB-003, VIS-012/013; elegir mejoras compartidas UX-009, SIM-001/002/003/005, VIS-005, AND-001/002/003, QA-001 según impacto y esfuerzo. No dar por implementadas ni hacerlas todas bloqueantes. CAR-006/007 y gran persistencia pueden pasar a fases posteriores.

#### PUB-006 — Validación comercial y preparación de la edición independiente
- **Alcance:** una vez demostrada la muestra, validar interés del nicho, alcance mínimo y modelo premium offline como hipótesis; decidir si continuar, acotar o parar. Establecer separación de package ID, saves, firma/versionado y canal sin alterar el legado; verificar requisitos vigentes de tienda antes de publicar. Android primero, iOS condicionado.
- **Aceptación:** decisión explícita basada en feedback, costes, tiempo y riesgo, no estimaciones de ventas como hechos. Si se autoriza distribución, pack de derechos/procedencia completo (PUB-001), QA y firmas, instalación limpia, disponibilidad de marca y aprobación de publicación. La futura serie de versiones no invadirá los tags `v*` del Mobile actual; no se cambia aún RELEASING.md.

### Orden de trabajo y clasificación

1. **G0:** cerrar 1.0; ningún ID nuevo es requisito de esa release.
2. **G1:** PUB-002 → PUB-003, reducir riesgo crítico de dependencia y estimar conversión. PUB-001 transversal.
3. **G2:** PUB-004 y VIS-012/013, muestras pequeñas que pueden solaparse con G1, sin abrir varios trabajos de implementación simultáneos.
4. **G3/G4:** PUB-005, contenido y mejoras comunes seleccionadas; después PUB-006 para validar mercado/coste. G5 solo si se resuelven derechos y QA.

Etiquetar futuros trabajos, en la propia ficha o PR, **legado** (compatibilidad y mantenimiento de SH), **compartido** (p. ej. UX-009, SIM-001/003/005, AND-001, QA-001; revisar alcance de cada uno) o **independiente** (PUB-002 a PUB-006, VIS-012/013). No duplicar IDs ni repriorizar en bloque. VIS-007 se mantiene aplazado, UX-010 descartado y UX-011 en pausa. Priorizar reutilización de mejoras de simulación, controles y persistencia frente a retoques de assets propietarios de poco retorno. No crear GitHub Issues espejo.

### Decisiones de producto registradas (31-12-2026)

- Cerrar estable personal primero, después conversión progresiva mientras se añaden mejoras reutilizables; no esperar a retocar todo el legado para empezar a independizarlo.
- Mantener inicialmente repo/motor común y dos identidades de producto; el nombre final, icono, paquete, repositorio futuro y convención standalone están pendientes. Candidatos: Unrestricted y Eighty Feet Below.
- Simulación naval seria para móvil, tácticamente profunda; 2D retro-realista con foco en interior/estaciones, sin cámara externa omnisciente y sin 3D runtime. Gráficos originales, automatización offline y aprobación de prototipos antes de escalar.
- Un proyecto viable a tiempo parcial (2–3 h/semana), sin plazos o previsiones de ingresos vinculantes. ChatGPT/GitHub para especificar/revisar, Codex para ejecución acotada, Actions para tests/build y propietario para aceptación/autorización. La prueba técnica, la evidencia de producción artística y la autorización comercial son puertas distintas.
