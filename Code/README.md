# AERIPRISM en C++

## Visualizar un modelo

Después de compilar con `Scripts/build.sh`, ejecuta uno de estos comandos desde la raíz de AERIPRISM:

```bash
./Scripts/run.sh Data/modelo3D_simp.ply --mesh
./Scripts/run.sh Data/modelo3D_simp.ply --cloud
```

`--mesh` abre la superficie triangulada. `--cloud` abre los vértices como puntos y usa el RGB del PLY cuando está disponible. Cada ventana permanece abierta hasta que el usuario la cierra. La ruta del PLY se resuelve desde el directorio de trabajo de quien invoca el script. Si se omite la opción de vista, el ejecutable carga y valida el PLY y muestra el resumen en la terminal.

Las vistas requieren una sesión gráfica con OpenGL. El script de compilación y el ejecutable usan el SDK de Open3D documentado en [AGENTS.md](../AGENTS.md).

## Verificación de la visualización

La preparación de geometría y colores se comprueba con pruebas unitarias que no abren ventanas:

```bash
ctest --test-dir Code/build --output-on-failure -R '^SurfaceVisualizationTest[.]'
```

Para comprobar también el renderizado, activa las pruebas gráficas al compilar y ejecútalas desde una sesión gráfica con OpenGL:

```bash
./Scripts/build.sh -DAERIPRISM_ENABLE_GRAPHICS_TESTS=ON
ctest --test-dir Code/build --output-on-failure -L graphics
```

Estas pruebas renderizan una malla de dos caras y una nube RGB en ventanas ocultas y comprueban los píxeles resultantes.
