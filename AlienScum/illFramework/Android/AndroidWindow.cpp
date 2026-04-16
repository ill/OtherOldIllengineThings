/*
 * AndroidWindow.cpp
 *
 *  Created on: Dec 2, 2012
 *      Author: Mark
 */

#include "../Graphics/API/GlCommon/glInclude.h"
#include "../Input/InputManager.h"
#include "../Input/inputEnum.h"
#include "../Logging/logging.h"

//#include "Graphics/RendererBackend.h"

//#include "Input/serial/InputManager.h"
//#include "Input/serial/InputBinding.h"
//#include "Input/serial/InputListenerBase.h"

#include "AndroidWindow.h"
#include "AndroidEvents.h"

/*#include "Util/Geometry/geomUtil.h"
#include <glm/gtx/transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <pthread.h>*/



namespace illAndroid {

AndroidWindow::~AndroidWindow() {
	uninitialize();
}

void AndroidWindow::initialize(int screenWidth, int screenHeight) {
    LOG_DEBUG("Window init");

    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

	uninitialize();

	m_state = State::WIN_INITIALIZING;

	m_aspectRatio =
			//m_aspectRatioSetting == 0.0f ?
					(float) m_screenWidth / m_screenHeight;/* :
					m_aspectRatioSetting;*/
	/*m_rendererBackend->initialize();*/

	//pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
	pthread_mutex_init(&m_eventQueueLock, NULL);

	m_state = State::WIN_FULL;

	LOG_DEBUG("Window Addr: %p", this);
}

void AndroidWindow::uninitialize() {
    if(m_state == State::WIN_UNINITIALIZED)
    {
        return;
    }

    m_state = State::WIN_UNINITIALIZED;

    /*if (m_display != EGL_NO_DISPLAY) {
        eglMakeCurrent(m_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (m_context != EGL_NO_CONTEXT) {
            eglDestroyContext(m_display, m_context);
        }
        if (m_surface != EGL_NO_SURFACE) {
            eglDestroySurface(m_display, m_surface);
        }
        eglTerminate(m_display);
    }
    m_display = EGL_NO_DISPLAY;
    m_context = EGL_NO_CONTEXT;
    m_surface = EGL_NO_SURFACE;*/

	//m_rendererBackend->uninitialize();
    pthread_mutex_destroy(&m_eventQueueLock);
}

void AndroidWindow::resize(int screenWidth, int screenHeight) {
    LOG_DEBUG("RESIZE");

    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;

	m_aspectRatio =                                 //TODO: make this code common
	            //m_aspectRatioSetting == 0.0f ?
	                    (float) m_screenWidth / m_screenHeight;/* :
	                    m_aspectRatioSetting;*/
}

void AndroidWindow::pushInputEvent(const InputEvent& event) {
    pthread_mutex_lock(&m_eventQueueLock);
    m_eventQueue.push(event);
    pthread_mutex_unlock(&m_eventQueueLock);
}

void AndroidWindow::setCurrentDeviceOrientaiton(const glm::mat3& orientation) {
    pthread_mutex_lock(&m_eventQueueLock);
    m_orientation = orientation;
    pthread_mutex_unlock(&m_eventQueueLock);
}

void AndroidWindow::pollEvents() {
    LOG_DEBUG("POLL EVENTS");

    pthread_mutex_lock(&m_eventQueueLock);

    illInput::InputBinding inputBinding;

    //handle device orientation listeners
    {
        inputBinding.m_deviceType = (int) illInput::InputType::DEVICE_ORIENTATION;
        inputBinding.m_input = 0;

        LOG_DEBUG("INPUT MGR %p", m_inputManager);

        m_inputManager->onValueInput(inputBinding, &m_orientation, sizeof(glm::mat3));
    }

    while(!m_eventQueue.empty()) {
        illAndroid::InputEvent event = m_eventQueue.front();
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

	/*while (motionEventsQueue.size() > 0) {

		AndroidInput::InputEvent ipe = motionEventsQueue.front();
		Input::InputBinding inputBinding;
		const std::set<int> * players;

		switch (ipe.type) {
		case AndroidInput::DeviceInputType::FLING:
			//tell engine
			//break down in to x, and y movement

			//LOG_DEBUG("POLLING FLING");
			inputBinding.m_deviceType = AndroidInput::ANDROID_TOUCHSCREEN;
			inputBinding.m_input = AndroidInput::DeviceInputType::FLING;

			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener =
								inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							inputListener->analogInput(&(ipe.flingMotionEvent));
						}
					}
				}
			}

			break;

		case AndroidInput::DeviceInputType::NETWORK_BILL:
			//tell engine
			//break down in to x, and y movement

			inputBinding.m_deviceType = AndroidInput::ANDROID_NETWORK;
			inputBinding.m_input = AndroidInput::DeviceInputType::NETWORK_BILL;

			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener =
								inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							inputListener->analogInput(
									&(ipe.networkBillEvent.velocity));
						}
					}
				}
			}

			break;

		case AndroidInput::DeviceInputType::ROTATION:
			//tell engine
			//break down in to x, and y movement

			//LOG_DEBUG("POLLING FLING");
			inputBinding.m_deviceType = AndroidInput::ANDROID_COMPASS;
			inputBinding.m_input = AndroidInput::DeviceInputType::ROTATION;

			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener =
								inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							inputListener->analogInput(
									(ipe.rotationChangeEvent.angle));
						}
					}
				}
			}

			break;
		case AndroidInput::DeviceInputType::TAP:
			// LOG_DEBUG("POLLING TAP");

			inputBinding.m_deviceType = AndroidInput::ANDROID_TOUCHSCREEN;
			inputBinding.m_input = AndroidInput::DeviceInputType::TAP;

			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener =
								inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							inputListener->analogInput(&(ipe.tapMotionEvent));
						}
					}
				}
			}

			break;
		case AndroidInput::DeviceInputType::FINGER_DOWN:

			//LOG_DEBUG("POLLING EVENTS: FINGER_DOWN");
			inputBinding.m_deviceType = AndroidInput::ANDROID_TOUCHSCREEN;
			inputBinding.m_input = AndroidInput::DeviceInputType::FINGER_DOWN;
			//const std::set<int> * players;

			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener =
								inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							//LOG_DEBUG("POLLING EVENTS: FINGER_DOWN2");
							inputListener->analogInput(
									&(ipe.fingerDownMotionEvent));
						}
					}
				}
			}
			break;
		case AndroidInput::DeviceInputType::FINGER_UP:
			//LOG_DEBUG("POLLING EVENTS: FINGER_UP");
			//tellengine
			inputBinding.m_deviceType = AndroidInput::ANDROID_TOUCHSCREEN;
			inputBinding.m_input = AndroidInput::DeviceInputType::FINGER_UP;

			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener =
								inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							//LOG_DEBUG("POLLING EVENTS: FINGER_UP2");
							inputListener->analogInput(
									&(ipe.fingerUpMotionEvent));
						}
					}
				}
			}
			break;
		case AndroidInput::DeviceInputType::FINGER_MOVE:
			inputBinding.m_deviceType = AndroidInput::ANDROID_TOUCHSCREEN;
			inputBinding.m_input = AndroidInput::DeviceInputType::FINGER_MOVE;
			players = m_inputManager->getPlayersForDevice(
					inputBinding.m_deviceType);

			if (players != NULL) {
				for (std::set<int>::const_iterator iter = players->begin();
						iter != players->end(); iter++) {
					Input::InputContextStack * inputs =
							m_inputManager->getInputContextStack(*iter);

					if (inputs != NULL) {
						Input::InputListenerBase * inputListener;

						//mouse x axis
						inputBinding.m_input = Input::AX_X;
						inputListener = inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							inputListener->analogInput(
									&ipe.fingerMoveMotionEvent);
						}

						//mouse y axis
						inputBinding.m_input = Input::AX_Y;
						inputListener = inputs->lookupBinding(inputBinding);

						if (inputListener != NULL) {
							inputListener->analogInput(
									&ipe.fingerMoveMotionEvent.y);
						}
					}
				}
			}
			break;
		default:
			break;
		}
		motionEventsQueue.pop();
	}
	 unlock();*/

    pthread_mutex_unlock(&m_eventQueueLock);
}

}
