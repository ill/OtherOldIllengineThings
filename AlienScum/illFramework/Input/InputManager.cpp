#pragma warning(disable:4503)

#include "InputManager.h"
#include "../Logging/logging.h"
#include "../Console/DeveloperConsole.h"

#include "Listeners/ListenerBase.h"
#include "Listeners/ValueListener.h"

namespace illInput {

void InputManager::addPlayer(int player) {
    if(playerExists(player)) {
        LOG_ERROR("Attempting to add existing player %d to the input manager", player);
    }
    else {
        m_playerToInputContext[player];
    }
}

void InputManager::removePlayer(int player) {
    std::map<int, InputContextStack>::iterator iter = m_playerToInputContext.find(player);

    if(iter == m_playerToInputContext.end()) {
        LOG_ERROR("Attempting to remove non-existing player %d from the input manager", player);
    }
    else {
        m_playerToInputContext.erase(iter);

        //remove all devices for the player
        for(std::map<int, std::set<int> >::iterator deviceIter = m_deviceToPlayer.begin(); deviceIter != m_deviceToPlayer.end(); deviceIter++) {
            deviceIter->second.erase(player);
        }
    }
}

void InputManager::bindDevice(int device, int player) {
    if(!playerExists(player)) {
        LOG_ERROR("Attempting to bind device %d to non-existing player %d in the input manager", device, player);
    }
    else {
        m_deviceToPlayer[device].insert(player);
    }
}

void InputManager::unbindDevice(int device, int player) {
    if(!playerExists(player)) {
        LOG_ERROR("Attempting to unbind device %d from non-existing player %d in the input manager", device, player);
    }
    else {
        if(m_deviceToPlayer[device].erase(player) == 0) {
            LOG_ERROR("Attempting to unbind device %d from player %d in the input manager but the device isn't bound to the player.", device, player);
        }
    }
}

void InputManager::bindAction(int player, const InputBinding& inputBinding, const char * action, ActionType actionType) {
    if(!playerExists(player)) {
        LOG_ERROR("Attempting to bind an action for a non-existing player in the input manager", player);
    }
    else {
        m_playerInputActionBindings[player][inputBinding][action] = actionType;
    }
}

void InputManager::unbindAction(int player, const InputBinding& inputBinding, const char * action) {
    if(!playerExists(player)) {
        LOG_ERROR("Attempting to unbind an action for a non-existing player in the input manager", player);
    }
    else {
        m_playerInputActionBindings[player][inputBinding].erase(action);
    }
}

const std::map<std::string, InputManager::ActionType>* InputManager::getInputActionBindings(int player, const InputBinding& inputBinding) const {
    if(!playerExists(player)) {
        LOG_ERROR("Attempting to get input bindings for non-existing player %d in the input manager.", player);
        return NULL;
    }
    else {
        auto playerIter = m_playerInputActionBindings.find(player);

        if(playerIter == m_playerInputActionBindings.end()) {
            return NULL;
        }

        auto bindingIter = playerIter->second.find(inputBinding);

        if(bindingIter == playerIter->second.end()) {
            return NULL;
        }

        return &(bindingIter->second);
    }
}

const std::set<int> * InputManager::getPlayersForDevice(int device) {
    std::map<int, std::set<int> >::const_iterator deviceIter = m_deviceToPlayer.find(device);

    if(deviceIter == m_deviceToPlayer.end()) {
        return NULL;
    }
    else {
        return &(deviceIter->second);
    }
}

InputContextStack * InputManager::getInputContextStack(int player) {
    auto iter = m_playerToInputContext.find(player);

    if(iter == m_playerToInputContext.end()) {
        LOG_ERROR("Attempting to get input context stack for non-existing player %d in the input manager.", player);
        return NULL;
    }
    else {
        return &(iter->second);
    }
}

void InputManager::processInput(const illInput::InputBinding& inputBinding, 
        std::function<void(const std::map<std::string, ActionType>*, illInput::InputContextStack *)> processFunc) {
    //LOG_DEBUG("PROCESS INPUT");
    const std::set<int> * players = getPlayersForDevice(inputBinding.m_deviceType);

    if(players != NULL) {
        for(auto playerIter = players->cbegin(); playerIter != players->cend(); playerIter++) {
            const std::map<std::string, ActionType>* inputActions = getInputActionBindings(*playerIter, inputBinding);
            illInput::InputContextStack * inputs = getInputContextStack(*playerIter);

            //LOG_DEBUG("PROCESS FUNC");

            processFunc(inputActions, inputs);

            //LOG_DEBUG("PROCESSED FUNC");
        }
    }

    //LOG_DEBUG("PROCESSED INPUT");
}

void InputManager::onPress(const illInput::InputBinding& inputBinding) {
    processInput(inputBinding, [this, inputBinding] (const std::map<std::string, ActionType>* inputActions, illInput::InputContextStack * inputs) {
        if(inputActions) {
            for(auto actionIter = inputActions->cbegin(); actionIter != inputActions->cend(); actionIter++) {
                switch(actionIter->second) {
                    case illInput::InputManager::ActionType::CONTROL: {
                        if(inputs) {
                            illInput::ListenerBase * inputListener = inputs->lookupBinding(actionIter->first.c_str());

                            if(inputListener != NULL) {
                                inputListener->onBinPress();
                            }
                        }
                    } break;

                    case illInput::InputManager::ActionType::CONSOLE_COMMAND: {
                        /*if(m_developerConsole) {
                            m_developerConsole->parseInput(actionIter->first.c_str());
                        }*/
                    } break;
                }
            }
        }
    });
}

void InputManager::onRelease(const illInput::InputBinding& inputBinding) {
    processInput(inputBinding, [this, inputBinding] (const std::map<std::string, ActionType>* inputActions, illInput::InputContextStack * inputs) {
        if(inputActions && inputs) {
            for(auto actionIter = inputActions->cbegin(); actionIter != inputActions->cend(); actionIter++) {
                if(actionIter->second == illInput::InputManager::ActionType::CONTROL) {                   
                    illInput::ListenerBase * inputListener = inputs->lookupBinding(actionIter->first.c_str());

                    if(inputListener != NULL) {
                        inputListener->onBinRelease();
                    }
                }
            }
        }
    });
}

void InputManager::onAnalogInput(const illInput::InputBinding& inputBinding, float value) {
    processInput(inputBinding, [this, value, inputBinding] (const std::map<std::string, ActionType>* inputActions, illInput::InputContextStack * inputs) {
        if(inputActions) {
            for(auto actionIter = inputActions->cbegin(); actionIter != inputActions->cend(); actionIter++) {
                switch(actionIter->second) {
                    case illInput::InputManager::ActionType::CONTROL: {
                        if(inputs) {
                            illInput::ListenerBase * inputListener = inputs->lookupBinding(actionIter->first.c_str());

                            if(inputListener != NULL) {
                                inputListener->analogInput(value);
                            }
                        }
                    } break;

                    case illInput::InputManager::ActionType::CONSOLE_COMMAND: {
                        /*if(m_developerConsole) {
                            m_developerConsole->parseInput(actionIter->first.c_str());
                        }*/
                    } break;
                }
            }
        }
    });
}

void InputManager::onValueInput(const illInput::InputBinding& inputBinding, void * sourceData, size_t dataSize) {
    processInput(inputBinding, [this, sourceData, dataSize, inputBinding] (const std::map<std::string, ActionType>* inputActions, illInput::InputContextStack * inputs) {
        //LOG_DEBUG("INPUT ACTIONS %p", inputActions);
        if(inputActions) {
            for(auto actionIter = inputActions->cbegin(); actionIter != inputActions->cend(); actionIter++) {
                switch(actionIter->second) {
                    case illInput::InputManager::ActionType::CONTROL: {
                        //LOG_DEBUG("INPUTS %p", inputs);
                        if(inputs) {
                            illInput::ValueListener * valueListener = inputs->lookupValueBinding(actionIter->first.c_str());

                            if(valueListener != NULL) {
                                valueListener->onChange(CopiedData(sourceData, dataSize));
                            }
                        }
                    } break;

                    case illInput::InputManager::ActionType::CONSOLE_COMMAND: {
                        /*if(m_developerConsole) {
                            m_developerConsole->parseInput(actionIter->first.c_str());
                        }*/
                    } break;
                }
            }
        }
        //LOG_DEBUG("INPUT ACTIONS DONE");
    });
}

}
