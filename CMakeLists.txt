cmake_minimum_required(VERSION 3.21)
project(EnlaceNocturno LANGUAGES CXX)

include(CTest)
option(EN_BUILD_EDITOR "Construir la interfaz Qt y el viewport OpenGL" ON)

if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(en_scene src/scene/Spatial.cpp src/scene/Scene.cpp src/scene/SampleScene.cpp)
target_include_directories(en_scene PUBLIC src)
target_compile_features(en_scene PUBLIC cxx_std_17)

if(BUILD_TESTING)
    add_executable(scene_test tests/SceneTest.cpp)
    target_link_libraries(scene_test PRIVATE en_scene)
    add_test(NAME scene COMMAND scene_test)
    add_executable(spatial_test tests/SpatialTest.cpp)
    target_link_libraries(spatial_test PRIVATE en_scene)
    add_test(NAME spatial COMMAND spatial_test)
endif()

if(EN_BUILD_EDITOR)
    find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets OpenGLWidgets OpenGL)
    add_library(en_import STATIC src/import/Gltf.cpp src/store/Store.cpp src/store/SceneCodec.cpp)
    target_include_directories(en_import PRIVATE third_party/cgltf)
    target_link_libraries(en_import PUBLIC en_scene PRIVATE Qt6::Gui)
    add_library(en_editor STATIC
        src/editor/Assets.cpp
        src/editor/Projects.cpp
        src/editor/Scenes.cpp
        src/editor/MainWindow.cpp
        src/editor/Surfaces.cpp
        src/editor/Sketch.cpp
        src/editor/Hierarchy.cpp
        src/editor/Entities.cpp
        src/editor/Viewport.cpp
        src/editor/Geometry.cpp
        src/editor/EditorCamera.cpp
        src/editor/Manipulator.cpp
    )
    set_target_properties(en_editor PROPERTIES AUTOMOC ON)
    target_link_libraries(en_editor PUBLIC en_scene en_import Qt6::Widgets Qt6::OpenGLWidgets Qt6::OpenGL)

    add_executable(EnlaceNocturnoEditor WIN32 src/editor/main.cpp)
    target_link_libraries(EnlaceNocturnoEditor PRIVATE en_editor)

    if(BUILD_TESTING)
        add_executable(manipulation_test tests/ManipulationTest.cpp)
        target_link_libraries(manipulation_test PRIVATE en_editor)
        add_test(NAME manipulation COMMAND manipulation_test)

        find_package(Qt6 6.4 REQUIRED COMPONENTS Test)
        add_executable(sketch_test tests/SketchTest.cpp)
        target_link_libraries(sketch_test PRIVATE en_editor Qt6::Test)
        add_test(NAME sketch COMMAND sketch_test)
        set_tests_properties(sketch PROPERTIES TIMEOUT 90)
        add_executable(surface_ui_test tests/SurfaceUiTest.cpp)
        target_link_libraries(surface_ui_test PRIVATE en_editor Qt6::Test)
        add_test(NAME surface_ui COMMAND surface_ui_test)
        set_tests_properties(surface_ui PROPERTIES TIMEOUT 45)
        add_executable(editor_test tests/EditorTest.cpp)
        target_link_libraries(editor_test PRIVATE en_editor Qt6::Test)
        add_test(NAME editor COMMAND editor_test)
        add_executable(entities_test tests/EntitiesTest.cpp)
        target_link_libraries(entities_test PRIVATE en_editor Qt6::Test)
        add_test(NAME entities COMMAND entities_test)
        add_executable(assets_test tests/AssetsTest.cpp)
        target_link_libraries(assets_test PRIVATE en_editor Qt6::Test)
        add_test(NAME assets COMMAND assets_test)
        add_executable(project_ui_test tests/ProjectUiTest.cpp)
        target_link_libraries(project_ui_test PRIVATE en_editor Qt6::Test)
        add_test(NAME project_ui COMMAND project_ui_test)
        add_executable(scene_ui_test tests/SceneUiTest.cpp)
        target_link_libraries(scene_ui_test PRIVATE en_editor Qt6::Test)
        add_test(NAME scene_ui COMMAND scene_ui_test)
        set_tests_properties(scene_ui PROPERTIES TIMEOUT 60)
        add_executable(scene_store_test tests/SceneStoreTest.cpp)
        target_compile_definitions(scene_store_test PRIVATE MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/models")
        target_link_libraries(scene_store_test PRIVATE en_import Qt6::Gui)
        add_test(NAME scene_store COMMAND scene_store_test)
        add_executable(space_store_test tests/SpaceStoreTest.cpp)
        target_link_libraries(space_store_test PRIVATE en_import Qt6::Gui psapi)
        add_test(NAME space_store COMMAND space_store_test)
        add_executable(persistence_bench tests/PersistenceBench.cpp)
        target_compile_definitions(persistence_bench PRIVATE MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/models")
        target_link_libraries(persistence_bench PRIVATE en_import Qt6::Gui psapi)
        add_executable(process_test tests/ProcessTest.cpp)
        target_compile_definitions(process_test PRIVATE MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/models")
        target_link_libraries(process_test PRIVATE en_import Qt6::Gui)
        add_test(NAME process_integrity COMMAND process_test)
        set_tests_properties(process_integrity PROPERTIES TIMEOUT 900 RUN_SERIAL TRUE)
        add_executable(evidence_test tests/EvidenceTest.cpp)
        target_compile_definitions(evidence_test PRIVATE MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/models")
        target_link_libraries(evidence_test PRIVATE en_import Qt6::Gui)
        add_test(NAME evidence COMMAND evidence_test)
        add_executable(ui_bench tests/UiBench.cpp)
        target_link_libraries(ui_bench PRIVATE en_editor Qt6::Test psapi)
        add_executable(integrity_test tests/IntegrityTest.cpp)
        target_link_libraries(integrity_test PRIVATE en_import Qt6::Gui)
        add_test(NAME integrity COMMAND integrity_test)
        add_executable(store_test tests/StoreTest.cpp)
        target_compile_definitions(store_test PRIVATE MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/models")
        target_link_libraries(store_test PRIVATE en_import Qt6::Gui)
        add_test(NAME persistence COMMAND store_test)
        add_executable(import_test tests/ImportTest.cpp)
        target_compile_definitions(import_test PRIVATE MODELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/models")
        target_link_libraries(import_test PRIVATE en_editor Qt6::Test)
        add_test(NAME import_model COMMAND import_test)
        set_tests_properties(editor entities assets import_model PROPERTIES TIMEOUT 45)
    endif()
endif()

add_library(en_grid src/grid/Grid.cpp src/grid/Model.cpp src/grid/Contracts.cpp
    src/grid/Precision.cpp src/grid/Preparation.cpp)
target_link_libraries(en_grid PUBLIC en_scene)
target_include_directories(en_grid PUBLIC src)
target_compile_features(en_grid PUBLIC cxx_std_17)

if(BUILD_TESTING)
    add_executable(grid_test tests/GridTest.cpp)
    target_link_libraries(grid_test PRIVATE en_grid)
    add_test(NAME grid_foundations COMMAND grid_test)

    add_executable(grid_contracts_test tests/GridContractsTest.cpp)
    target_link_libraries(grid_contracts_test PRIVATE en_grid)
    add_test(NAME grid_contracts COMMAND grid_contracts_test)

    add_executable(grid_review_test tests/GridReviewTest.cpp)
    target_link_libraries(grid_review_test PRIVATE en_grid)
    add_test(NAME grid_review COMMAND grid_review_test)

    add_executable(grid_precision_test tests/GridPrecisionTest.cpp)
    target_link_libraries(grid_precision_test PRIVATE en_grid)
    add_test(NAME grid_precision COMMAND grid_precision_test)

    if(WIN32)
        add_executable(grid_bench tests/GridBench.cpp)
        target_link_libraries(grid_bench PRIVATE en_grid psapi)
    endif()
endif()
