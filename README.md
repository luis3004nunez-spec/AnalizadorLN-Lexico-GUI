# Analizador Léxico GUI en C con Flex y WinAPI

Proyecto universitario: Implementación de un **analizador léxico** con **interfaz gráfica (GUI)** desarrollado en **C**, utilizando **Flex (WinFlexBison)** para la generación del analizador.

---

## Descripción

El sistema analiza código fuente simple e identifica **tokens léxicos** como palabras clave, identificadores, números, operadores y símbolos.

Incluye una **interfaz gráfica** hecha con la **API de Windows (Win32)** donde el usuario puede escribir el texto y visualizar los resultados del análisis.

---

## Tecnologías usadas

**Lenguaje:** C  
**Analizador:** Flex (WinFlexBison)  
**Interfaz:** WinAPI (Windows.h)  
**Compilador:** MinGW (GCC)

---

## Cómo compilar

1. Instalar **WinFlexBison** y **MinGW**.
2. Abrir la carpeta del proyecto en consola.
3. Ejecutar:

```bash
win_flex -o lex.yy.c lexer.l
gcc lex.yy.c main.c -o AnalizadorGUI.exe -mwindows
