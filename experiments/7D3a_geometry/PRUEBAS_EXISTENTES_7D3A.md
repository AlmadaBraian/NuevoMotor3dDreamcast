# Pruebas existentes ejecutadas durante 7D.3a

Suite: build Release ya presente en `build/stage7C1`. No se alteraron expectativas ni fuentes de prueba.

Comando lógico usado:

```powershell
ctest --test-dir build/stage7C1 -C Release --output-on-failure
```

Primera ejecución: CTest no pudo iniciar los procesos porque faltaban DLL de Qt/MinGW en el PATH del proceso (`0xc0000135`). Se volvió a ejecutar agregando temporalmente a PATH `C:/Qt/6.12.1/mingw_64/bin` y `C:/Qt/Tools/mingw1510_64/bin`; no se modificó el entorno persistente. Resultado: **17/17 suites aprobadas en 277.63 s**.

La referencia histórica de cierre de 7C.1 también registra 17 suites Release aprobadas. La falla inicial fue de resolución de DLL del entorno; la ejecución repetida completa es la evidencia final de regresión.
