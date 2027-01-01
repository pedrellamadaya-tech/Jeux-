package com.raylib.raymob;

import android.app.NativeActivity;
import android.content.Context;
import android.view.KeyEvent;
import android.view.inputmethod.InputMethodManager;

public class SoftKeyboard {
    private final Context context;
    private final InputMethodManager inputMethodManager;
    private KeyEvent lastKeyEvent;

    public SoftKeyboard(Context context) {
        this.context = context;
        inputMethodManager = (InputMethodManager) context.getSystemService(Context.INPUT_METHOD_SERVICE);
    }

    public void showKeyboard() {
        inputMethodManager.showSoftInput(((NativeActivity) context).getWindow().getDecorView(),
                InputMethodManager.SHOW_FORCED);
    }

    public void hideKeyboard() {
        inputMethodManager.hideSoftInputFromWindow(
                ((NativeActivity) context).getWindow().getDecorView().getWindowToken(), 0);
    }

    public int getLastKeyCode() {
        return lastKeyEvent != null ? lastKeyEvent.getKeyCode() : 0;
    }

    public char getLastKeyLabel() {
        return lastKeyEvent != null ? lastKeyEvent.getDisplayLabel() : '\0';
    }

    public int getLastKeyUnicode() {
        return lastKeyEvent != null ? lastKeyEvent.getUnicodeChar() : 0;
    }

    public void clearLastKeyEvent() {
        lastKeyEvent = null;
    }

    public void onKeyUpEvent(KeyEvent event) {
        lastKeyEvent = event;
    }
}
