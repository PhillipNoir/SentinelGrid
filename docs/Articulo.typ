
#let oscuro = rgb("#220c9e")
#let acento = rgb("#e920d8")
#let fondo-caja = luma(248)


#set page(paper: "a4", margin: 1.8cm)
#set text(font: "Libertinus Serif", lang: "es", size: 11pt)


#set heading(numbering: "1.")
#show heading: it => [
  #set text(font: "Linux Biolinum", fill: oscuro, weight: "bold") 
  #it 
  #v(2pt, weak: true) 
  #line(length: 100%, stroke: 1.5pt + acento) 
  #v(0.5em, weak: true) 
]


#show raw.where(block: true): it => block(
  fill: fondo-caja,
  width: 100%,
  inset: 12pt,
  radius: 6pt, // Bordes redondeados modernos
  stroke: 0.5pt + luma(200),
  it
)


#align(center)[
  #block(fill: oscuro, width: 100%, inset: 25pt, radius: 8pt)[
    #text(size: 28pt, weight: "bold", fill: white)[El Espejismo de la Máquina "Inteligente": Por qué las Matemáticas Vencen a la Intuición en el Vuelo de Drones] \
    #v(3mm)
    #text(size: 16pt, fill: rgb("E5E5E5"))[Un experimento de simulación en una cuadrícula revela una dura lección de ingeniería: a veces, enseñar a una máquina a "pensar" en tiempo real es el peor error que podemos cometer.]
  ]
  #v(8mm)
  #text(size: 12pt)[
    *Sergio Felipe Gonzalez Cruz* \
    *Fernando Antonio Sosa Menchaca*\
    Universidad Autónoma Metropolitana (UAM) \
    #v(2mm)
    #text(fill: luma(100))[6 de julio de 2026]
  ]
  #v(10mm)
]


= Introducción

La noche cae sobre el campus universitario. Entre los edificios de concreto y los jardines en penumbra, el silencio es casi absoluto. De pronto, un leve zumbido eléctrico rompe la quietud. Cuatro siluetas, marcadas únicamente por el parpadeo rítmico de sus luces de navegación, se elevan hacia el cielo nocturno. Son drones de vigilancia autónoma, los nuevos guardianes de este ecosistema de asfalto y cristal. Su misión es implacable: patrullar una cuadrícula invisible, rastrear cualquier anomalía térmica o de movimiento y neutralizar el incidente antes de que se desvanezca en la oscuridad.

Al observar a estos centinelas de silicio deslizarse por el aire, es casi imposible no proyectar en ellos una mente cazadora. Como humanos, nuestra intuición biológica nos dicta que para ser eficientes, estas máquinas deben ser profundamente "inteligentes". Queremos que observen su entorno, que tomen decisiones instintivas en fracciones de segundo y que adapten su ruta de la misma forma en que un halcón rastrea a su presa. A este enfoque, en los laboratorios de ciencias de la computación, lo llamamos heurística: dotar a la máquina de la capacidad de evaluar y elegir su siguiente mejor paso en tiempo real.

Pero el ecosistema de los microprocesadores y la memoria RAM no responde a las leyes de la selva.

Cuando llevamos este escenario de vigilancia a un motor de simulación de alto rendimiento (midiendo no solo la cobertura del terreno, sino el drenaje de las baterías y los microsegundos que tarda un procesador en "pensar") descubrimos una verdad incómoda. Intentar que un dron piense y cace de forma autónoma es, en realidad, la receta perfecta para el fracaso algorítmico.

Este es el relato de un experimento que desafía nuestra fascinación actual por la inteligencia artificial en tiempo real. Es la historia de cómo, al despojar a las máquinas de su "astucia" simulada y someterlas a las frías, rígidas y precalculadas leyes de la matemática pura, no solo logramos hacerlas computacionalmente más rápidas, sino que las convertimos en rastreadores infalibles. Bienvenidos al espejismo de la máquina pensante.


= El Combate de las Tres Estrategias

Para descubrir la verdadera naturaleza de la eficiencia computacional, convertimos nuestro campus de 4x4 en un coliseo virtual. Allí, soltamos a nuestra flota de drones bajo tres directrices de comportamiento fundamentalmente distintas. El objetivo era medir no solo qué estrategia cubría más terreno o detectaba más incidentes, sino cuál de ellas era más gentil con el cerebro electrónico que las controlaba.

Lo que descubrimos fue una lección de humildad para cualquier programador.

== El Centinela Ciego (El Caminante Aleatorio)

Toda investigación científica necesita un grupo de control, una línea base para medir el éxito o el fracaso. En nuestro caso, fue la estrategia aleatoria. Bajo esta directriz, los drones no tienen memoria ni propósito; en cada iteración, simplemente tiran unos dados digitales y eligen una dirección al azar.

Como era de esperarse, el centinela ciego es un desastre para la seguridad. Al moverse sin rumbo, los drones a menudo rebotan sobre sus propios pasos, dejando vastas áreas del campus sin vigilancia. Sin embargo, este caos nos sirvió para establecer una métrica vital: el tiempo de ejecución base. Moverse al azar requiere muy poco esfuerzo computacional, marcando el estándar de velocidad que las otras estrategias debían intentar superar.

== El Novato Ansioso (El Patrullaje Voraz)

Aquí es donde inyectamos lo que intuitivamente consideraríamos "inteligencia". Inspirada en algoritmos clásicos de expansión de redes (como Kruskal o Prim), la estrategia Voraz dota al dron de un instinto básico de exploración. En cada paso de la simulación, el dron evalúa su entorno inmediato y toma una decisión lógica: "De todas las casillas que me rodean, me moveré a la que nadie haya visitado todavía".

En papel, suena como el sistema de patrullaje definitivo: dinámico, adaptable y en constante búsqueda de lo desconocido. Pero en la práctica, la estrategia Voraz fue víctima de su propia miopía, sufriendo dos colapsos catastróficos.

El primero fue espacial, un fenómeno conocido en matemáticas como un mínimo local. Al iniciar la simulación, los drones se dispersaron agresivamente buscando territorio inexplorado, pero rápidamente se arrinconaron en los bordes y esquinas de la cuadrícula. Al estar rodeados únicamente de sectores que ya habían sido visitados, su elegante lógica colapsó. Sin una visión a largo plazo, los drones comenzaron a deambular torpemente por los perímetros, permitiendo que los incidentes en el centro del campus desaparecieran sin ser detectados.

El segundo colapso fue de hardware. Dotar a una máquina de "libre albedrío" tiene un costo inmenso en el silicio. En cada fracción de segundo, el procesador debía detenerse, leer la memoria del mapa, evaluar condicionales lógicas para múltiples vecinos y tomar una decisión. En la arquitectura de computadoras, esto destruye un proceso vital llamado predicción de saltos (branch prediction), bombardeando la memoria caché y disparando el tiempo de ejecución de la simulación. La máquina estaba "sudando" para pensar, y ese esfuerzo la volvía ineficiente y lenta.

== El Engranaje Perfecto (El Patrullaje Ciclico)

Si la estrategia Voraz representa la intuición, la estrategia Cíclica representa la fría e inexorable perfección de las matemáticas.Para esta estrategia, nos inspiramos en el infame Problema del Agente Viajero (TSP, por sus siglas en inglés). En lugar de pedirle a los drones que piensen hacia dónde ir, calculamos de antemano un circuito cerrado y perfecto (un ciclo Hamiltoniano) que recorre todos y cada uno de los sectores del campus sin superponerse. Le extirpamos al dron toda capacidad de decisión y simplemente le inyectamos esta ruta en su memoria.Los resultados fueron aplastantes. La estrategia Cíclica aniquiló a sus competidoras.A nivel espacial, los drones se movían de forma sincronizada, barriendo el campus como la luz de un faro o la aguja de un radar. La cobertura del terreno se mantuvo en un impecable 100%, garantizando que ningún incidente lograra sobrevivir en el mapa el tiempo suficiente para desvanecerse.Pero el verdadero triunfo ocurrió a nivel microscópico, dentro del procesador. Como el dron no tenía que observar su entorno ni tomar decisiones, el tiempo de ejecución se desplomó. La computadora no tenía que evaluar condicionales lógicas; simplemente accedía a un arreglo de memoria estática para saber cuál era el siguiente paso precalculado. En ciencias de la computación, a esto se le llama una operación de tiempo constante u $O(1)$. Es el límite absoluto de la velocidad.Al despojar a la máquina de la necesidad de "pensar" y obligarla a seguir una ley matemática estricta, creamos el sistema de vigilancia perfecto.

== El Rescate (El Dijkstra Matemático)

Detectar la anomalía en la oscuridad del campus es solo la primera fase de la misión; la verdadera prueba de fuego es la intercepción. En el instante en que el barrido del radar de la estrategia Cíclica ilumina un incidente, el reloj comienza a correr. El sistema cuenta con apenas diez iteraciones (diez "latidos" de la simulación) para que un dron aterrice sobre la amenaza antes de que esta se desvanezca.¿Cómo decide el enjambre quién debe acudir al rescate y qué camino debe tomar?Si le hiciéramos esta pregunta a un software de navegación convencional (como el GPS de tu teléfono), su instinto sería invocar al legendario algoritmo de Dijkstra, o a su primo más veloz, el algoritmo $A^*$. Estas herramientas son maravillas de la ciencia de la computación diseñadas para resolver laberintos. Funcionan expandiendo una red de posibilidades desde el punto de origen, evaluando cada intersección, calculando el "peso" de cada calle y esquivando obstáculos hasta encontrar la salida más corta.Pero invocar a Dijkstra en medio de una emergencia tiene un precio. Requiere despertar estructuras de memoria complejas (colas de prioridad), almacenar variables temporales y hacer que el procesador evalue múltiples caminos que no llevan a ningún lado. Es un proceso pesado que, en la jerga técnica, posee una complejidad de $O((V+E) log V)$.Aquí es donde la verdadera ingeniería se separa de la simple programación: el contexto lo es todo.Si observamos nuestro campus desde el cielo, descubrimos un secreto crucial. No hay laberintos. No hay muros invisibles ni callejones sin salida. Es una cuadrícula abierta y matemáticamente pura, donde avanzar en línea recta cuesta exactamente 1.0 unidad de energía y moverse en diagonal cuesta 1.5.Usar un algoritmo de búsqueda de grafos en un espacio sin obstáculos es como encender un radar militar para cruzar el pasillo de tu casa. Es un desperdicio colosal de silicio.Para nuestro sistema, amputamos el algoritmo de Dijkstra y lo reemplazamos por un francotirador matemático: la Distancia Octil.En lugar de que la computadora simule mentalmente los caminos del mapa, utilizamos una fórmula geométrica cerrada. Tomamos las coordenadas del dron, las coordenadas de la emergencia, restamos sus posiciones en los ejes X e Y, y aplicamos una multiplicación básica. En literalmente tres o cuatro ciclos de reloj de la CPU (un parpadeo imperceptible) el sistema sabe exactamente qué dron está más cerca y el costo exacto de la ruta.No hay búsquedas. No hay colas de memoria. La complejidad algorítmica se desploma al límite absoluto del universo computacional: el Tiempo Constante u $O(1)$.Al reemplazar un algoritmo de búsqueda exhaustiva por pura aritmética a bajo nivel, logramos que los drones no "busquen" su destino; simplemente saben a dónde ir con una precisión matemática letal, ahorrando batería y tiempo de procesamiento justo cuando la emergencia exige la máxima velocidad.

= Resultados: Anatomía de una Simulación

Tras someter a las tres estrategias a decenas de ciclos de vida y muerte en nuestra cuadrícula, extrajimos la telemetría. Al graficar los resultados, la primera impresión visual puede resultar desconcertante para un ojo no entrenado; algunas gráficas parecen colapsar en líneas planas. Sin embargo, en la ciencia de datos a bajo nivel, la falta de varianza no es un error: es la firma inconfundible de la perfección matemática.
#figure(image("../scripts/performance_metrics.png"), caption: [Análisis estadístico de 30 iteraciones por estrategia. Obsérvese el colapso de la varianza en la cobertura cíclica.])

Si observamos detenidamente el cuadrante inferior izquierdo (Porcentaje de Cobertura Espacial), el gráfico de violín de la estrategia Cíclica no tiene la típica forma abombada de una distribución estadística. Es una línea plana aplastada contra el techo del 100%. Esto significa que, sin importar las condiciones iniciales, la ruta precalculada jamás falló en vigilar cada centímetro del mapa. Es un absoluto determinista.

En contraste, veamos el cuadrante de Tiempo de Ejecución (inferior derecho). La estrategia Voraz (Greedy) no solo es la más lenta, sino que presenta múltiples puntos negros aislados por encima de su caja principal. En estadística, se llaman valores atípicos (outliers). En ingeniería, representan los momentos exactos en los que el sistema operativo se ahogó intentando calcular la heurística, sufriendo cuellos de botella en la memoria caché o interrupciones en la CPU. Es la prueba gráfica de que poner a la máquina a "pensar" genera un estrés impredecible.

Finalmente, el veredicto definitivo se encuentra en la gráfica superior derecha: la cantidad de incidentes detectados. Mientras que el dron aleatorio dependía de la suerte y el dron voraz se saboteaba a sí mismo en los rincones, el implacable barrido del dron cíclico interceptó la abrumadora mayoría de las amenazas.

Nuestro simulador nos devuelve al inicio del problema en el mundo real: ¿cómo debemos programar la flota de vigilancia de nuestro campus universitario?

La respuesta es clara. Recomiendo desplegar un sistema híbrido que rechace la inteligencia artificial innecesaria. Para el patrullaje general, los drones deben ejecutar un circuito precalculado basado en el Problema del Agente Viajero (TSP), garantizando un barrido ininterrumpido con cero esfuerzo de procesamiento lógico. Cuando el incidente sea detectado, el sistema no debe buscar caminos en un laberinto inexistente; debe usar el cálculo matemático de la Distancia Octil para despachar al dron más cercano en tiempo récord.

La computación no es un catálogo de recetas místicas, ni consiste en implementar el algoritmo más complejo de moda. Se trata de entender profundamente cuándo aplica cada herramienta, de conocer la topografía del problema y de respetar los límites físicos de los microprocesadores.

Esa capacidad para distinguir entre el espejismo de la heurística y la contundencia de las matemáticas es, al final del día, lo que separa a un simple programador de un verdadero ingeniero.

= Conclusion

Mientras los primeros rayos del sol iluminan el campus universitario, nuestra simulación llega a su fin. Las baterías virtuales se han agotado, los motores de los drones se detienen y el silencio regresa. Pero los terabytes de datos que dejan atrás cuentan una historia invaluable.

Vivimos en una era fascinada por la inteligencia artificial, el aprendizaje automático y los sistemas dinámicos. La tendencia en la industria suele ser dotar a cada pieza de software con la capacidad de "pensar", reaccionar e improvisar. Sin embargo, este experimento en nuestra cuadrícula de 4x4 nos recuerda una de las leyes más inquebrantables de la física y la ingeniería: la complejidad no siempre es sinónimo de eficiencia.

El dron que intentó ser astuto evaluando su entorno terminó perdido en los rincones, ahogando a su propio procesador en un mar de cálculos innecesarios. En cambio, el dron que simplemente obedeció un ciclo matemático perfecto (TSP) y que acudió a las emergencias guiado por geometría pura (Distancia Octil), logró la perfección operativa sin gastar un solo ciclo de reloj en dudar.

La lección que nos deja este ecosistema de silicio es profunda. La computación a bajo nivel no es magia; es la administración meticulosa y despiadada de recursos finitos. Programar es escribir código que funcione; pero diseñar sistemas es entender la topografía del problema con tanta claridad que puedes resolverlo antes de que la máquina siquiera se encienda.

Un verdadero ingeniero no es aquel que memoriza y despliega el algoritmo más complejo de moda, sino aquel que tiene la audacia de extirpar la lógica innecesaria hasta dejar únicamente la elegancia innegable de las matemáticas.

Al final del día, la verdadera inteligencia de un sistema autónomo no reside en los circuitos del dron que patrulla en la oscuridad, sino en la mente del humano que, desde la luz, trazó su camino perfecto.

= Referencias

- Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. (2009). Introduction to Algorithms (3rd ed.). MIT Press.   

- Hart, P. E., Nilsson, N. J., & Raphael, B. (1968). A Formal Basis for the Heuristic Determination of Minimum Cost Paths. IEEE Transactions on Systems Science and Cybernetics, 4(2), 100-107.   

- Millington, I. (2019). AI for Games (3rd ed.). CRC Press.   

- Russell, S., & Norvig, P. (2020). Artificial Intelligence: A Modern Approach (4th ed.). Pearson.

