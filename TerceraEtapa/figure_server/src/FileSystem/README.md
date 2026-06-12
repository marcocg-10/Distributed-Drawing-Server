# Modelo de almacenamiento propuesto v2


## Descripción de modelo

Se utiliza el modelo de almacenamiento anteriormente propuesto por mí. Se puede consultar el modelo original haciendo clic [aquí](../TrabajoEnClase03/PropuestaModeloAlmacenamiento/PropuestaModeloAlmacenamiento.pdf).
Sin embargo se realizaron varios cambios. A continuación se explica puntualmente cómo es la estructura actualizada.

El presente File system se manejará dentro de un archivo binario. Se añadió un bloque de información al principio del archivo para facilidad de manejo del espacio. Cabe destacar que los bloques de informaciónes de 32 bytes, pero se maneja dentro de un espacio predeterminado, esto con la idea de no desperdiciar espacio. Adicionalmente se tiene un blqoue de datos, que puede o no contener el nombre del archivo, contiene sus caracteres de información y finalmente un número que indica cuantos bloques de datos quedan de la figura en la que esté.

 - Bloque de información general: Es un bloque de información general obligatorio al principio del archivo binario. Total: 32B.

    | Atributo      | Tamaño (bytes) | Descripción    |
    |--------------------|--------|----------|
    |  Nombre disco        | 16   | Nombre del disco en el que esté.      |
    |  Bloques totales     | 4    | Capacidad total de almacenamiento.    |
    |  Cantidad de directorios | 4    | Cantidad de directorios.            |
    | Bloque Directorios   | 4    | Primer bloque de directorio.          |
    | Bloque Datos         | 4    | Primer bloque de datos.               |

 - Bloques de datos: Contienen las figuras ascii en forma de bits. Total: 256B.
    | Atributo      | Tamaño (bytes) | Descripción    |
    |--------------------|--------|----------|
    |  Contiene nombre  | 1   | Bit representa si contiene nombre de archivo o no  |
    |  Datos            | 251   | Bits de datos de figura.    |
    |  Bloques restantes | 4    | Si los datos del archivo se pasa de 251 bytes, este número indica cuantos bloques siguientes contienen el resto del dibujo. De no sobrepasarse de este límite, contiene un dato inválido (0).    |
 
Entonces, dentro del file system se tendrán los dos elementos principales:

-  Bloque de Información general.
-  Bloques de datos que contienen caracteres y un número que indica cuantos bloques quedan de información del dibujo en el que esté, esto es en caso de que haya un dibujo que necesite más de un bloque de datos para almacenarse.

### Estructura expandible

Ahora, el file system es capaz de expandirse, es decir, se le pueden agregar nuevos archivos. Esto se hace, pidiendo al usuario una ruta a un archivo de texto que contiene el dibujo que desee añadir al filesystem y el nombre del nuevo archivo. Si se ingresó un nombre válido y un archivo válido, este puede ser añadido al file system.

## Representación gráfica de filesystem
Para esta descripción, se supone que se tiene un campo máximo de 5 directorios, en el programa real esto no es el caso. Cada tabla es un elemento del file system (info block, data block, directory block) y todos siguen inmediatamente después del anterior en el file system.

![Representación gráfica](img/filesystem.svg)

## Flujo del Programa

Opcionalmente se inicializa un FileSystemLoader, este solo si no se tiene aún el archivo que contiene el filesystem o si se deseara actualizar sus datos. Este objeto recibe información en forma de Bloque de información general, bloques directorio y bloques de datos. Para la actual simulación se le proveen archivos de los cuales leer los dibujos y sus directorios, para luego formatearlos de acuerdo al modelo de almacenamiento y escribir los datos de forma binaria en el "filesystem.bin". En la actual entrega no se ejecuta el FileSystemLoader, ya que para la simulación, ya creó un file system que es con el que se trabaja con el main en la presente tarea. No es necesario que se ejecute a menos de que se desee actualizar el file system.

Se ejecute o no el FileSystemLoader, después se ejecutan los métodos del objeto FileSystemHandler. Este método recibe toda su información a partir del filesystem.bin que fue generado por FileSystemLoader. Actualmente, tiene un ciclo de preguntas al usuario para consultar imagenes en el file system. El proceso funciona así:

1. Se le dan dos opciones al usuario, la primera es buscar un archivo, la segunda es añadir un archivo al file system. Si se escoje la primera, se salta al paso 2, si se escoje la segunda, se salta al paso 5.

2. Si el usuario elige buscar un dibujo. Se va pasando por cada bloque de datos con nombre de archivo y se imprime en consola el nombre de cada archivo que tiene tiene el filesystem.bin al usuario. Esto se hace por medio de saltos con la función de fseek, calculados según el tamaño de los bloques mencionados en la sección anterior.
    
3. Seguidamente se le pide al usuario ciál de los archivos impresos en consola quiere ver. Si ingresa un archivo válido, el programa busca el bloque de datos de este por su nombre, al encontrar su nombre, se leen los datos y se imprimen en consola (esto sería el dibujo), después se verifica si quedan más bloques de el dibujo actual, si sí, se siguen imprimiendo los datos, si no, se termina.

4. Si se ingresa un nombre de archivo inválido, se le comunica al usuario. Se salta al paso 6.

5. Si se elige añadir un archivo, se necesita la ruta donde está el dibujo a añadir y el nombre que se le quiere poner, una vez con estos datos, en la sección de bloques de datos se abre el archivo de dibujo, se lee y se le añade al final del file system. En la sección de infoblock, se actualizan la cantidad de bloques y la cantidad de directorios. Se salta al paso 6.

6.  Se le consulta al usuario si desea buscar más dibujos. Si la respuesta es sí, el ciclo comienza de nuevo en el punto 1. Si no, el programa finaliza.

## Compilación y Ejecución

1. Dentro del directorio se navega en terminal a SegundaEtapa/file_system/src

2. Se debe escribir en la terminal el comando **make**

3. Se debe escribir en la terminal el comando **./programa**

4. Después de eso el programa ya debe de correr, solo se debe responder en consola lo que se le solicita según lo explicado en el flujo del programa.

## Ejemplo de programa

1. Dentro del directorio se navega en terminal a SegundaEtapa/file_system/src

2. Se debe escribir en la terminal el comando **make**

3. Se debe escribir en la terminal el comando **./programa**

### Pedir dibujo
1. Ingresar 1, se obtiene lista.
![Representación gráfica](img/PedirDibujo.png)
![Representación gráfica](img/Lista.png)

- Para pedir dibujo: Ingresar nombre de dibujo.
![Representación gráfica](img/Dibujo.png)

### Añadir dibujo
1. Ingresar 2, ingresar ruta a archivo de texto con dibujo nuevo.
![Representación gráfica](img/AnadirDibujo.png)

2. Ingresar nuevo nombre (no puede ser igual a ya existentes en el filesystem, ni mayor a 24 caracteres.)
![Representación gráfica](img/NombreNuevo.png)

3. Verificar que esté nuevo dibujo, se pide lista de dibujos (ingresar 1).
![Representación gráfica](img/VerNuevoDibujo.png)
![Representación gráfica](img/NuevoDibujo.png)

## Salir o continuar
1. Ingresar 0 para salir, cualquier otra cosa para continuar.
![Representación gráfica](img/Salir.png)
