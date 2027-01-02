# 7D.3c-I · Reproducción aislada

Ejecutar desde la raíz con Python 3.13 y las herramientas Qt/MinGW de Windows indicadas en [Pruebas](../../PRUEBAS_7D3C_I.md). Usar nombres nuevos para no reemplazar evidencias.

```powershell
python -X utf8 experiments/7D3c_I_baseline/run.py repeticion_7D3C_I
python -X utf8 experiments/7D3c_I_baseline/evaluate.py repeticion_7D3C_I repeticion_7D3C_I.csv
```

El primer comando crea un directorio de salida y una compilación ignorada bajo build con el mismo nombre. Compila centers.cpp con Grid.cpp y la sonda histórica de transformación con Scene.cpp. Solo lee el banco anterior. Compila y ejecuta los tres objetivos grid de pruebas en configuraciones independientes. Los comandos y códigos de retorno se guardan en commands.log. Un fallo interrumpe la ejecución para inspeccionar la salida.

El segundo comando usa únicamente la biblioteca estándar y abre el CSV en modo de creación exclusiva. Exige los casos de esta versión y los registros de ambas configuraciones. Las fracciones se calculan sobre los valores binarios recibidos. El CSV de transformaciones anterior aporta las expectativas analíticas X, nunca las observaciones actuales. Comparar los registros antes de interpretar resultados. No se instalaron bibliotecas geométricas.
