#include <glm/gtc/type_ptr.hpp>

#include "TestGroundsController.h"
#include "../Entities/TestPlayer.h"
#include "../Entities/GameUtil.h"

#include "../../Engine.h"

#include "../../../illFramework/Input/InputManager.h"
#include "../../../illFramework/Graphics/Objects/Camera/Camera.h"
#include "../../../illFramework/Graphics/Renderer/Backend/Gl3_3/RendererBackendGl3_3.h"
#include "../../../illFramework/Graphics/Renderer/Frontend/GraphicsScene.h"
#include "../../../illFramework/Graphics/GlfwWindow.h"

#include "../../../illFramework/Graphics/Renderer/Frontend/LightNode.h"
#include "../../../illFramework/Graphics/Renderer/Frontend/StaticMeshNode.h"

#include "../../../illFramework/PhysX/Geometry/PhysicsGeometry.h"
#include "../../../illFramework/PhysX/physXUtil.h"

#include "../Generator/Generator.h"
#include "../Generator/Theme.h"
#include "../Generator/ObjectDefinition.h"
#include "../Generator/ObjectData.h"

//TODO: for debug
#include <fstream>

namespace Coma {
TestGroundsController::TestGroundsController(Engine * engine)
    : m_engine(engine)
{
    //int troll = 5;

    //{
    //    RefCountPtr<Theme> testTheme = m_engine->m_themeManager->getResource(m_engine->m_themeManager->getIdForLoadArgs("randomObjects/TEST/Test.theme"));
    //    /*RefCountPtr<ObjectDefinition> testObjDef = m_engine->m_objectDefinitionManager->getResource(m_engine->m_objectDefinitionManager->getIdForLoadArgs("randomObjects/TEST/Column_0.objdef"));
    //    RefCountPtr<ObjectDefinition> testObjDef2 = m_engine->m_objectDefinitionManager->getResource(m_engine->m_objectDefinitionManager->getIdForLoadArgs("randomObjects/TEST/Column_1.objdef"));
    //    RefCountPtr<ObjectData> testObjDat = m_engine->m_objectDataManager->getResource(m_engine->m_objectDataManager->getIdForLoadArgs("randomObjects/TEST/Column_1.objdat"));
    //    RefCountPtr<ObjectData> testObjDat2 = m_engine->m_objectDataManager->getResource(m_engine->m_objectDataManager->getIdForLoadArgs("randomObjects/TEST/CenterRoom.objdat"));*/
    //}

    //{
    //    //RefCountPtr<Theme> testTheme = m_engine->m_themeManager->getResource(m_engine->m_themeManager->getIdForLoadArgs("randomObjects/TEST/Test.theme"));
    //    /*RefCountPtr<ObjectDefinition> testObjDef = m_engine->m_objectDefinitionManager->getResource(m_engine->m_objectDefinitionManager->getIdForLoadArgs("randomObjects/TEST/Column_0.objdef"));
    //    RefCountPtr<ObjectDefinition> testObjDef2 = m_engine->m_objectDefinitionManager->getResource(m_engine->m_objectDefinitionManager->getIdForLoadArgs("randomObjects/TEST/Column_1.objdef"));*/
    //}

    //troll = 10;

    /*        
    m_inputContext.bindInput("Cam_ZoomIn", &m_zoomInListener);
    m_inputContext.bindInput("Cam_ZoomOut", &m_zoomOutListener);
    m_inputContext.bindInput("Cam_ZoomDefault", &m_zoomDefaultListener);
    */
    /*m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_MOUSE, (int)illInput::Axis::AX_X), "HorizontalLook", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_MOUSE, (int)illInput::Axis::AX_Y), "VerticalLook", illInput::InputManager::ActionType::CONTROL);

    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, 'A'), "Left", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, 'S'), "Back", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, 'D'), "Right", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, 'W'), "Forward", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, 'Q'), "RollLeft", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, 'E'), "RollRight", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, GLFW_KEY_SPACE), "Up", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, GLFW_KEY_LEFT_CONTROL), "Down", illInput::InputManager::ActionType::CONTROL);
    m_engine->m_inputManager->bindAction(0, illInput::InputBinding((int)illInput::InputType::PC_KEYBOARD, GLFW_KEY_LEFT_SHIFT), "Sprint", illInput::InputManager::ActionType::CONTROL);*/

    m_engine->m_inputManager->getInputContextStack(0)->pushInputContext(&m_debugCamera.m_inputContext);
    
    m_rendererBackend = new illGraphics::RendererBackendGl3_3(static_cast<illGraphics::GlBackend *>(engine->m_graphicsBackend));
    m_graphicsScene = new illGraphics::GraphicsScene(m_rendererBackend, engine->m_meshManager, engine->m_materialManager, 
        glm::vec3(38.0f), glm::uvec3(33, 25, 33), 
        glm::vec3(38.0f), glm::uvec3(33, 25, 33));

    //init physics scene
    {
        physx::PxSceneDesc sceneDescription(m_engine->m_physXApi->getPhysics()->getTolerancesScale());
        sceneDescription.gravity = physx::PxVec3(0.0f, -9.981f, 0.0f);

        //TODO: tweak this?
        sceneDescription.limits.maxNbActors = 512;
        sceneDescription.limits.maxNbBodies = 4096;
        sceneDescription.limits.maxNbStaticShapes = 4096;
        sceneDescription.limits.maxNbDynamicShapes = 2048;
        sceneDescription.limits.maxNbConstraints = 512;

        sceneDescription.cpuDispatcher = m_engine->m_physXApi->getCpuDispatcher();
        sceneDescription.filterShader = physx::PxDefaultSimulationFilterShader;

        sceneDescription.staticStructure = physx::PxPruningStructure::eSTATIC_AABB_TREE;
        sceneDescription.dynamicStructure = physx::PxPruningStructure::eDYNAMIC_AABB_TREE;

        m_physicsScene = m_engine->m_physXApi->getPhysics()->createScene(sceneDescription);

        if(!m_physicsScene) {
            LOG_FATAL_ERROR("Failed to create physics scene");
        }

        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eSCALE, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eWORLD_AXES, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eBODY_AXES, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eBODY_MASS_AXES, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eBODY_LIN_VELOCITY, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eBODY_ANG_VELOCITY, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eBODY_JOINT_GROUPS, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCONTACT_POINT, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCONTACT_NORMAL, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCONTACT_ERROR, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eACTOR_AXES, 1.0f);
        //m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_AABBS, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_SHAPES, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_AXES, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_COMPOUNDS, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_FNORMALS, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_EDGES, 1.0f);
        //m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_STATIC, 1.0f);
        //m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_DYNAMIC, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eCOLLISION_PAIRS, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eJOINT_LOCAL_FRAMES, 1.0f);
        m_physicsScene->setVisualizationParameter(physx::PxVisualizationParameter::eJOINT_LIMITS, 1.0f);
    }

    m_viewPort = m_graphicsScene->registerViewport();
    m_rendererBackend->initialize(glm::uvec2((unsigned int) m_engine->m_window->getScreenWidth(), (unsigned int) m_engine->m_window->getScreenHeight()), 
        m_engine->m_shaderProgramManager);

    //m_rendererBackend->m_debugMode = illGraphics::RendererBackend::DebugMode::DIFFUSE;
    
    //m_testGeometry = m_engine->m_physicsGeometryManager->getResource(m_engine->m_physicsGeometryManager->getIdForLoadArgs("meshes/Hangar/testPhys5.illPhys"));

    //m_physicsScene->addActor(*createStaticActor(m_engine->m_physXApi, m_testGeometry.get(), glm::mat4()));

    m_debugCamera.m_transform = glm::mat4();
    m_debugCamera.m_speed = 10.0f;
    m_debugCamera.m_rollSpeed = 50.0f;

    //load a test obj data
    {
        std::ifstream openFile("..\\..\\..\\assets\\randomObjects\\TEST\\centerRoom.objDat");

        while(!openFile.eof()) {
            std::string strToken;

            //object name
            openFile >> strToken;

            if(strToken.compare("mesh") == 0) {
                //transform
                glm::mat4 transform;

                //read the 4x4 transform                
                for(unsigned int row = 0; row < 4; row++) {
                    for(unsigned int column = 0; column < 4; column++) {
                        openFile >> transform[column][row];
                    }
                }

                //path to mesh file
                openFile >> strToken;

                illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(transform, 
                    Box<>(glm::vec3(-100.0f), glm::vec3(100.0f)), 
                    illGraphics::StaticMeshNode::OccluderType::ALWAYS);
                node->addToScene(m_graphicsScene);
                
                node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(strToken.c_str());

                //read number of primitive groups
                int numGroups;
                openFile >> numGroups;

                node->m_primitiveGroups.resize(numGroups);

                //read material names
                for(int group = 0; group < numGroups; group++) {
                    std::string matName;
                    openFile >> matName;

                    node->m_primitiveGroups[group].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(matName.c_str());
                    node->m_primitiveGroups[group].m_visible = true;
                }

                node->load(m_engine->m_meshManager, m_engine->m_materialManager);
            }
            /*else if() {
            }*/
        }
    }

    //for now, load the graveyard scene
    /*{
        std::ifstream openFile("..\\..\\..\\assets\\maps\\HangarTest.txt");

        //read number of static meshes
        //int numMeshes;
        //openFile >> numMeshes;
                    
        //for now just add these as dynamic meshes, later they will be static meshes
        //for(int mesh = 0; mesh < numMeshes; mesh++) {
        while(!openFile.eof()) {
            //read mesh name
            std::string meshName;
            openFile >> meshName;

            if(openFile.eof()) {
                break;
            }

            enum class ObjectType {
                MESH,
                POINT_LIGHT,
                SPOT_LIGHT,
                VOLUME_LIGHT,
                START
            } objectType = ObjectType::MESH;
                
            if(meshName.compare("__PointLight__") == 0) {
                objectType = ObjectType::POINT_LIGHT;
            }
            else if(meshName.compare("__SpotLight__") == 0) {
                objectType = ObjectType::SPOT_LIGHT;
            }
            else if(meshName.compare("__VolumeLight__") == 0) {
                objectType = ObjectType::VOLUME_LIGHT;
            }
            else if(meshName.compare("__Start__") == 0) {
                objectType = ObjectType::START;
            }

            glm::mat4 transform;

            //read the 3x4 transform                
            for(unsigned int row = 0; row < 3; row++) {
                for(unsigned int column = 0; column < 4; column++) {
                    openFile >> transform[column][row];
                }
            }

            if(objectType == ObjectType::START) {
                m_debugCamera.m_transform = transform;
                continue;
            }
        
            if(objectType == ObjectType::POINT_LIGHT || objectType == ObjectType::SPOT_LIGHT || objectType == ObjectType::VOLUME_LIGHT) {
                Box<> bounds;

                if(objectType == ObjectType::VOLUME_LIGHT) {
                    //read the bounding box
                    for(unsigned int vec = 0; vec < 3; vec++) {
                        openFile >> bounds.m_min[vec];
                    }

                    for(unsigned int vec = 0; vec < 3; vec++) {
                        openFile >> bounds.m_max[vec];
                    }
                }
                    
                //light color
                glm::vec3 color;

                for(unsigned int vec = 0; vec < 3; vec++) {
                    openFile >> color[vec];
                }

                //light intensity
                float intensity;
                openFile >> intensity;

                //whether or not using specular
                bool specular;
                openFile >> specular;

                if(objectType == ObjectType::POINT_LIGHT || objectType == ObjectType::SPOT_LIGHT) {
                    //near attenuation
                    float nearAtten;
                    openFile >> nearAtten;

                    //far attenuation
                    float farAtten;
                    openFile >> farAtten;

                    if(objectType == ObjectType::POINT_LIGHT) {
                        //illGraphics::PointLight * lightObj = new illGraphics::PointLight(color, intensity, specular, nearAtten, farAtten);
                        illGraphics::SpotLight * lightObj = new illGraphics::SpotLight(color, intensity, specular, nearAtten, farAtten, -1.0f, -1.0f);

                        auto newLight = new illGraphics::LightNode(transform, Box<>(glm::vec3(-farAtten), glm::vec3(farAtten)));
                        newLight->addToScene(m_graphicsScene);
                        newLight->m_light = RefCountPtr<illGraphics::LightBase>(lightObj);
                    }
                    else {
                        float coneStart;
                        openFile >> coneStart;

                        float coneEnd;
                        openFile >> coneEnd;

                        illGraphics::SpotLight * lightObj = new illGraphics::SpotLight(color, intensity, specular, nearAtten, farAtten, coneStart, coneEnd);

                        Box<> bounds(glm::vec3(0.0f));

                        //Computing bounding box of light cone
                        //TODO: move this to the util geometry code somewhere
                        {
                            glm::vec3 direction = glm::mat3(transform) * glm::vec3(0.0f, 0.0f, -1.0f);
                            glm::vec3 endPos = direction * farAtten;
                            glm::mediump_float coneDir = glm::degrees(glm::acos(coneEnd));

                            bounds.addPoint(endPos);

                            bounds.addPoint(glm::mat3(glm::rotate(coneDir, glm::vec3(1.0f, 0.0f, 0.0f))) * endPos);
                            bounds.addPoint(glm::mat3(glm::rotate(-coneDir, glm::vec3(1.0f, 0.0f, 0.0f))) * endPos);

                            bounds.addPoint(glm::mat3(glm::rotate(coneDir, glm::vec3(0.0f, 1.0f, 0.0f))) * endPos);
                            bounds.addPoint(glm::mat3(glm::rotate(-coneDir, glm::vec3(0.0f, 1.0f, 0.0f))) * endPos);

                            bounds.addPoint(glm::mat3(glm::rotate(coneDir, glm::vec3(0.0f, 0.0f, 1.0f))) * endPos);
                            bounds.addPoint(glm::mat3(glm::rotate(-coneDir, glm::vec3(0.0f, 0.0f, 1.0f))) * endPos);
                        }

                        auto newLight = new illGraphics::LightNode(transform, bounds);
                        newLight->addToScene(m_graphicsScene);
                        newLight->m_light = RefCountPtr<illGraphics::LightBase>(lightObj);
                    }
                }
                else {
                    bool directional;
                    openFile >> directional;

                    glm::vec3 vector;

                    for(unsigned int vec = 0; vec < 3; vec++) {
                        openFile >> vector[vec];
                    }

                    illGraphics::VolumeLight * lightObj = new illGraphics::VolumeLight(color, intensity, specular, directional, vector);

                    int numPlanes;
                    openFile >> numPlanes;

                    Plane<> lastPlane;
                    glm::mediump_float lastAttenuation;

                    for(int plane = 0; plane < numPlanes; plane++) {
                        openFile >> lastPlane.m_normal.x;
                        openFile >> lastPlane.m_normal.y;
                        openFile >> lastPlane.m_normal.z;
                        openFile >> lastPlane.m_distance;

                        openFile >> lastAttenuation;

                        lightObj->m_planes[plane] = lastPlane;
                        lightObj->m_planeFalloff[plane] = lastAttenuation;
                    }

                    //pad the remaining planes with the previously read plane
                    for(unsigned int plane = numPlanes; plane < illGraphics::MAX_LIGHT_VOLUME_PLANES; plane++) {
                        lightObj->m_planes[plane] = lastPlane;
                        lightObj->m_planeFalloff[plane] = lastAttenuation;
                    }

                    auto newLight = new illGraphics::LightNode(transform, bounds);
                    newLight->addToScene(m_graphicsScene);

                    newLight->m_light = RefCountPtr<illGraphics::LightBase>(lightObj);
                }
            }
            else {
                Box<> bounds;
                    
                //read the bounding box
                for(unsigned int vec = 0; vec < 3; vec++) {
                    openFile >> bounds.m_min[vec];
                }

                for(unsigned int vec = 0; vec < 3; vec++) {
                    openFile >> bounds.m_max[vec];
                }

                //read occluder type
                int occluderType;
                openFile >> occluderType;

                if(occluderType > 2) {
                    LOG_FATAL_ERROR("Invalid occluder type %d for mesh %s", occluderType, meshName.c_str());
                }

                illGraphics::StaticMeshNode * node = new illGraphics::StaticMeshNode(transform, bounds, (illGraphics::StaticMeshNode::OccluderType) occluderType);
                node->addToScene(m_graphicsScene);

                meshName = "meshes/Hangar/" + meshName + ".illmesh";

                node->m_meshId = m_engine->m_meshManager->getIdForLoadArgs(meshName.c_str());

                //read number of primitive groups
                int numGroups;
                openFile >> numGroups;

                node->m_primitiveGroups.resize(numGroups);

                //read material names
                for(int group = 0; group < numGroups; group++) {
                    std::string matName;
                    openFile >> matName;

                    matName = "meshes/Hangar/" + matName + ".illmat";

                    node->m_primitiveGroups[group].m_materialId = m_engine->m_materialManager->getIdForLoadArgs(matName.c_str());
                    node->m_primitiveGroups[group].m_visible = true;
                }

                node->load(m_engine->m_meshManager, m_engine->m_materialManager);
            }
        }
    }*/

    //generate a level
    Generator generator;

    generator.addTheme(m_engine->m_themeManager->getResource(m_engine->m_themeManager->getIdForLoadArgs("randomObjects/TEST/Test.theme")));

    m_originAxes.m_lines.emplace_back(
        illGraphics::RendererBackend::DebugBuffer::Vertex(glm::vec3(0.0f),              glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)),
        illGraphics::RendererBackend::DebugBuffer::Vertex(glm::vec3(5.0f, 0.0f, 0.0f),  glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)), 1.0f);

    m_originAxes.m_lines.emplace_back(
        illGraphics::RendererBackend::DebugBuffer::Vertex(glm::vec3(0.0f),              glm::vec4(0.0f, 1.0f, 0.0f, 1.0f)),
        illGraphics::RendererBackend::DebugBuffer::Vertex(glm::vec3(0.0f, 5.0f, 0.0f),  glm::vec4(0.0f, 1.0f, 0.0f, 1.0f)), 1.0f);
    
    m_originAxes.m_lines.emplace_back(
        illGraphics::RendererBackend::DebugBuffer::Vertex(glm::vec3(0.0f),              glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)),
        illGraphics::RendererBackend::DebugBuffer::Vertex(glm::vec3(0.0f, 0.0f, 5.0f),  glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)), 1.0f);
}

TestGroundsController::~TestGroundsController() {
    delete m_graphicsScene;
    delete m_rendererBackend;
    m_physicsScene->release();
}

inline glm::vec4 unpackPxColor(physx::PxU32 color) {
    return glm::vec4(        
        (float) ((color & 0x00FF0000) >> 16) / 255.0f,  //R
        (float) ((color & 0x0000FF00) >> 8)  / 255.0f,  //G
        (float) ((color & 0x000000FF))       / 255.0f,  //B
        (float) ((color & 0xFF000000) >> 24) / 255.0f   //A
        );
}

void TestGroundsController::update(float seconds) {
    m_entityManager.beginUpdate(seconds);
    
    m_physicsScene->simulate((physx::PxReal) seconds);
    
    {
        physx::PxU32 errorState;
        m_physicsScene->fetchResults(true, &errorState);

        if(errorState != 0) {
            LOG_FATAL_ERROR("PhysX fetchResults() returned an errorState %u", errorState);
        }
    }

    m_entityManager.update(seconds);
    m_debugCamera.update(seconds);

    m_entityManager.endUpdate(seconds);
}

void TestGroundsController::updateSound(float seconds) {
}

void TestGroundsController::render() {
    illGraphics::Camera camera;

    camera.setPerspectiveTransform(m_debugCamera.m_transform, 
        m_engine->m_window->getAspectRatio(), 
        illGraphics::DEFAULT_FOV * m_debugCamera.m_zoom, illGraphics::DEFAULT_NEAR, 2000.0f);

    camera.setViewport(glm::ivec2(0, 0), glm::ivec2(m_engine->m_window->getScreenWidth(), m_engine->m_window->getScreenHeight()));

    {
        m_physicsScene->setVisualizationCullingBox(physx::PxBounds3(glmToPx(camera.getViewFrustum().m_bounds.m_min), glmToPx(camera.getViewFrustum().m_bounds.m_max)));

        m_physicsDebugging.m_lines.clear();
        m_physicsDebugging.m_points.clear();

        const physx::PxRenderBuffer& renderBuffer = m_physicsScene->getRenderBuffer();

        for(physx::PxU32 pt = 0; pt < renderBuffer.getNbPoints(); pt++) {
            m_physicsDebugging.m_points.emplace_back(
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getPoints()[pt].pos), unpackPxColor(renderBuffer.getPoints()[pt].color)), 1.0f);
        }

        for(physx::PxU32 line = 0; line < renderBuffer.getNbLines(); line++) {
            m_physicsDebugging.m_lines.emplace_back(
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getLines()[line].pos0), unpackPxColor(renderBuffer.getLines()[line].color0)),
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getLines()[line].pos1), unpackPxColor(renderBuffer.getLines()[line].color1)), 1.0f);
        }

        for(physx::PxU32 triangle = 0; triangle < renderBuffer.getNbTriangles(); triangle++) {
            m_physicsDebugging.m_lines.emplace_back(
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getTriangles()[triangle].pos0), unpackPxColor(renderBuffer.getTriangles()[triangle].color0)),
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getTriangles()[triangle].pos1), unpackPxColor(renderBuffer.getTriangles()[triangle].color1)), 1.0f);

            m_physicsDebugging.m_lines.emplace_back(
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getTriangles()[triangle].pos1), unpackPxColor(renderBuffer.getTriangles()[triangle].color1)),
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getTriangles()[triangle].pos2), unpackPxColor(renderBuffer.getTriangles()[triangle].color2)), 1.0f);

            m_physicsDebugging.m_lines.emplace_back(
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getTriangles()[triangle].pos2), unpackPxColor(renderBuffer.getTriangles()[triangle].color2)),
                illGraphics::RendererBackend::DebugBuffer::Vertex(pxToGlm(renderBuffer.getTriangles()[triangle].pos0), unpackPxColor(renderBuffer.getTriangles()[triangle].color0)), 1.0f);
        }
    }

    m_rendererBackend->m_debugMode = illGraphics::RendererBackend::DebugMode::DIFFUSE;

    m_graphicsScene->setupFrame();
    m_graphicsScene->render(camera, m_viewPort);

    m_rendererBackend->renderDebugBuffer(m_originAxes, camera);
    m_rendererBackend->renderDebugBuffer(m_physicsDebugging, camera);

    /*std::stringstream inFile(
        "10 48 	-1.7958195209503174 0.11164343357086182 -1.0 	-1.7958195209503174 2.1116435527801514 -1.0 	-0.13659143447875977 2.9216365814208984 -1.0 	0.20418047904968262 0.11164343357086182 -1.0 	-1.7958195209503174 0.11164343357086182 1.0 	-1.7958195209503174 2.1116435527801514 1.0 	0.20418047904968262 1.350028395652771 1.0 	0.20418047904968262 0.8192607760429382 1.0 	-1.1776765584945679 1.8145644664764404 0.0 	0.0 -1.1920928955078125e-07 0.0 	1 0 4 	4 5 1 	5 8 1 	8 2 1 	5 6 8 	8 9 3 	3 2 8 	7 4 9 	4 0 9 	0 3 9 	0 1 2 	2 3 0 	7 6 5 	5 4 7 	6 7 9 	9 8 6");

    size_t numVertices;
    inFile >> numVertices;

    size_t numIndices;
    inFile >> numIndices;

    if(numIndices % 3 != 0) {
        LOG_FATAL_ERROR("Triangle Mesh doesn't have multiple of 3 indices");
    }

    glm::vec3 * positions = new glm::vec3[numVertices];
    uint32_t * indices = new uint32_t[numIndices];

    for(size_t vertex = 0; vertex < numVertices; vertex++) {
        for(size_t comp = 0; comp < 3; comp++) {
            inFile >> positions[vertex][comp];
        }
    }

    for(size_t index = 0; index < numIndices; index++) {
        float thing;
        inFile >> thing;

        indices[index] = (size_t) thing;
    }

    glPointSize(3.0f);
    glBegin(GL_POINTS);
        for(size_t index = 0; index < numVertices; index++) {
            glColor4f(1.0f, 0.0f, 0.0f, 1.0f);

            glVertex3fv(glm::value_ptr(positions[index]));
        }
    glEnd();

    glBegin(GL_LINES);
        for(size_t index = 0; index < numIndices; index += 3) {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

            glVertex3fv(glm::value_ptr(positions[indices[index + 0]]));
            glVertex3fv(glm::value_ptr(positions[indices[index + 1]]));

            glVertex3fv(glm::value_ptr(positions[indices[index + 1]]));
            glVertex3fv(glm::value_ptr(positions[indices[index + 2]]));

            glVertex3fv(glm::value_ptr(positions[indices[index + 2]]));
            glVertex3fv(glm::value_ptr(positions[indices[index + 0]]));
        }
    glEnd();*/
}
}