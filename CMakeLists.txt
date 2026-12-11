cmake_minimum_required(VERSION 3.24)
project(viceCircuit C CXX)   # CXX : une partie d'Allegro est en C++

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Sous Windows, Allegro demande un MinGW récent (MinGW-w64, celui fourni avec CLion).
# L'ancien « MinGW » (souvent installé dans C:\MinGW, avec GCC 6) n'a pas DirectInput :
# Allegro ne peut pas s'y compiler. On le détecte tout de suite, avec un message clair.
if (WIN32 AND MINGW)
    include(CheckIncludeFiles)
    check_include_files("windows.h;dinput.h" COMPILATEUR_A_DIRECTINPUT)
    if (NOT COMPILATEUR_A_DIRECTINPUT)
        message(FATAL_ERROR "Compilateur trop ancien pour Allegro : ${CMAKE_C_COMPILER}\n"
                "Dans CLion : File > Settings > Build, Execution, Deployment > Toolchains, "
                "choisissez le MinGW fourni avec CLion (Toolset : Bundled MinGW) et remontez-le en premier "
                "(fleche vers le haut). Puis supprimez le dossier cmake-build-debug et rechargez CMake "
                "(File > Reload CMake Project).")
    endif ()
endif ()

# ---------------------------------------------------------------------------
# Allegro 5 : téléchargé et compilé automatiquement, sur tous les ordinateurs.
# Pas besoin de l'installer : il faut seulement Internet au PREMIER chargement du projet.
# ---------------------------------------------------------------------------
set(ALLEGRO_TAG "5.2.11.3")
set(ALLEGRO_PREFIX "${CMAKE_BINARY_DIR}/allegro-${ALLEGRO_TAG}")

# Modules utilisés. Ils n'ont besoin d'aucune autre bibliothèque (pas de TTF, qui demanderait FreeType :
# les polices du jeu sont donc des images, voir assets/polices/).
set(ALLEGRO_MODULES allegro allegro_font allegro_primitives allegro_image)
if (APPLE)
    list(APPEND ALLEGRO_MODULES allegro_main)   # obligatoire sur macOS
endif ()

# Télécharge et compile Allegro pendant la configuration, une seule fois,
# pour que CLion trouve les en-têtes immédiatement.
if (NOT EXISTS "${ALLEGRO_PREFIX}/include/allegro5/allegro.h")
    include(FetchContent)
    FetchContent_Declare(allegro_src
            URL https://github.com/liballeg/allegro5/archive/refs/tags/${ALLEGRO_TAG}.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
            SOURCE_SUBDIR pas_de_sous_projet)   # télécharge seulement, sans add_subdirectory
    FetchContent_MakeAvailable(allegro_src)

    message(STATUS "Compilation d'Allegro ${ALLEGRO_TAG} (première fois : quelques minutes)…")
    set(_build "${CMAKE_BINARY_DIR}/allegro-build-${ALLEGRO_TAG}")
    execute_process(
            COMMAND ${CMAKE_COMMAND} -S ${allegro_src_SOURCE_DIR} -B ${_build}
            -G ${CMAKE_GENERATOR}
            -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
            -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
            -DCMAKE_BUILD_TYPE=Release
            -DCMAKE_INSTALL_PREFIX=${ALLEGRO_PREFIX}
            -DWANT_EXAMPLES=OFF -DWANT_DEMO=OFF -DWANT_TESTS=OFF -DWANT_DOCS=OFF
            RESULT_VARIABLE _res)
    if (_res EQUAL 0)
        execute_process(
                COMMAND ${CMAKE_COMMAND} --build ${_build} --target install --parallel
                RESULT_VARIABLE _res)
    endif ()
    if (NOT _res EQUAL 0)
        message(FATAL_ERROR "La compilation d'Allegro a échoué : voir les messages ci-dessus.")
    endif ()
endif ()

# Cibles importées : allegro5::allegro, allegro5::allegro_font, etc.
foreach (m IN LISTS ALLEGRO_MODULES)
    add_library(allegro5::${m} SHARED IMPORTED)
    if (WIN32)
        set_target_properties(allegro5::${m} PROPERTIES
                IMPORTED_IMPLIB   ${ALLEGRO_PREFIX}/lib/lib${m}.dll.a
                IMPORTED_LOCATION ${ALLEGRO_PREFIX}/bin/${m}-5.2.dll)
    else ()
        set_target_properties(allegro5::${m} PROPERTIES
                IMPORTED_LOCATION ${ALLEGRO_PREFIX}/lib/lib${m}${CMAKE_SHARED_LIBRARY_SUFFIX})
    endif ()
    set_target_properties(allegro5::${m} PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES ${ALLEGRO_PREFIX}/include)
    list(APPEND ALLEGRO_TARGETS allegro5::${m})
endforeach ()

# ---------------------------------------------------------------------------
# Les fichiers sources : tous les .c de logique/ et de moteur/ sont pris automatiquement.
# Après avoir récupéré un nouveau fichier .c (par exemple dans une PR de Claude),
# rechargez CMake dans CLion : File -> Reload CMake Project.
# ---------------------------------------------------------------------------
file(GLOB SOURCES_LOGIQUE CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/logique/*.c)
file(GLOB SOURCES_MOTEUR  CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/moteur/*.c)

# ---------------------------------------------------------------------------
# Le jeu
# ---------------------------------------------------------------------------
add_executable(viceCircuit main.c ${SOURCES_MOTEUR} ${SOURCES_LOGIQUE})
target_include_directories(viceCircuit PRIVATE logique moteur)
target_link_libraries(viceCircuit PRIVATE ${ALLEGRO_TARGETS})
target_compile_options(viceCircuit PRIVATE -Wall -Wextra)
# Chemin complet du dossier assets/ : le jeu trouve ses polices et images quel que soit
# le dossier depuis lequel il est lancé.
target_compile_definitions(viceCircuit PRIVATE DOSSIER_ASSETS="${CMAKE_SOURCE_DIR}/assets/")
if (UNIX AND NOT APPLE)
    target_link_libraries(viceCircuit PRIVATE m)   # bibliothèque mathématique (cos, sin...) sous Linux
endif ()

if (WIN32)
    # Copie les DLL d'Allegro à côté de l'exe
    add_custom_command(TARGET viceCircuit POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:viceCircuit> $<TARGET_FILE_DIR:viceCircuit>
            COMMAND_EXPAND_LISTS)
else ()
    # Permet de trouver les .dylib / .so au lancement
    set_target_properties(viceCircuit PROPERTIES BUILD_RPATH ${ALLEGRO_PREFIX}/lib)
endif ()

# ---------------------------------------------------------------------------
# Les tests : un programme par fichier tests/test_*.c, avec la logique SEULEMENT (pas d'Allegro).
# Dans CLion, choisissez par exemple la configuration "test_carte" en haut à droite, puis Run.
# ---------------------------------------------------------------------------
enable_testing()
file(GLOB FICHIERS_TESTS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tests/test_*.c)
foreach (FICHIER_TEST ${FICHIERS_TESTS})
    get_filename_component(NOM_TEST ${FICHIER_TEST} NAME_WE)
    add_executable(${NOM_TEST} ${FICHIER_TEST} ${SOURCES_LOGIQUE})
    target_include_directories(${NOM_TEST} PRIVATE logique tests)
    target_compile_options(${NOM_TEST} PRIVATE -Wall -Wextra)
    if (UNIX AND NOT APPLE)
        target_link_libraries(${NOM_TEST} PRIVATE m)
    endif ()
    add_test(NAME ${NOM_TEST} COMMAND ${NOM_TEST})
endforeach ()
