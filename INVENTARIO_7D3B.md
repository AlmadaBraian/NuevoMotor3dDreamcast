# Inventario de 7D.3b y revisión correctiva

## Estado de la revisión correctiva

Se compararon los 267 archivos no ignorados o rastreados de la [base correctiva](resultados_revision_7D3B/base.csv). Se preservaron 251, incluidas las pruebas originales, las copias anteriores, el banco experimental y el [parche inicial](cambios_7D3B.diff) con SHA-256 `4e6d03da34307b2e8cbdd48bb171dd6bc2acdaa5f3af8e4c273d52f9f258add4`. Los 16 modificados incluyen este inventario. El estado de Git se conserva en [inicial.txt](resultados_revision_7D3B/inicial.txt).

El [parche de revisión](cambios_revision_correctiva_7D3B.diff) incluye esos 16 archivos y añade el informe correctivo y GridReviewTest.cpp. Se verifica mediante aplicación temporal sobre la base inicial local. Los registros y copias se entregan aparte. El [manifiesto actual](resultados_revision_7D3B/SHA256SUMS.txt) incluye también el inventario y ambos parches y excluye su propia huella. El manifiesto original queda como referencia histórica de las versiones previas. No aplicar sus hashes antiguos a los archivos actualizados.

Las seis copias de COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B coinciden byte por byte con los originales actualizados. Los registros de consola de PowerShell usan UTF-16LE. Los archivos generados en build quedan fuera de la entrega.

| Ruta | Estado | Bytes | SHA-256 |
|---|---|---:|---|
| [README.md](README.md) | Modificado | 20546 | `0bc8aa5a4847d7064750eb94ab189ce26a0c9004c51e4b518f24c7dde355b47f` |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Modificado | 126833 | `4986eae3fe9994abf1b85322486337d3c90d12d7dd3af441363b937a359b6a37` |
| [docs/PROJECT_FORMAT.md](docs/PROJECT_FORMAT.md) | Modificado | 230018 | `a1d790acfa05fe9c38cc67a0e25f7d40e0e58eab754c9385d13f09ee7d0b2fc5` |
| [docs/ROADMAP.md](docs/ROADMAP.md) | Modificado | 59266 | `9a631742d8813412a080fa9e8c1a5924028030739705bd531ba9b4b472d192b3` |
| [docs/SCENE_MODEL.md](docs/SCENE_MODEL.md) | Modificado | 67464 | `63e6e6676f33e66ae3385f2e8e21bb86208034acd30642407c85f3a18e57ba97` |
| [docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md) | Modificado | 178318 | `696e3ee99a62a5b327b3c762c52bac85a86a1732396a580cf12261dd7dd49dea` |
| [CMakeLists.txt](CMakeLists.txt) | Modificado | 6995 | `ec080cec22ae064fee8595b457d1d2ce0ed3b9faf32391ccc3172914aaf42d1d` |
| [src/grid/Contracts.cpp](src/grid/Contracts.cpp) | Modificado | 5766 | `d07fd3bf08a88863bd2dedb8cc4e06742b2c2e5f4e4614d254a94f5d26f9dc6e` |
| [src/grid/Contracts.h](src/grid/Contracts.h) | Modificado | 4629 | `c4c81c523152f53120eb46ce551b64082ee08b0d4320d8d4723a2c2b71e1c8ea` |
| [src/grid/Grid.cpp](src/grid/Grid.cpp) | Modificado | 5995 | `3c113fc352d75c1c1a1fbc1afd0f2a355a34acf81d16590fcd695ffe3d0163da` |
| [src/grid/Model.cpp](src/grid/Model.cpp) | Modificado | 5288 | `4601e57b1472ec92ff78641594dd4e6a9cb5a221a52370ab6b7889ba0e268111` |
| [src/grid/Model.h](src/grid/Model.h) | Modificado | 4786 | `6a1cfa81297a884fe514819bfdea13a6a99e7ebc60437ccf12024874ea7de26c` |
| [INFORME_ETAPA7D3B.md](INFORME_ETAPA7D3B.md) | Modificado | 6450 | `3c10cdb2b7b52aeb5ccba7bf7b1bed4bfbd39115660bc80646006134a6853c5c` |
| [MATRIZ_TRAZABILIDAD_7D3B.md](MATRIZ_TRAZABILIDAD_7D3B.md) | Modificado | 7198 | `7f91675072a5da187d3beeb0148b8da22978b6deb2b0358b164b71c13df7e547` |
| [PRUEBAS_7D3B.md](PRUEBAS_7D3B.md) | Modificado | 8038 | `839af0f1dd330b4cf8f74e0ca2e414f457a4cdecf2308bc14e4a652d53b72948` |
| [tests/GridReviewTest.cpp](tests/GridReviewTest.cpp) | Nuevo | 7287 | `5557fd782629a46618b2978bec45ce5eda6dc93c985ff88cfe81594fd15108c0` |
| [INFORME_REVISION_CORRECTIVA_7D3B.md](INFORME_REVISION_CORRECTIVA_7D3B.md) | Nuevo | 6669 | `615ef97fafa80bf4474cbe2f1e23e8b228741e3c547d741d93bd9fd7fc5c8a3e` |
| [COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/ARCHITECTURE.md](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/ARCHITECTURE.md) | Nuevo | 126833 | `4986eae3fe9994abf1b85322486337d3c90d12d7dd3af441363b937a359b6a37` |
| [COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/PROJECT_FORMAT.md](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/PROJECT_FORMAT.md) | Nuevo | 230018 | `a1d790acfa05fe9c38cc67a0e25f7d40e0e58eab754c9385d13f09ee7d0b2fc5` |
| [COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/README.md](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/README.md) | Nuevo | 20546 | `0bc8aa5a4847d7064750eb94ab189ce26a0c9004c51e4b518f24c7dde355b47f` |
| [COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/ROADMAP.md](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/ROADMAP.md) | Nuevo | 59266 | `9a631742d8813412a080fa9e8c1a5924028030739705bd531ba9b4b472d192b3` |
| [COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/SCENE_MODEL.md](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/SCENE_MODEL.md) | Nuevo | 67464 | `63e6e6676f33e66ae3385f2e8e21bb86208034acd30642407c85f3a18e57ba97` |
| [COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/TECHNICAL_DECISIONS.md](COPIAS_REFERENCIA_CHATGPT_REVISION_7D3B/TECHNICAL_DECISIONS.md) | Nuevo | 178318 | `696e3ee99a62a5b327b3c762c52bac85a86a1732396a580cf12261dd7dd49dea` |
| [resultados_revision_7D3B/antes_build.log](resultados_revision_7D3B/antes_build.log) | Nuevo | 672 | `42e3b1d03e6baa04f74c7be635847a20ffc2437305f649360161f398245dba1f` |
| [resultados_revision_7D3B/antes_ctest.log](resultados_revision_7D3B/antes_ctest.log) | Nuevo | 6126 | `8773aee0edeba8bec9323dd9e9a370241e72d7f13b123b3138b0560a02ec9036` |
| [resultados_revision_7D3B/antes_detalle.log](resultados_revision_7D3B/antes_detalle.log) | Nuevo | 2425 | `20764749b607452a43d052981e66955d54c9878ea919688f0eae30ac669dfc1d` |
| [resultados_revision_7D3B/base.csv](resultados_revision_7D3B/base.csv) | Nuevo | 28115 | `c8b19a9660e766eafe17e07e374d703ce8be80c7a73c168294c0e541bdc49684` |
| [resultados_revision_7D3B/editor_build.log](resultados_revision_7D3B/editor_build.log) | Nuevo | 2226 | `6ede48bb3e89aa97a569b30c9ae85ca925cf777cc2270e033739146d742538ed` |
| [resultados_revision_7D3B/editor_ctest.log](resultados_revision_7D3B/editor_ctest.log) | Nuevo | 5896 | `ed36df2aba86a0d0fb059ad5967dc5f8e7b945871391f0f14d598ac8c5e1892a` |
| [resultados_revision_7D3B/GridReviewTest_antes.cpp.txt](resultados_revision_7D3B/GridReviewTest_antes.cpp.txt) | Nuevo | 4108 | `0b0f64442f4809b64e31251aedf01fe834dcc7320dd6b0a5cdd3b545bbbee540` |
| [resultados_revision_7D3B/inicial.txt](resultados_revision_7D3B/inicial.txt) | Nuevo | 1382 | `88856c4bd3f047bf16287f1aa3d3b2db497f8eae43e90d0c9fc96db0566857b1` |
| [resultados_revision_7D3B/neutral_build.log](resultados_revision_7D3B/neutral_build.log) | Nuevo | 1202 | `e83b1f166f0fb4a440cae5e8b4d8daaa713b5fac3104ece7c0e77aa57d73c9cc` |
| [resultados_revision_7D3B/neutral_ctest.log](resultados_revision_7D3B/neutral_ctest.log) | Nuevo | 5782 | `df81691f2f3c16ff63d6f684a71b67100e994003c4dc366eb69844818b842332` |
| [resultados_revision_7D3B/neutral_detalle.log](resultados_revision_7D3B/neutral_detalle.log) | Nuevo | 2817 | `503913f1c303b582035bdc6d409cf061834f29633238a3375ffe63a7378d9953` |
| [resultados_revision_7D3B/registro_ctest.txt](resultados_revision_7D3B/registro_ctest.txt) | Nuevo | 7784 | `cc3da20a22cda3a4ab3ca49775de23a6f90e4be88fdf8ce7199bf287c8de9c8a` |
| [resultados_revision_7D3B/regresiones.log](resultados_revision_7D3B/regresiones.log) | Nuevo | 4000 | `718d6247600ed83e4b112e1c61505c0fb7256602903816b4743285d653ec0ad7` |
| [resultados_revision_7D3B/regresiones_detalle.log](resultados_revision_7D3B/regresiones_detalle.log) | Nuevo | 18278 | `0d7bb22fa419781f931e6d23e240e8e5aaf68245066fa7974811a7cdad95258e` |

## Inventario histórico de la primera entrega

La [base inicial](resultados7D3B/base.csv) registra tamaños y SHA-256 de los 228 archivos rastreados o no ignorados al comenzar. Los seis documentos ya tenían cambios previos. Se conservaron 221 archivos idénticos, incluidos todos los experimentos de 7D.3a. Los únicos siete modificados se indican abajo. Los directorios ignorados de compilación y de trabajo temporal en build no integran la entrega.

El [estado inicial](resultados7D3B/inicial.txt) y la verificación final corresponden a Interfaz_grafica, HEAD `4f8f43faa009b13eedce9dc003920d32b051b49f`. Se comparó el contenido lógico completo del índice con git ls-files --stage. Sin cambios preparados, commits ni push. Git diff --check terminó correctamente con avisos LF/CRLF. Las 217 reglas conservan texto y orden. Sin colisiones nuevas de A o P. Se verificaron las referencias locales incorporadas.

El parche reproduce 19 archivos desde la base de trabajo inicial, verificados byte por byte mediante git apply en una copia temporal. Incluye los siete modificados, nueve fuentes y pruebas nuevas y los tres informes de alcance, trazabilidad y pruebas. Los registros, las seis copias, el inventario y el manifiesto se entregan aparte. Las copias son idénticas a sus originales actualizados en tamaño y SHA-256.

Este inventario y [SHA256SUMS.txt](resultados7D3B/SHA256SUMS.txt) son archivos nuevos. El manifiesto incluye también el inventario y excluye únicamente su propia huella para evitar autorreferencia. Los registros de consola generados por Tee-Object están en UTF-16LE. Los CSV y documentos se leen en UTF-8.

## Archivos previos modificados

| Ruta | Estado | Bytes | SHA-256 |
|---|---|---:|---|
| [README.md](README.md) | Modificado | 20384 | `5cb8d2ec2a8c122f0289e780b0b5a2e56ee5e1e491fd4e83225745c6f1d5b5ca` |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Modificado | 126077 | `11b439e4c2d4af955862de9f089c89cb726e7f24188fdd347d3b94d3569b403b` |
| [docs/PROJECT_FORMAT.md](docs/PROJECT_FORMAT.md) | Modificado | 229804 | `f22a90edc72084f402efa8b029caa07d70995003a67a8827f12551325300fdf3` |
| [docs/ROADMAP.md](docs/ROADMAP.md) | Modificado | 59120 | `58fedb9b37cbaca362aba71372d67fc51891b73164e6f4c697d70380c2dded6d` |
| [docs/SCENE_MODEL.md](docs/SCENE_MODEL.md) | Modificado | 66806 | `dc31eb1868a027a3a20b886829fa246ad03c2b5185e52def49b2811883ef3eea` |
| [docs/TECHNICAL_DECISIONS.md](docs/TECHNICAL_DECISIONS.md) | Modificado | 176772 | `65bc1f4443579376d008a43fa871294e257b5e1758e5b4e1368b45c9de626c22` |
| [CMakeLists.txt](CMakeLists.txt) | Modificado | 6816 | `a34eee7edb7ad9619b182e9b5fe78acf8ba54a74a5cc4533d9540a406b2d9b5f` |

## Fuentes y pruebas nuevas

| Ruta | Estado | Bytes | SHA-256 |
|---|---|---:|---|
| [src/grid/Contracts.cpp](src/grid/Contracts.cpp) | Nuevo | 4969 | `7f9ae855b3f7993b6fd6f233d4f002c9de0d3825243adcf100cb2bc6fefb668e` |
| [src/grid/Contracts.h](src/grid/Contracts.h) | Nuevo | 3741 | `2cf82c2b455c56f185a67feda6dd56c2292109c1a0d273b6bc11f957ab283461` |
| [src/grid/Grid.cpp](src/grid/Grid.cpp) | Nuevo | 4782 | `3437a62a592b5310c1cd5442489455807eb8009cbcde918a57d8852f8dbd2630` |
| [src/grid/Grid.h](src/grid/Grid.h) | Nuevo | 2343 | `2c6b6f0976390e2aac45618bdc79f7cae7c819fdc797f3d776d8ce642b8820bf` |
| [src/grid/Model.cpp](src/grid/Model.cpp) | Nuevo | 4612 | `60ba2b36fc255b7832abe1e17b6bb7d73d89e4cd77398649a6111c51b636b244` |
| [src/grid/Model.h](src/grid/Model.h) | Nuevo | 4687 | `afbd619b907af8bd61ea1080941d25835a2b4c2f7c7cb23a0c815bec50c70ae1` |
| [tests/GridBench.cpp](tests/GridBench.cpp) | Nuevo | 1792 | `bd893f678bf84c6eb4b40b4787ca2cc9a23d5c6a46e056d73f77f8f2a9863e72` |
| [tests/GridContractsTest.cpp](tests/GridContractsTest.cpp) | Nuevo | 10219 | `d0993acd25db3d512ea234af9088d394153590905c0da9bab61f6dab27b3b315` |
| [tests/GridTest.cpp](tests/GridTest.cpp) | Nuevo | 5846 | `1b6b9cb88ef5ad2d967eb466f5260c41045d9104daeff211ac3d1ec4d82d865b` |

## Informes y parche

| Ruta | Estado | Bytes | SHA-256 |
|---|---|---:|---|
| [INFORME_ETAPA7D3B.md](INFORME_ETAPA7D3B.md) | Nuevo | 5650 | `0f8a1618218716976899a16364f47488c26114c1ccb75971dceb234bd47c6d04` |
| [MATRIZ_TRAZABILIDAD_7D3B.md](MATRIZ_TRAZABILIDAD_7D3B.md) | Nuevo | 5276 | `ffc9c5bb0dcac094ad8ecef70506e9fbbdf8d8aa340413fe899c64e515c3888a` |
| [PRUEBAS_7D3B.md](PRUEBAS_7D3B.md) | Nuevo | 6309 | `cf72499c747d30b46e0dd7200a61920bab5d07ef6ba067085e60e6ed3ba8a84e` |
| [cambios_7D3B.diff](cambios_7D3B.diff) | Nuevo | 86786 | `4e6d03da34307b2e8cbdd48bb171dd6bc2acdaa5f3af8e4c273d52f9f258add4` |

## Copias completas para ChatGPT

| Ruta | Estado | Bytes | SHA-256 |
|---|---|---:|---|
| [COPIAS_REFERENCIA_CHATGPT_7D3B/ARCHITECTURE.md](COPIAS_REFERENCIA_CHATGPT_7D3B/ARCHITECTURE.md) | Nuevo | 126077 | `11b439e4c2d4af955862de9f089c89cb726e7f24188fdd347d3b94d3569b403b` |
| [COPIAS_REFERENCIA_CHATGPT_7D3B/PROJECT_FORMAT.md](COPIAS_REFERENCIA_CHATGPT_7D3B/PROJECT_FORMAT.md) | Nuevo | 229804 | `f22a90edc72084f402efa8b029caa07d70995003a67a8827f12551325300fdf3` |
| [COPIAS_REFERENCIA_CHATGPT_7D3B/README.md](COPIAS_REFERENCIA_CHATGPT_7D3B/README.md) | Nuevo | 20384 | `5cb8d2ec2a8c122f0289e780b0b5a2e56ee5e1e491fd4e83225745c6f1d5b5ca` |
| [COPIAS_REFERENCIA_CHATGPT_7D3B/ROADMAP.md](COPIAS_REFERENCIA_CHATGPT_7D3B/ROADMAP.md) | Nuevo | 59120 | `58fedb9b37cbaca362aba71372d67fc51891b73164e6f4c697d70380c2dded6d` |
| [COPIAS_REFERENCIA_CHATGPT_7D3B/SCENE_MODEL.md](COPIAS_REFERENCIA_CHATGPT_7D3B/SCENE_MODEL.md) | Nuevo | 66806 | `dc31eb1868a027a3a20b886829fa246ad03c2b5185e52def49b2811883ef3eea` |
| [COPIAS_REFERENCIA_CHATGPT_7D3B/TECHNICAL_DECISIONS.md](COPIAS_REFERENCIA_CHATGPT_7D3B/TECHNICAL_DECISIONS.md) | Nuevo | 176772 | `65bc1f4443579376d008a43fa871294e257b5e1758e5b4e1368b45c9de626c22` |

## Registros y datos

| Ruta | Estado | Bytes | SHA-256 |
|---|---|---:|---|
| [resultados7D3B/base.csv](resultados7D3B/base.csv) | Nuevo | 24181 | `9d028b869bd53a1e1336189fda0eb95fe716bdbfbb8dcd9c7fe99cea2650d785` |
| [resultados7D3B/base_build.log](resultados7D3B/base_build.log) | Nuevo | 8902 | `be3d7eb0472e07f4ed5c58adafa21376a53fd8a4ac875ae4e2d1872f3d9b095a` |
| [resultados7D3B/config.log](resultados7D3B/config.log) | Nuevo | 1652 | `923c22bb96adbc0cc3385b0a8a33572d49aed36e4d6c22cbee5f8bc5c5c52bbb` |
| [resultados7D3B/ctest_registration.txt](resultados7D3B/ctest_registration.txt) | Nuevo | 7413 | `4e8b34eb201b5a36aa2ad090bf9118f53ac64620d93e2191a22275dbc17484fc` |
| [resultados7D3B/grid_build.log](resultados7D3B/grid_build.log) | Nuevo | 1292 | `a7d3955f2632b808104540f228cf1e6ba11070738e6707fd7fe94720a979901c` |
| [resultados7D3B/inicial.txt](resultados7D3B/inicial.txt) | Nuevo | 1105 | `f586c00f8a25f7e75ba2e4b240f80332c944fb3a0a2da50e2c60690cafad1a62` |
| [resultados7D3B/mediciones.csv](resultados7D3B/mediciones.csv) | Nuevo | 799 | `e42cb07c22411fc55a1ee60cafa4e0c083431364bd4c74a7979a39a71a5a77a8` |
| [resultados7D3B/neutral_build.log](resultados7D3B/neutral_build.log) | Nuevo | 1340 | `eae02d66e70ffe82dd8feaf37612d711db88b3bcc42260ddf38084f959520999` |
| [resultados7D3B/neutral_config.log](resultados7D3B/neutral_config.log) | Nuevo | 918 | `d4a42344ba13fa72ca51f1b679a6136cd8e54d6ac91368e4acb9687a1a03681d` |
| [resultados7D3B/neutral_ctest.log](resultados7D3B/neutral_ctest.log) | Nuevo | 3770 | `0ab414dac09e0772aa936b8bebe956f8f8555519f2356b6d676cd204660373e4` |
| [resultados7D3B/neutral_final_build.log](resultados7D3B/neutral_final_build.log) | Nuevo | 1020 | `7122453a81cb635f163ca7e9914a540d90886dbdb942bd97b9ada8eaa47c08be` |
| [resultados7D3B/neutral_final_ctest.log](resultados7D3B/neutral_final_ctest.log) | Nuevo | 3770 | `7d3ea07a3a4c0c3d160de159aaf77398dbccc753d4fde56640f56ff2f03ddceb` |
| [resultados7D3B/regression.log](resultados7D3B/regression.log) | Nuevo | 4000 | `5fdcd0105b2eda9385b92d86c3c2efae320fa101d8fb19a6813f1056a2e54293` |
| [resultados7D3B/regression_detail.log](resultados7D3B/regression_detail.log) | Nuevo | 18280 | `01f38c15ead5f8650c9935f219ead5b4d5d26e53744bb2280d16605a4c239524` |
| [resultados7D3B/regression_final.log](resultados7D3B/regression_final.log) | Nuevo | 4000 | `88cfb27f749eb3d46545e8c1f8659a993100f4c63e2f7f399475e803004c65e8` |
| [resultados7D3B/regression_final_detail.log](resultados7D3B/regression_final_detail.log) | Nuevo | 18278 | `cdeac038a310b3c3d4a24c4b36bdf0ad1f82c35d6b00a0e0264646ada790b88b` |
| [resultados7D3B/release_final_build.log](resultados7D3B/release_final_build.log) | Nuevo | 1946 | `738fb72f8aae35ff0809527d6c1330d94f392b42d477166be2a0e1cd287b42c2` |
| [resultados7D3B/release_grid.log](resultados7D3B/release_grid.log) | Nuevo | 3818 | `a2fdd2567832c7ce000dfe17f264b92ef7e8bbe2313456d7699b0869454f9854` |
