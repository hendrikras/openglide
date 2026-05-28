#!/bin/bash
# Test script for MiniGL passthrough
echo "Testing MiniGL port handler initialization..."

# Initialize MiniGL
MiniGL_Initialize()

# Test dispatching a few functions
MiniGL_Dispatch(0)    # MINIGL_wglCreateContext
MiniGL_Dispatch(16)   # MINIGL_glClear
MiniGL_Dispatch(64)   # MINIGL_glBegin
MiniGL_Dispatch(99)   # MINIGL_glTexImage2D
MiniGL_Dispatch(128)  # MINIGL_glGetString

echo "MiniGL test completed."
