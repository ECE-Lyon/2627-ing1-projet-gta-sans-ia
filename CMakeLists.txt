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

# Modules utilisés. Des bibliothèques leur manquent sur les ordinateurs des étudiants : FreeType (pour
# allegro_ttf, partout) et libpng (pour lire les PNG, sur Mac et Windows). Elles sont compilées ci-dessous.
set(ALLEGRO_MODULES allegro allegro_font allegro_ttf allegro_primitives allegro_image)
if (APPLE)
    list(APPEND ALLEGRO_MODULES allegro_main)   # obligatoire sur macOS
endif ()

# Télécharge et compile Allegro pendant la configuration, une seule fois,
# pour que CLion trouve les en-têtes immédiatement.
# (Un ancien Allegro, compilé sans le module TTF ou sans libpng, est recompilé automatiquement :
#  le fichier png-ok marque un Allegro compilé avec la version actuelle de ce fichier.)
if (NOT EXISTS "${ALLEGRO_PREFIX}/include/allegro5/allegro_ttf.h" OR NOT EXISTS "${ALLEGRO_PREFIX}/png-ok")
    include(FetchContent)

    # Allegro lit les images PNG (sprites, monuments...) avec la bibliothèque libpng. Elle manque sur
    # beaucoup de Mac, et sous Windows son remplaçant (GDI+) n'est pas trouvé avec MinGW : sans elle,
    # aucune image ne se charge. On la télécharge et on la compile ici, avant Allegro, avec zlib
    # (dont libpng a besoin) sous Windows ; macOS fournit déjà zlib. Linux a libpng : rien à faire.
    set(_options_png "")
    if (APPLE OR WIN32)
        set(_options_zlib "")
        if (WIN32)
            set(ZLIB_TAG "1.3.1")
            set(ZLIB_PREFIX "${CMAKE_BINARY_DIR}/zlib-${ZLIB_TAG}")
            FetchContent_Declare(zlib_src
                    URL https://github.com/madler/zlib/archive/refs/tags/v${ZLIB_TAG}.tar.gz
                    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
                    SOURCE_SUBDIR pas_de_sous_projet)   # télécharge seulement
            FetchContent_MakeAvailable(zlib_src)
            set(_build_zlib "${CMAKE_BINARY_DIR}/zlib-build-${ZLIB_TAG}")
            execute_process(
                    COMMAND ${CMAKE_COMMAND} -S ${zlib_src_SOURCE_DIR} -B ${_build_zlib}
                    -G ${CMAKE_GENERATOR}
                    -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
                    -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
                    -DCMAKE_BUILD_TYPE=Release
                    -DCMAKE_INSTALL_PREFIX=${ZLIB_PREFIX}
                    -DZLIB_BUILD_EXAMPLES=OFF
                    RESULT_VARIABLE _res)
            if (_res EQUAL 0)
                execute_process(COMMAND ${CMAKE_COMMAND} --build ${_build_zlib} --target install --parallel
                        RESULT_VARIABLE _res)
            endif ()
            # La version « statique » de zlib (sans DLL à livrer avec le jeu)
            file(GLOB _zlib_statique "${ZLIB_PREFIX}/lib/libzlibstatic.a" "${ZLIB_PREFIX}/lib/zlibstatic.lib")
            if (NOT _res EQUAL 0 OR NOT _zlib_statique)
                message(FATAL_ERROR "La compilation de zlib a échoué : voir les messages ci-dessus.")
            endif ()
            list(GET _zlib_statique 0 _zlib_statique)
            set(_options_zlib -DZLIB_INCLUDE_DIR=${ZLIB_PREFIX}/include -DZLIB_LIBRARY=${_zlib_statique})
        endif ()

        set(PNG_TAG "1.6.59")
        set(PNG_PREFIX "${CMAKE_BINARY_DIR}/libpng-${PNG_TAG}")
        FetchContent_Declare(libpng_src
                URL https://github.com/pnggroup/libpng/archive/refs/tags/v${PNG_TAG}.tar.gz
                DOWNLOAD_EXTRACT_TIMESTAMP TRUE
                SOURCE_SUBDIR pas_de_sous_projet)   # télécharge seulement
        FetchContent_MakeAvailable(libpng_src)
        set(_build_png "${CMAKE_BINARY_DIR}/libpng-build-${PNG_TAG}")
        execute_process(
                COMMAND ${CMAKE_COMMAND} -S ${libpng_src_SOURCE_DIR} -B ${_build_png}
                -G ${CMAKE_GENERATOR}
                -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
                -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
                -DCMAKE_BUILD_TYPE=Release
                -DCMAKE_INSTALL_PREFIX=${PNG_PREFIX}
                -DCMAKE_POSITION_INDEPENDENT_CODE=ON
                -DPNG_SHARED=OFF -DPNG_STATIC=ON -DPNG_FRAMEWORK=OFF -DPNG_TESTS=OFF -DPNG_TOOLS=OFF
                ${_options_zlib}
                RESULT_VARIABLE _res)
        if (_res EQUAL 0)
            execute_process(COMMAND ${CMAKE_COMMAND} --build ${_build_png} --target install --parallel
                    RESULT_VARIABLE _res)
        endif ()
        if (NOT _res EQUAL 0)
            message(FATAL_ERROR "La compilation de libpng a échoué : voir les messages ci-dessus.")
        endif ()
        # Pour qu'Allegro utilise CETTE libpng (et pas une autre, ou aucune)
        set(_options_png -DPNG_PNG_INCLUDE_DIR=${PNG_PREFIX}/include
                         -DPNG_LIBRARY_RELEASE=${PNG_PREFIX}/lib/libpng16.a
                         ${_options_zlib})
    endif ()
    # Le module TTF d'Allegro lit les polices .ttf avec la bibliothèque FreeType, absente des ordinateurs
    # des étudiants (Windows, Mac et Linux). On la télécharge et on la compile ici, avant Allegro,
    # sans ses options (zlib, PNG, HarfBuzz...) dont le jeu n'a pas besoin.
    set(FT_TAG "2-14-3")
    set(FT_PREFIX "${CMAKE_BINARY_DIR}/freetype-${FT_TAG}")
    FetchContent_Declare(freetype_src
            URL https://github.com/freetype/freetype/archive/refs/tags/VER-${FT_TAG}.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
            SOURCE_SUBDIR pas_de_sous_projet)   # télécharge seulement
    FetchContent_MakeAvailable(freetype_src)
    set(_build_ft "${CMAKE_BINARY_DIR}/freetype-build-${FT_TAG}")
    execute_process(
            COMMAND ${CMAKE_COMMAND} -S ${freetype_src_SOURCE_DIR} -B ${_build_ft}
            -G ${CMAKE_GENERATOR}
            -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
            -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
            -DCMAKE_BUILD_TYPE=Release
            -DCMAKE_INSTALL_PREFIX=${FT_PREFIX}
            -DCMAKE_POSITION_INDEPENDENT_CODE=ON
            -DBUILD_SHARED_LIBS=OFF
            -DFT_DISABLE_ZLIB=ON -DFT_DISABLE_BZIP2=ON -DFT_DISABLE_PNG=ON
            -DFT_DISABLE_HARFBUZZ=ON -DFT_DISABLE_BROTLI=ON
            RESULT_VARIABLE _res)
    if (_res EQUAL 0)
        execute_process(COMMAND ${CMAKE_COMMAND} --build ${_build_ft} --target install --parallel
                RESULT_VARIABLE _res)
    endif ()
    if (NOT _res EQUAL 0)
        message(FATAL_ERROR "La compilation de FreeType a échoué : voir les messages ci-dessus.")
    endif ()
    # Pour qu'Allegro utilise CETTE FreeType (et pas une autre, ou aucune)
    set(_options_freetype -DFREETYPE_LIBRARY=${FT_PREFIX}/lib/libfreetype.a
                          -DFREETYPE_INCLUDE_DIR_ft2build=${FT_PREFIX}/include/freetype2
                          -DFREETYPE_INCLUDE_DIR_freetype2=${FT_PREFIX}/include/freetype2)

    FetchContent_Declare(allegro_src
            URL https://github.com/liballeg/allegro5/archive/refs/tags/${ALLEGRO_TAG}.tar.gz
            DOWNLOAD_EXTRACT_TIMESTAMP TRUE
            SOURCE_SUBDIR pas_de_sous_projet)   # télécharge seulement, sans add_subdirectory
    FetchContent_MakeAvailable(allegro_src)

    message(STATUS "Compilation d'Allegro ${ALLEGRO_TAG} (première fois : quelques minutes)…")
    set(_build "${CMAKE_BINARY_DIR}/allegro-build-${ALLEGRO_TAG}-ttf-png")
    execute_process(
            COMMAND ${CMAKE_COMMAND} -S ${allegro_src_SOURCE_DIR} -B ${_build}
            -G ${CMAKE_GENERATOR}
            -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
            -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
            -DCMAKE_BUILD_TYPE=Release
            -DCMAKE_INSTALL_PREFIX=${ALLEGRO_PREFIX}
            -DWANT_EXAMPLES=OFF -DWANT_DEMO=OFF -DWANT_TESTS=OFF -DWANT_DOCS=OFF
            ${_options_png}
            ${_options_freetype}
            RESULT_VARIABLE _res)
    if (_res EQUAL 0)
        execute_process(
                COMMAND ${CMAKE_COMMAND} --build ${_build} --target install --parallel
                RESULT_VARIABLE _res)
    endif ()
    if (NOT _res EQUAL 0)
        message(FATAL_ERROR "La compilation d'Allegro a échoué : voir les messages ci-dessus.")
    endif ()
    file(WRITE "${ALLEGRO_PREFIX}/png-ok" "Allegro compilé avec FreeType et libpng\n")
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
