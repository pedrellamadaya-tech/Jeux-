package com.raylib.raymob;

import android.app.NativeActivity;
import android.content.Context;
import android.os.Build;
import android.view.Display;
import android.view.WindowManager;

public class DisplayManager {
    private final NativeActivity activity;
    private final Display display;

    public DisplayManager(Context context) {
        activity = (NativeActivity) context;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            display = context.getDisplay();
        } else {
            display = ((WindowManager) context.getSystemService(Context.WINDOW_SERVICE)).getDefaultDisplay();
        }
    }

    public void keepScreenOn(boolean keepOn) {
        if (keepOn) {
            activity.getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        } else {
            activity.getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        }
    }

    public int getOrientation() {
        return display != null ? display.getRotation() : -1;
    }
}
