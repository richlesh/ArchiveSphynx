cmake_minimum_required(VERSION 3.21)
project(ArchiveSphynx VERSION 2.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOUIC_SEARCH_PATHS ${CMAKE_CURRENT_SOURCE_DIR}/ui)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)
find_package(Qt6 OPTIONAL_COMPONENTS Test) # only needed for the unit tests
if(APPLE)
  list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/libarchive" "/usr/local/opt/libarchive")
endif()
find_package(LibArchive REQUIRED)

set(SOURCES
  src/main.cpp
  src/MainWindow.cpp
  src/ArchiveTreeView.cpp
  src/BouncingProgressBar.cpp
  src/SettingsDialog.cpp
  src/LicenseDialog.cpp
  src/SplashScreen.cpp
  src/AboutDialog.cpp
  src/ArchiveManager.cpp
  src/Settings.cpp
  src/LicenseValidator.cpp
  src/License.cpp
  src/Utilities.cpp
  src/ArchiveCli.cpp
  src/SecurityDialogs.cpp
)

set(HEADERS
  src/MainWindow.h
  src/ArchiveTreeView.h
  src/BouncingProgressBar.h
  src/SettingsDialog.h
  src/LicenseDialog.h
  src/SplashScreen.h
  src/AboutDialog.h
  src/ArchiveManager.h
  src/Settings.h
  src/LicenseValidator.h
  src/License.h
  src/Utilities.h
  src/ArchiveCli.h
  src/SecurityDialogs.h
)

set(UI_FILES
  ui/MainWindow.ui
  ui/SettingsDialog.ui
  ui/LicenseDialog.ui
  ui/AboutDialog.ui
)

set(RESOURCES
  resources/resources.qrc
)

# Encryption, split volumes and integrity logic: QtCore + libarchive only, shared with the tests.
add_library(archivesphynx_core STATIC src/ArchiveSecurity.cpp src/ArchiveSecurity.h)
target_include_directories(archivesphynx_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src ${LibArchive_INCLUDE_DIRS})
target_link_libraries(archivesphynx_core PUBLIC Qt6::Core ${LibArchive_LIBRARIES})

qt_add_executable(ArchiveSphynx
  ${SOURCES}
  ${HEADERS}
  ${UI_FILES}
  ${RESOURCES}
)

target_compile_definitions(ArchiveSphynx PRIVATE APP_VERSION="${PROJECT_VERSION}")
target_include_directories(ArchiveSphynx PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src ${LibArchive_INCLUDE_DIRS})
target_link_libraries(ArchiveSphynx PRIVATE archivesphynx_core Qt6::Widgets Qt6::Core Qt6::Gui ${LibArchive_LIBRARIES})

# Tests: ctest --test-dir <build> --output-on-failure
enable_testing()
if(TARGET Qt6::Test)
  add_executable(test_security tests/test_security.cpp src/ArchiveManager.cpp src/ArchiveManager.h)
  target_link_libraries(test_security PRIVATE archivesphynx_core Qt6::Test)
  add_test(NAME security_core COMMAND test_security)
endif()
add_test(NAME cli_roundtrip COMMAND ${CMAKE_COMMAND} -DAPP=$<TARGET_FILE:ArchiveSphynx>
         -DWORK=${CMAKE_BINARY_DIR}/cli_test -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_roundtrip.cmake)

set_target_properties(ArchiveSphynx PROPERTIES
  MACOSX_BUNDLE TRUE
  MACOSX_BUNDLE_ICON_FILE app_icon
  MACOSX_BUNDLE_BUNDLE_NAME "ArchiveSphynx"
  MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
  MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  WIN32_EXECUTABLE TRUE
)

set(APP_ICON "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/app_icon.icns")
set(DOC_ICON_7ZIP "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/doc_icon_7zip.icns")
set(DOC_ICON_ZIP "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/doc_icon_zip.icns")
set(DOC_ICON_TAR "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/doc_icon_tar.icns")
set_source_files_properties(${APP_ICON} ${DOC_ICON_7ZIP} ${DOC_ICON_ZIP} ${DOC_ICON_TAR}
  PROPERTIES MACOSX_PACKAGE_LOCATION "Resources")
target_sources(ArchiveSphynx PRIVATE ${APP_ICON} ${DOC_ICON_7ZIP} ${DOC_ICON_ZIP} ${DOC_ICON_TAR})

if(WIN32)
  target_sources(ArchiveSphynx PRIVATE resources/app_icon.rc)
endif()

if(UNIX AND NOT APPLE)
  install(TARGETS ArchiveSphynx RUNTIME DESTINATION bin)
  install(FILES resources/archivesphynx.desktop DESTINATION share/applications)
  install(FILES resources/archivesphynx-mime.xml DESTINATION share/mime/packages)
  install(FILES resources/icons/doc_icon_7zip.png DESTINATION share/icons/hicolor/256x256/mimetypes RENAME archivesphynx-doc-7zip.png)
  install(FILES resources/icons/doc_icon_zip.png DESTINATION share/icons/hicolor/256x256/mimetypes RENAME archivesphynx-doc-zip.png)
  install(FILES resources/icons/doc_icon_tar.png DESTINATION share/icons/hicolor/256x256/mimetypes RENAME archivesphynx-doc-tar.png)
  install(FILES resources/icons/app_icon.png DESTINATION share/icons/hicolor/256x256/apps RENAME archivesphynx.png)
endif()
