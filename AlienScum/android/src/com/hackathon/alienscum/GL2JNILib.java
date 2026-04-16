/*
 * Copyright (C) 2007 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

package com.hackathon.alienscum;

// Wrapper for native library

public class GL2JNILib {

     static {
        System.loadLibrary("ktx");
        System.loadLibrary("physfs");
        System.loadLibrary("AlienScum");
     }

     /**
      * @param width the current view width
      * @param height the current view height
      */
     public static native void init(int width, int height, String apkPath);
     
     /**
      * 
      */
     public static native void step();
     
     /**
      * 
      * @param x
      * @param y
      */
     public static native void onTouchDown(float x, float y);
     
     /**
      * 
      * @param x
      * @param y
      */
     public static native void onTouchUp(float x, float y);
     
     /**
      * 
      * @param x
      * @param y
      */
     public static native void onTouchMove(float x, float y);
     
     /**
      * 
      * @param startX
      * @param startY
      * @param triggerX
      * @param triggerY
      * @param velocityX
      * @param velocityY
      */
     public static native void onTouchFling(float startX, float startY, 
    		 float triggerX, float triggerY, 
    		 float velocityX, float velocityY);
          
     /**
      * 
      * @param angle
      */
     public static native void onOrientationChange(float[] orientation);
     
     //TODO: a shake event
     
     //TODO: acceleration event
}
