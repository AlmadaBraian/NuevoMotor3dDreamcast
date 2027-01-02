# 7D.3c-I · Inventario y control de integridad

## Base local

El [registro inicial](resultados7D3C_I/inicio.txt) conserva fecha, ruta, rama, HEAD, upstream y huellas SHA-256 de los tres adjuntos y del estado Git. Se capturaron [estado porcelain v1 con -uall](resultados7D3C_I/estado.txt), [índice](resultados7D3C_I/indice.txt), [diff de trabajo previo](resultados7D3C_I/trabajo.diff.txt) y [diff preparado vacío](resultados7D3C_I/staged.diff.txt). La captura del diff previo es un registro de texto, no se aplican sus cambios como parte de I.

[base.csv](resultados7D3C_I/base.csv) identifica por ruta, bytes, SHA-256 y clasificación los 303 archivos de git ls-files --cached --others --exclude-standard. Se excluyeron metadatos internos de Git y artefactos ignorados de build, incluida la copia de trabajo temporal de los seis documentos y los ejecutables de las sondas. La copia normativa preexistente en la raíz se preserva. Las dos referencias estables de docs/7D3c coinciden exactamente con los adjuntos.

## Comparación final

De los 303 iniciales, 297 conservan sus bytes y huellas, incluidos fuentes, CMake, pruebas, bancos y registros, parches y entregables previos. Se modificaron solo los seis originales oficiales que se indican a continuación. Los demás archivos de las tablas son nuevos. Cada copia se verificó byte por byte con su original actualizado. Las líneas se cuentan con splitlines, sin línea adicional por el salto final.

El [parche](cambios_7D3C_I.diff) reproduce 42 archivos, seis modificados y 36 nuevos, en una copia temporal independiente de los 303 archivos iniciales. Se aplicó git -c core.autocrlf=false apply --whitespace=nowarn para mantener los bytes de las referencias y registros, incluidos los espacios de fin de línea del adjunto. Se comprobó la igualdad de los archivos resultantes. Los registros de consola se guardaron normalizando CRLF a LF. Los adjuntos no se normalizaron. Git diff --check terminó sin errores y avisó de conversión futura LF/CRLF en los seis documentos y el CMake ya modificado antes de I.

Se excluyen del parche el propio parche, este inventario y [SHA256SUMS.txt](resultados7D3C_I/SHA256SUMS.txt) para evitar circularidad. El manifiesto incluye inventario, parche y las 42 rutas reproducidas. Solo omite su propia huella entre los entregables. La comparación de la base completa usa base.csv para las 297 rutas conservadas y las tablas siguientes para las seis actualizadas.

## Documentos y copias

| Ruta | Clase | Bytes | Líneas | SHA-256 |
|---|---|---:|---:|---|
| `README.md` | Documento actualizado | 21224 | 113 | `1d083dfc56b291211c8ab2cfa2828e6d7239424d32691d1fac07d02ca135abf6` |
| `docs/ARCHITECTURE.md` | Documento actualizado | 129115 | 674 | `45476758c83a7feed05df280378888c29f839b4335f21c4d90205862ea995423` |
| `docs/PROJECT_FORMAT.md` | Documento actualizado | 231130 | 1764 | `12cc56daf63f549da201b90216186bd2bd4171fd1129b3ddc434cfd6395511d8` |
| `docs/ROADMAP.md` | Documento actualizado | 60095 | 353 | `6c93cce6fefb854e2853b72aaad13ea9067a3f5823455fc3b7219f60679fef74` |
| `docs/SCENE_MODEL.md` | Documento actualizado | 69666 | 403 | `e7acbd5bf2b59f967408ce99ad7d58b0369216381a1266d1e242e89e876015f2` |
| `docs/TECHNICAL_DECISIONS.md` | Documento actualizado | 192097 | 1047 | `7f5ada3329a0679d745d125b1dad02a98fdff1b65696deae24ba80f287661e87` |
| `COPIAS_REFERENCIA_CHATGPT_7D3C_I/ARCHITECTURE.md` | Copia final | 129115 | 674 | `45476758c83a7feed05df280378888c29f839b4335f21c4d90205862ea995423` |
| `COPIAS_REFERENCIA_CHATGPT_7D3C_I/PROJECT_FORMAT.md` | Copia final | 231130 | 1764 | `12cc56daf63f549da201b90216186bd2bd4171fd1129b3ddc434cfd6395511d8` |
| `COPIAS_REFERENCIA_CHATGPT_7D3C_I/README.md` | Copia final | 21224 | 113 | `1d083dfc56b291211c8ab2cfa2828e6d7239424d32691d1fac07d02ca135abf6` |
| `COPIAS_REFERENCIA_CHATGPT_7D3C_I/ROADMAP.md` | Copia final | 60095 | 353 | `6c93cce6fefb854e2853b72aaad13ea9067a3f5823455fc3b7219f60679fef74` |
| `COPIAS_REFERENCIA_CHATGPT_7D3C_I/SCENE_MODEL.md` | Copia final | 69666 | 403 | `e7acbd5bf2b59f967408ce99ad7d58b0369216381a1266d1e242e89e876015f2` |
| `COPIAS_REFERENCIA_CHATGPT_7D3C_I/TECHNICAL_DECISIONS.md` | Copia final | 192097 | 1047 | `7f5ada3329a0679d745d125b1dad02a98fdff1b65696deae24ba80f287661e87` |

## Nuevos archivos de la entrega y evidencia

| Ruta | Clase | Bytes | Líneas | SHA-256 |
|---|---|---:|---:|---|
| `INFORME_ETAPA7D3C_I.md` | Entregable | 11592 | 64 | `b00f67a77bc79d51720361a1273da8f89a60bfc601f4cc06738aadb1e6555725` |
| `MATRIZ_TRAZABILIDAD_7D3C_I.md` | Entregable | 21425 | 96 | `aaa5ac1a66b030adcdd14c732e848a7d5ec756961848372a3aebcccde701a7bf` |
| `PRUEBAS_7D3C_I.md` | Entregable | 7356 | 67 | `5b0045efc4d4e5059cea15e5576c3f9daac58e6165af3f340d40c5425aee8da0` |
| `RESULTADOS_BASELINE_7D3C_I.csv` | Entregable | 26860 | 189 | `5da3e863b1869f30eaba78ded22bd57685ad06fe8ae7054f2dcfafbe8afd229e` |
| `cambios_7D3C_I.diff` | Entregable | 1069389 | 7810 | `eb3500d8a8367d131c81a4c4c3fad323f2f9e19d7623c3cdaf9b1f7d70fcaa80` |
| `docs/7D3c/AUDITORIA_NORMATIVA_7D3C.md` | Referencia ratificada | 22939 | 169 | `af629bf459e48451e89038bb13f34d3ee9c17b1d21a49891c9d959ef4ed56b54` |
| `docs/7D3c/DECISIONES_7D3C_PROPUESTA_RATIFICACION.md` | Referencia ratificada | 33727 | 440 | `ac56d89486c7f2b4d62b5b75f6a3a19f6d483a867696b95b4ccbf023cbf732da` |
| `experiments/7D3c_I_baseline/README.md` | Experimento aislado | 1290 | 12 | `07f2d5043d04174c36a376536418923ca3e5de206e650da664d0cc2cb5350e23` |
| `experiments/7D3c_I_baseline/centers.cpp` | Experimento aislado | 1259 | 31 | `953360c3e4bce92d3920927c610bc3969b08da141b2008c29d1f2c3404c4c87a` |
| `experiments/7D3c_I_baseline/evaluate.py` | Experimento aislado | 5255 | 103 | `c2dc013488738f4a2b258bedde1bdad535af5644ee3b634e404110c2c9c64585` |
| `experiments/7D3c_I_baseline/run.py` | Experimento aislado | 2304 | 42 | `6d58819608daf8fabbf912f5656124a252fbff9283d0fff6c48892ad53e6f54d` |
| `resultados7D3C_I/base.csv` | Evidencia | 34323 | 304 | `7b089215712d862e1af7debb96c58bbfb5eb64dd427404b2e3135cbee8178e40` |
| `resultados7D3C_I/build_centers.log` | Evidencia | 0 | 0 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` |
| `resultados7D3C_I/build_transform.log` | Evidencia | 0 | 0 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` |
| `resultados7D3C_I/centers.log` | Evidencia | 3393 | 132 | `4cfbf06d3ab9ef6ee601e6937eb65fa08a2fa769b411f2c628bc03d275466b98` |
| `resultados7D3C_I/cmake.log` | Evidencia | 91 | 3 | `6659a3eac05426a4f16efc2041160c684e8984819125cfef020bf2b3530d9b1b` |
| `resultados7D3C_I/commands.log` | Evidencia | 1615 | 29 | `be2fb785e70a67d3a95b9429cd1b79b5ccbe831dd7b45178929441a84ed921fa` |
| `resultados7D3C_I/editor_build.log` | Evidencia | 4230 | 14 | `5b771ee6210befbc5becdeabf1ba3c7ce3eb4a18a93aa10057cb0b313101bf3d` |
| `resultados7D3C_I/editor_config.log` | Evidencia | 821 | 17 | `ef008983d555c012ca35ba56c33842f608a9f5013d9adb5abaa4ba65f8273f83` |
| `resultados7D3C_I/editor_ctest.log` | Evidencia | 3046 | 69 | `44f83fdd298044a2949f31e95a408a54e211591b00ff556f94b61087b8dca453` |
| `resultados7D3C_I/estado.txt` | Evidencia | 8312 | 175 | `eb8738edb3a9ee737484127371b2f5a8d72551dbd0428af2a3e74aea45141e92` |
| `resultados7D3C_I/g++.log` | Evidencia | 268 | 5 | `7a7f2a215f7fd3f3da355bfa9da650d00c54c429c31d7446db4c6b55e4cb65ac` |
| `resultados7D3C_I/indice.txt` | Evidencia | 9968 | 135 | `c1a330623723857b9a085a9af91a0acb15ecc4ee7a5a9f55af31680679e5cbd4` |
| `resultados7D3C_I/inicio.txt` | Evidencia | 802 | 12 | `8c7e0aea93d27cf4ff3c14610f6493bddc94fcac2ec711c4478f15d1e555727c` |
| `resultados7D3C_I/neutral_build.log` | Evidencia | 4231 | 14 | `f5c810ba05df0092439f8a62bb4654a35abacd2a55ea7eb8dd19c9fd6986d278` |
| `resultados7D3C_I/neutral_config.log` | Evidencia | 465 | 9 | `0f3e006174fe4d5996fa635db97e3fbfb65f796372c5766bd1a4d7399471c927` |
| `resultados7D3C_I/neutral_ctest.log` | Evidencia | 3013 | 69 | `f39d3cb041881e716697144eea4342b60bb723050ba3a6f8a52a082f3ccc85c6` |
| `resultados7D3C_I/ninja.log` | Evidencia | 7 | 1 | `d723798f2436b46872ee9a012632d6f5602ab9297be05780a79ba29733f8a532` |
| `resultados7D3C_I/staged.diff.txt` | Evidencia | 0 | 0 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` |
| `resultados7D3C_I/trabajo.diff.txt` | Evidencia | 120547 | 941 | `afb8d5132cf84f3203919d5e32c563d861cd7fc975f733174003b51e54db1406` |
| `resultados7D3C_I/transform.log` | Evidencia | 837 | 9 | `723542790031be2998e124507953a47fb07b3d0ff4606dfb26af10b9a48ba083` |
