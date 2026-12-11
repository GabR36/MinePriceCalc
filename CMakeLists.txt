cmake_minimum_required(VERSION 3.16)
project(MinePriceCalc VERSION 1.0.0
    DESCRIPTION "Production cost calculator for Minecraft items"
    HOMEPAGE_URL "https://github.com/GabR36/MinePriceCalc"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

set(SOURCES
    main.cpp
    database.cpp
    mainwindow.cpp
    itemswidget.cpp


    techniqueswidget.cpp
    sessionswidget.cpp
    calculatorwidget.cpp
    selllistwidget.cpp
)

set(HEADERS
    models.h
    database.h
    mainwindow.h
    itemswidget.h


    techniqueswidget.h
    sessionswidget.h
    calculatorwidget.h
    selllistwidget.h
)

add_executable(minepricecalc ${SOURCES} ${HEADERS}
    migrations/migration001createtables.cpp
    migrations/migration002importitems.cpp
    migrations/migration001createtables.h
    migrations/migration002importitems.h
    resources.qrc
)

if(WIN32)
    target_sources(minepricecalc PRIVATE packaging/windows/minepricecalc.rc)
    set_target_properties(minepricecalc PROPERTIES WIN32_EXECUTABLE ON)
endif()

target_link_libraries(minepricecalc
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
)

# ---------------------------------------------------------------------------
# Install
# ---------------------------------------------------------------------------
include(GNUInstallDirs)
set(CMAKE_INSTALL_DEFAULT_DIRECTORY_PERMISSIONS
    OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

install(TARGETS minepricecalc
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(UNIX AND NOT APPLE)
    install(FILES packaging/linux/minepricecalc.desktop
        DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES packaging/linux/minepricecalc.svg
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
    install(FILES packaging/linux/minepricecalc.png
        DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps)
    install(FILES LICENSE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/minepricecalc)
endif()

if(WIN32)
    # Copies the Qt DLLs and plugins (incl. the SQLite driver) next to the exe
    qt_generate_deploy_app_script(
        TARGET minepricecalc
        OUTPUT_SCRIPT deploy_script
        NO_UNSUPPORTED_PLATFORM_ERROR
    )
    install(SCRIPT ${deploy_script})
endif()

# ---------------------------------------------------------------------------
# Packaging (cpack)
# ---------------------------------------------------------------------------
set(CPACK_PACKAGE_NAME "minepricecalc")
set(CPACK_PACKAGE_VENDOR "MinePriceCalc")
set(CPACK_PACKAGE_CONTACT "Gabriel B. Chuede")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_DESCRIPTION}")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "MinePriceCalc")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_EXECUTABLES "minepricecalc" "MinePriceCalc")
set(CPACK_STRIP_FILES ON)

# Debian / Ubuntu / Mint
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_SECTION "games")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
# set(CPACK_DEBIAN_PACKAGE_DEPENDS "libqt6sql6-sqlite")

# Fedora / RHEL / openSUSE
set(CPACK_RPM_FILE_NAME RPM-DEFAULT)
set(CPACK_RPM_PACKAGE_LICENSE "GPL-3.0-or-later")
set(CPACK_RPM_PACKAGE_GROUP "Amusements/Games")
set(CPACK_RPM_PACKAGE_URL "${PROJECT_HOMEPAGE_URL}")
set(CPACK_RPM_PACKAGE_AUTOREQ ON)

# Windows (NSIS)
set(CPACK_NSIS_DISPLAY_NAME "MinePriceCalc")
set(CPACK_NSIS_PACKAGE_NAME "MinePriceCalc")
set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/minepricecalc.ico")
set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/packaging/windows/minepricecalc.ico")
set(CPACK_NSIS_INSTALLED_ICON_NAME "bin\\\\minepricecalc.exe")
set(CPACK_NSIS_URL_INFO_ABOUT "${PROJECT_HOMEPAGE_URL}")
set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL ON)
set(CPACK_NSIS_MODIFY_PATH OFF)
set(CPACK_NSIS_CREATE_ICONS_EXTRA
    "CreateShortCut '$DESKTOP\\\\MinePriceCalc.lnk' '$INSTDIR\\\\bin\\\\minepricecalc.exe'")
set(CPACK_NSIS_DELETE_ICONS_EXTRA
    "Delete '$DESKTOP\\\\MinePriceCalc.lnk'")

if(WIN32)
    set(CPACK_GENERATOR "NSIS;ZIP")
else()
    set(CPACK_GENERATOR "TGZ")
endif()

include(CPack)
