# JMP stubs for Glide 3-exclusive _grXxx@N exports (MSVC stdcall convention)
# Link alongside glide_exports.o when building glide3x.dll

.text
.global __grFinish@0
__grFinish@0:
    jmp _grFinish@0

.section .drectve
.ascii " -export:\"_grFinish@0\""
.text

.global __grGet@12
__grGet@12:
    jmp _grGet@12

.section .drectve
.ascii " -export:\"_grGet@12\""
.text

.global __grGetString@4
__grGetString@4:
    jmp _grGetString@4

.section .drectve
.ascii " -export:\"_grGetString@4\""
.text

.global __grReset@4
__grReset@4:
    jmp _grReset@4

.section .drectve
.ascii " -export:\"_grReset@4\""
.text

.global __grGetProcAddress@4
__grGetProcAddress@4:
    jmp _grGetProcAddress@4

.section .drectve
.ascii " -export:\"_grGetProcAddress@4\""
.text

.global __grEnable@4
__grEnable@4:
    jmp _grEnable@4

.section .drectve
.ascii " -export:\"_grEnable@4\""
.text

.global __grDisable@4
__grDisable@4:
    jmp _grDisable@4

.section .drectve
.ascii " -export:\"_grDisable@4\""
.text

.global __grCoordinateSpace@4
__grCoordinateSpace@4:
    jmp _grCoordinateSpace@4

.section .drectve
.ascii " -export:\"_grCoordinateSpace@4\""
.text

.global __grDepthRange@8
__grDepthRange@8:
    jmp _grDepthRange@8

.section .drectve
.ascii " -export:\"_grDepthRange@8\""
.text

.global __grViewport@16
__grViewport@16:
    jmp _grViewport@16

.section .drectve
.ascii " -export:\"_grViewport@16\""
.text

.global __guGammaCorrectionRGB@12
__guGammaCorrectionRGB@12:
    jmp _guGammaCorrectionRGB@12

.section .drectve
.ascii " -export:\"_guGammaCorrectionRGB@12\""
.text

.global __grTexDownloadTable@8
__grTexDownloadTable@8:
    jmp _grTexDownloadTable_g3@8

.section .drectve
.ascii " -export:\"_grTexDownloadTable@8\""
.text

.global __grSelectContext@4
__grSelectContext@4:
    jmp _grSelectContext@4

.section .drectve
.ascii " -export:\"_grSelectContext@4\""
.text

.global __grQueryResolutions@8
__grQueryResolutions@8:
    jmp _grQueryResolutions@8

.section .drectve
.ascii " -export:\"_grQueryResolutions@8\""
.text

.global __grSstWinClose@4
__grSstWinClose@4:
    jmp _grSstWinClose_g3@4

.section .drectve
.ascii " -export:\"_grSstWinClose@4\""
.text

.global __grVertexLayout@12
__grVertexLayout@12:
    jmp _grVertexLayout@12

.section .drectve
.ascii " -export:\"_grVertexLayout@12\""
.text

.global __grDrawVertexArray@12
__grDrawVertexArray@12:
    jmp _grDrawVertexArray@12

.section .drectve
.ascii " -export:\"_grDrawVertexArray@12\""
.text

.global __grDrawVertexArrayLinear@16
__grDrawVertexArrayLinear@16:
    jmp _grDrawVertexArrayLinear@16

.section .drectve
.ascii " -export:\"_grDrawVertexArrayLinear@16\""
.text

.global __grTexManAddress@4
__grTexManAddress@4:
    jmp _grTexManAddress@4

.section .drectve
.ascii " -export:\"_grTexManAddress@4\""
.text

