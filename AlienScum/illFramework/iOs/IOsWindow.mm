#import <CoreMotion/CoreMotion.h>

#include "../Logging/logging.h"

#include "../Input/InputManager.h"
#include "../Input/inputEnum.h"
#include "../Input/InputBinding.h"

#include "IOsWindow.h"
#include "../Util/osDef.h"

#include <glm/glm.hpp>
#include "Math/geomUtil.h"
#include <pthread.h>

//for convenience
#define iosMotionManager ((CMMotionManager *) m_motionManager)
#define iosTapRecognizer ((UITapGestureRecognizer *) m_tapRecognizer)
#define iosPanRecognizer ((UIPanGestureRecognizer *) m_panRecognizer)
#define iosReceiver ((IosEventTarget *) m_receiver)

inline glm::quat iosToGlm(const CMQuaternion& sourceQuat) {
    return glm::quat(sourceQuat.w, sourceQuat.x, sourceQuat.y, sourceQuat.z);
}

inline glm::vec3 iosToGlm(const CMAcceleration& sourceVec) {
    return glm::vec3(sourceVec.x, sourceVec.y, sourceVec.z);
}

inline glm::mat3 iosToGlm(const CMRotationMatrix& sourceMat) {
    return glm::mat3(glm::vec3(sourceMat.m11, sourceMat.m12, sourceMat.m13),
                     glm::vec3(sourceMat.m21, sourceMat.m22, sourceMat.m23),
                     glm::vec3(sourceMat.m31, sourceMat.m32, sourceMat.m33));
}

@interface IosEventTarget : NSObject
-(void) receiveTapGesture:(UIGestureRecognizer *) gestureRecognizer;
-(void) receivePanGesture:(UIGestureRecognizer *) gestureRecognizer;

@property (nonatomic) illIOs::IOsWindow *window;

@end

@implementation IosEventTarget
-(void) receiveTapGesture:(UIGestureRecognizer *) gestureRecognizer {
    CGPoint location = [gestureRecognizer locationInView:nil];
    
    //_window->pushTapEvent(glm::vec2(location.x, location.y));
}

-(void) receivePanGesture:(UIGestureRecognizer *) gestureRecognizer {
    //CGPoint location = [gestureRecognizer locationInView:nil];
    
    //eventSystem->pushSwipeEvent(EventSystem::SwipeEvent(glm::vec2(location.x, location.y), EventSystem::SwipeEvent::SW_UP));
}
@end

namespace illIOs {

IOsWindow::~IOsWindow() {
	uninitialize();
}

void IOsWindow::initialize(int screenWidth, int screenHeight) {
	uninitialize();
	
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
    
    m_state = State::WIN_INITIALIZING;
    
    //set up the gesture recognizers
    //init the motion manager
    m_motionManager = [[CMMotionManager alloc] init];
    iosMotionManager.deviceMotionUpdateInterval = 0.033;
    [iosMotionManager startDeviceMotionUpdates];
    
    //init gesture recognizers
    m_receiver = [[IosEventTarget alloc] init];
    iosReceiver.window = this;
    
    m_tapRecognizer = [[UITapGestureRecognizer alloc] initWithTarget:iosReceiver
                                                              action:@selector(receiveTapGesture:)];
    iosTapRecognizer.numberOfTapsRequired = 1;
    
    m_panRecognizer = [[UIPanGestureRecognizer alloc] initWithTarget:iosReceiver
                                                              action:@selector(receivePanGesture:)];
            
    //sleep to let the input have a chance to not have a zero quaternion
    [NSThread sleepForTimeInterval:1.0];
    
    resetOrientationReferenceFrame();
    
    m_state = State::WIN_FULL;
}

void IOsWindow::uninitialize() {
    if(m_state == State::WIN_UNINITIALIZED)
    {
        return;
    }
    
    m_state = State::WIN_UNINITIALIZED;
    
	//m_rendererBackend->uninitialize();
    
    //release the gesture recognizers
    [iosReceiver release];
    [iosMotionManager release];
    [iosTapRecognizer release];
    [iosPanRecognizer release];
}

void IOsWindow::resize(int screenWidth, int screenHeight) {
    LOG_DEBUG("RESIZE");
    
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
    
    m_aspectRatio =                                 //TODO: make this code common
    //m_aspectRatioSetting == 0.0f ?
    (float) m_screenWidth / m_screenHeight;/* :
                                            m_aspectRatioSetting;*/
}

void IOsWindow::pushInputEvent(const InputEvent& event) {
    //pthread_mutex_lock(&m_eventQueueLock);
    m_eventQueue.push(event);
    //pthread_mutex_unlock(&m_eventQueueLock);
}

void IOsWindow::pollEvents() {
    //TODO: ugh, totally duplicate code in android window, refactor later
    illInput::InputBinding inputBinding;
    
    //handle device orientation listeners
    {
        inputBinding.m_deviceType = (int) illInput::InputType::DEVICE_ORIENTATION;
        inputBinding.m_input = 0;
        
        glm::mat3 rotMat =
#ifdef IOS_SIMULATOR
            glm::mat3(1.0f);        //we don't have all those sensors on the simulator, send identity matrix
#else
        
            iosToGlm(iosMotionManager.deviceMotion.attitude.rotationMatrix);
        
        //TODO: figure out how to do this without taking a 3x3 mat, converting to 4x4, back to 3x3
        rotMat = glm::transpose(glm::mat3(glm::rotate(glm::mat4(glm::transpose(rotMat)), 90.0f, glm::vec3(1.0f, 0.0f, 0.0f))));
#endif
        
        m_inputManager->onValueInput(inputBinding, &rotMat, sizeof(glm::mat3));
    }
    
    while(!m_eventQueue.empty()) {
        illIOs::InputEvent event = m_eventQueue.front();
        m_eventQueue.pop();
        
        switch(event.m_type) {
            case EventType::FINGER_DOWN:
                inputBinding.m_deviceType = (int) illInput::InputType::SCREEN_TOUCH;
                inputBinding.m_input = 0;
                
                m_inputManager->onPress(inputBinding);
                
                break;
                
            case EventType::FINGER_UP:
                inputBinding.m_deviceType = (int) illInput::InputType::SCREEN_TOUCH;
                inputBinding.m_input = 0;
                
                m_inputManager->onRelease(inputBinding);
                
                break;
        }
    }
    
    //TODO: the rest
}
    
void IOsWindow::resetOrientationReferenceFrame() {
    m_rotationReference = iosToGlm(iosMotionManager.deviceMotion.attitude.quaternion);
    
    m_deviceOffset = glm::vec3(0.0f);
    m_previousAccel = glm::vec3(0.0f);
    m_deviceVelocity = glm::vec3(0.0f);
}

}
