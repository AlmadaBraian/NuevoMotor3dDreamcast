cmake_minimum_required(VERSION 3.21)
project(EnlaceNocturno LANGUAGES CXX)

include(CTest)
option(EN_BUILD_EDITOR "Construir la interfaz Qt y el viewport OpenGL" ON)

if(MSVC)
    add_compile_options(/utf-8 /W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(en_scene src/scene/Scene.cpp src/scene/SampleScene.cpp)
target_include_directories(en_scene PUBLIC src)
target_compile_features(en_scene PUBLIC cxx_std_17)

if(BUILD_TESTING)
    add_executable(scene_test tests/SceneTest.cpp)
    target_link_libraries(scene_test PRIVATE en_scene)
    add_test(NAME scene COMMAND scene_test)
endif()

if(EN_BUILD_EDITOR)
    find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets OpenGLWidgets OpenGL)
    add_library(en_import STATIC src/import/Gltf.cpp src/store/Store.cpp)
    target_include_directories(en_import PRIVATE third_party/cgltf)
    target_link_libraries(en_import PUBLIC en_scene PRIVATE Qt6::Gui)
    add_library(en_editor STATIC
        src/editor/Assets.cpp
        src/editor/Projects.cpp
        src/editor/MainWindow.cpp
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
