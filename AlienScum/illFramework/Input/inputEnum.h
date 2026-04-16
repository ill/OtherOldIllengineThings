#ifndef ILL_INPUT_ENUM_H__
#define ILL_INPUT_ENUM_H__

#include <cstdint>
#include <glm/glm.hpp>

//for the inputs (only include on PC) refactor later
//#include <GLFW/glfw3.h>

namespace illInput {
/**
Enumerates the axis types in a joystick or mouse
*/
enum class Axis {
    AX_VAL,     ///<The raw value, such as mouse position on screen

    AX_X,       ///<X axis
    AX_Y,       ///<Y axis

    AX_X_POS,   ///<X axis in the positive direction
    AX_X_NEG,   ///<X axis in the negative direction
    AX_Y_POS,   ///<Y axis in the positive direction
    AX_Y_NEG,   ///<Y axis in the negative direction
};

/**
A button index on a mouse or joystick
*/
typedef uint8_t Button;

/**
The values that go into the InputBinding device type.
*/
enum class InputType {
    INVALID,
    KEYBOARD_TYPE,          ///<typing on the keyboard, so send all characters, modifiers, arrow keys, etc...
    KEYBOARD,               ///<keys on the keyboard
    MOUSE_BUTTON,           ///<buttons on the mouse
    MOUSE_WHEEL,            ///<wheels on the mouse
    MOUSE_MOTION,           ///<movement of the mouse
    SCREEN_TOUCH,           ///<screen touch location
    SCREEN_DRAG,            ///<screen dragging
    SCREEN_SWIPE,           ///<screen swipe, swipe origin and direction
    DEVICE_ORIENTATION,     ///<a devices orientation matrix, like on a phone
    DEVICE_ACCELERATION,    ///<a devices acceleration direction, like on a phone
    DEVICE_SHAKE,           ///<a device has been shaken
};

//TODO: figure out a place to keep all of the special input types
typedef glm::ivec2 MousePosition;

}

#endif
