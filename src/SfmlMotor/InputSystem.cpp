#include "pch.h"
#include "InputSystem.h"

bool InputSystem::isKeyPressed(int key)
{
    return GetAsyncKeyState(key) & 0x8000;
}

POINT InputSystem::getMousePosition()
{
    POINT mousePos;
    GetCursorPos(&mousePos);
    return mousePos;
}

bool InputSystem::isMouseButtonPressed(int button)
{
    return GetAsyncKeyState(button) & 0x8000;
}