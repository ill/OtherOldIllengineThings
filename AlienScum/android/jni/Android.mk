LOCAL_PATH := $(call my-dir)

MAIN_ROOT_DIR := ../..
DEPENDENCIES_DIR := $(MAIN_ROOT_DIR)/dependencies

######################################################
#				Libraries

###################
#PhysFS

include $(CLEAR_VARS)

LOCAL_MODULE := physfs
LOCAL_SRC_FILES = $(DEPENDENCIES_DIR)/physfs/lib/$(TARGET_ARCH_ABI)/libphysfs.so
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/$(DEPENDENCIES_DIR)/physfs/include

include $(PREBUILT_SHARED_LIBRARY)

###################
#ktx

include $(CLEAR_VARS)

LOCAL_MODULE := ktx
LOCAL_SRC_FILES = $(DEPENDENCIES_DIR)/ktx/lib/$(TARGET_ARCH_ABI)/libktx.so
LOCAL_EXPORT_C_INCLUDES := $(LOCAL_PATH)/$(DEPENDENCIES_DIR)/ktx/include

include $(PREBUILT_SHARED_LIBRARY)

######################################################
#				The app

include $(CLEAR_VARS)

LOCAL_MODULE := AlienScum

# The TARGET_PLATFORM defines the targetted Android Platform API level
#TODO: figure this out
#TARGET_PLATFORM := android-9

###################
#includes
LOCAL_C_INCLUDES := \
$(LOCAL_PATH)/$(DEPENDENCIES_DIR)/glm-0.9.4.6 \
$(LOCAL_PATH)/$(MAIN_ROOT_DIR)/illFramework \
$(LOCAL_PATH)/$(MAIN_ROOT_DIR)/ \
$(LOCAL_PATH)/$(MAIN_ROOT_DIR)/asGame

LOCAL_CFLAGS := -Wno-write-strings -DUSE_OPENGL_ES_2_0 -D_GLIBCXX_USE_C99_MATH -std=c++11

LOCAL_LDLIBS := -llog -landroid -lEGL -lGLESv2

LOCAL_SHARED_LIBRARIES := physfs ktx
LOCAL_STATIC_LIBRARIES := android_native_app_glue

#Recursively finds all .cpp files in all subdirectories for the game project, modify this file to also add any other extension needed

#LOCAL_SRC_FILES := main.cpp

#files in this jni folder
#$(shell $(LOCAL_PATH)/getSources.sh $(LOCAL_PATH) . jniSourceFiles.mk)
include $(LOCAL_PATH)/jniSourceFiles.mk

#alien scum application source code
#$(shell $(LOCAL_PATH)/getSources.sh $(LOCAL_PATH) $(MAIN_ROOT_DIR)/asGame asSourceFiles.mk)
include $(LOCAL_PATH)/asSourceFiles.mk

#illFramework source code
#the make file should be manually created to specifically include only source code needed
#the easiest way is to use getSources.sh and strip out file names not wanted
include $(LOCAL_PATH)/illFrameworkSourceFiles.mk

#TODO: figure this out
#LOCAL_ARM_MODE := arm

include $(BUILD_SHARED_LIBRARY)

$(call import-module,android/native_app_glue)
