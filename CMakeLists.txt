cmake_minimum_required(VERSION 3.30)

project(PainterLabs LANGUAGES CXX RC)

if(NOT WIN32 OR NOT MSVC)
    message(FATAL_ERROR "Painter and BMViewer require Windows and the MSVC toolchain.")
endif()

find_package(MFC REQUIRED)
set(CMAKE_MFC_FLAG 2)

add_executable(Painter WIN32
    Painter/Global.cpp
    Painter/MainFrm.cpp
    Painter/PagePropertyDlg.cpp
    Painter/Painter.cpp
    Painter/PainterDoc.cpp
    Painter/PainterView.cpp
    Painter/Savebmp.cpp
    Painter/Shapes.cpp
    Painter/stdafx.cpp
    Painter/Painter.rc
    Painter/Global.h
    Painter/LabResources.h
    Painter/MainFrm.h
    Painter/PagePropertyDlg.h
    Painter/Painter.h
    Painter/PainterDoc.h
    Painter/PainterView.h
    Painter/resource.h
    Painter/Savebmp.h
    Painter/Shapes.h
    Painter/stdafx.h
    Painter/targetver.h
)
target_include_directories(Painter PRIVATE Painter)
target_compile_definitions(Painter PRIVATE _AFXDLL UNICODE _UNICODE)

add_executable(BMViewer WIN32
    BMViewer/BMViewer/BMViewer.cpp
    BMViewer/BMViewer/BMViewerDoc.cpp
    BMViewer/BMViewer/BMViewerView.cpp
    BMViewer/BMViewer/BrightContDlg.cpp
    BMViewer/BMViewer/ChildFrm.cpp
    BMViewer/BMViewer/DeNoiseDlg.cpp
    BMViewer/BMViewer/Filter.cpp
    BMViewer/BMViewer/HistDlg.cpp
    BMViewer/BMViewer/HistView.cpp
    BMViewer/BMViewer/MainFrm.cpp
    BMViewer/BMViewer/Raster.cpp
    BMViewer/BMViewer/stdafx.cpp
    BMViewer/BMViewer/BMViewer.rc
    BMViewer/BMViewer/BMViewer.h
    BMViewer/BMViewer/BMViewerDoc.h
    BMViewer/BMViewer/BMViewerView.h
    BMViewer/BMViewer/BrightContDlg.h
    BMViewer/BMViewer/ChildFrm.h
    BMViewer/BMViewer/DeNoiseDlg.h
    BMViewer/BMViewer/Filter.h
    BMViewer/BMViewer/HistDlg.h
    BMViewer/BMViewer/HistView.h
    BMViewer/BMViewer/MainFrm.h
    BMViewer/BMViewer/Raster.h
    BMViewer/BMViewer/Resource.h
    BMViewer/BMViewer/stdafx.h
    BMViewer/BMViewer/targetver.h
)
target_compile_definitions(BMViewer PRIVATE _AFXDLL UNICODE _UNICODE)

include(CTest)
if(BUILD_TESTING)
    add_executable(BMViewerTests
        BMViewer/RasterTests.cpp
        BMViewer/BMViewer/Raster.cpp
        BMViewer/BMViewer/stdafx.cpp
    )
    target_include_directories(BMViewerTests PRIVATE BMViewer)
    target_compile_definitions(BMViewerTests PRIVATE _AFXDLL UNICODE _UNICODE)
    add_test(NAME BMViewerRasterTests COMMAND BMViewerTests)
endif()