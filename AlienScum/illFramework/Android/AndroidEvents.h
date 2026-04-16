#ifndef ILL_ANDROID_EVENTS_H_
#define ILL_ANDROID_EVENTS_H_

namespace illAndroid {

enum class EventType {
    FLING,
    FINGER_DOWN,
    FINGER_MOVE,
    FINGER_UP
};
    
struct FlingEvent {
    EventType m_type;

    float m_startPosX;
    float m_startPosY;

    float m_endPosX;
    float m_endPosY;

    float m_velocityX;
    float m_velocityY;
};

struct FingerDownEvent {
    EventType m_type;
    float m_posX;
    float m_posY;
};

struct FingerUpEvent {
    EventType m_type;
    float m_posX;
    float m_posY;
};

struct FingerMoveEvent {
    EventType m_type;
    float m_posX;
    float m_posY;
};

struct RotationEvent {
    EventType m_type;
    float m_rotation[9];
};

union InputEvent {
    EventType m_type;
    FingerDownEvent m_fingerDownEvent;
    FingerUpEvent m_fingerUpEvent;
    FingerMoveEvent m_fingerMoveEvent;
    FlingEvent m_flingEvent;
};
}

#endif
