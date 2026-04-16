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

import android.app.Activity;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.os.Bundle;
import android.util.Log;

public class GL2JNIActivity extends Activity implements SensorEventListener {
    GL2JNIView mView;

    private SensorManager mSensorManager;
    private Sensor mAccelerometer;
    private Sensor mMagnetometer;

    public static final float SMOOTHING_ALPHA = 0.025f;
    private float[] gravity = new float[3];
	private float[] geomag = new float[3];
	private float[] smoothingMat;
	//private float rotationAngle;
    
    @Override protected void onCreate(Bundle icicle) {
        super.onCreate(icicle);
        mView = new GL2JNIView(getApplication());
        setContentView(mView);
        
        mSensorManager = (SensorManager)getSystemService(SENSOR_SERVICE);
        mAccelerometer = mSensorManager.getDefaultSensor(Sensor.TYPE_ACCELEROMETER);
        mMagnetometer = mSensorManager.getDefaultSensor(Sensor.TYPE_MAGNETIC_FIELD);
    }

    @Override protected void onPause() {
        super.onPause();
        mView.onPause();
        
        tearDownSensors();
    }

    @Override protected void onResume() {
        super.onResume();
        mView.onResume();
        
        setupSensors();
    }
    
    private void setupSensors() {
    	mSensorManager.registerListener((SensorEventListener) this, mAccelerometer, SensorManager.SENSOR_DELAY_FASTEST);
		mSensorManager.registerListener((SensorEventListener) this, mMagnetometer, SensorManager.SENSOR_DELAY_FASTEST);
    }
    
    private void tearDownSensors() {
    	mSensorManager.unregisterListener(this);
    }
    
	@Override
	public void onSensorChanged(SensorEvent event) {
		int type = event.sensor.getType();

		if (type == Sensor.TYPE_MAGNETIC_FIELD) {
			geomag[0] = (geomag[0] * 1 + event.values[0]) * 0.5f;
			geomag[1] = (geomag[1] * 1 + event.values[1]) * 0.5f;
			geomag[2] = (geomag[2] * 1 + event.values[2]) * 0.5f;
		} 
		else if (type == Sensor.TYPE_ACCELEROMETER) {
			gravity[0] = (gravity[0] * 2 + event.values[0]) * 0.33334f;
			gravity[1] = (gravity[1] * 2 + event.values[1]) * 0.33334f;
			gravity[2] = (gravity[2] * 2 + event.values[2]) * 0.33334f;
		}

		if ((type == Sensor.TYPE_MAGNETIC_FIELD) || (type == Sensor.TYPE_ACCELEROMETER)) {
			float [] rotationMatrix = new float[9];
			SensorManager.getRotationMatrix(rotationMatrix, null, gravity, geomag);
			
			//android phones apparently are pretty damn bad at smooth device orientation compared to iphones! UGH!
			//iphones have gyroscopes
			smoothingMat = exponentialSmoothing(rotationMatrix, smoothingMat, SMOOTHING_ALPHA);
			
			GL2JNILib.onOrientationChange(smoothingMat);
		}
	}
	
	@Override
	public void onAccuracyChanged(Sensor sensor, int accuracy) {
		// TODO Auto-generated method stub
		
	}
	
	//TODO: http://stackoverflow.com/questions/10918948/remapping-sensor-coordinates
	public static float[] exponentialSmoothing(float[] input, float[] output, float alpha) {
		if ( output == null ) 
            return input;
	    for (int i=0; i<input.length; i++) {
	        output[i] = output[i] + alpha * (input[i] - output[i]);
	    }
	    return output;
	}
	
	public static String printMatrix(float [] mat) {
		String s = "";
		
		for(float f : mat) {
			s += f + " ";
		}
		
		return s;
	}
}
