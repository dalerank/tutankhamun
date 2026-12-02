// The app's launcher: at every start it asks which game to play, Tutankhamun or Akhenaten, the last choice
// highlighted, and starts that game's activity in the game's own process. An app built without Akhenaten
// (BuildConfig.HAS_AKHENATEN) starts Tutankhamun straight away.

package com.github.dalerank.tutankhamun;

import android.app.Activity;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Color;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;

public class EngineChooserActivity extends Activity {
    private static final String PREFS_NAME = "engine_chooser";
    private static final String PREF_LAST_ENGINE = "last_engine";
    private static final String ENGINE_TUTANKHAMUN = "tutankhamun";
    private static final String ENGINE_AKHENATEN = "akhenaten";
    private static final String AKHENATEN_ACTIVITY = "com.github.dalerank.akhenaten.AkhenatenMainActivity";
    private static final int BACKGROUND_COLOR = 0xFF1C150C;
    private static final int CARD_COLOR = 0xFF2E2414;
    private static final int GOLD_COLOR = 0xFFC9A54A;
    private static final int TEXT_COLOR = 0xFFF3EAD3;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        if (!BuildConfig.HAS_AKHENATEN) {
            startEngine(ENGINE_TUTANKHAMUN);
            return;
        }
        String lastEngine = getSharedPreferences(PREFS_NAME, MODE_PRIVATE).getString(PREF_LAST_ENGINE, ENGINE_TUTANKHAMUN);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER);
        root.setBackgroundColor(BACKGROUND_COLOR);
        root.setPadding(dp(24), dp(16), dp(24), dp(16));

        TextView title = new TextView(this);
        title.setText(R.string.engine_chooser_title);
        title.setTextColor(GOLD_COLOR);
        title.setTypeface(Typeface.SERIF, Typeface.BOLD);
        title.setTextSize(TypedValue.COMPLEX_UNIT_SP, 26);
        title.setGravity(Gravity.CENTER);
        root.addView(title, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT));

        LinearLayout cards = new LinearLayout(this);
        cards.setOrientation(LinearLayout.HORIZONTAL);
        cards.setGravity(Gravity.CENTER);
        LinearLayout.LayoutParams cardsParams = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT);
        cardsParams.topMargin = dp(20);
        root.addView(cards, cardsParams);

        Button tutankhamun = engineCard(R.string.engine_tutankhamun_name, R.string.engine_tutankhamun_description, ENGINE_TUTANKHAMUN.equals(lastEngine));
        tutankhamun.setOnClickListener(v -> startEngine(ENGINE_TUTANKHAMUN));
        cards.addView(tutankhamun, cardParams());

        Button akhenaten = engineCard(R.string.engine_akhenaten_name, R.string.engine_akhenaten_description, ENGINE_AKHENATEN.equals(lastEngine));
        akhenaten.setOnClickListener(v -> startEngine(ENGINE_AKHENATEN));
        cards.addView(akhenaten, cardParams());

        setContentView(root);
        (ENGINE_AKHENATEN.equals(lastEngine) ? akhenaten : tutankhamun).requestFocus();
    }

    private Button engineCard(int nameId, int descriptionId, boolean last) {
        Button card = new Button(this);
        card.setAllCaps(false);
        card.setText(getString(nameId) + "\n\n" + getString(descriptionId));
        card.setTextColor(TEXT_COLOR);
        card.setTextSize(TypedValue.COMPLEX_UNIT_SP, 16);
        card.setGravity(Gravity.CENTER);
        card.setPadding(dp(20), dp(20), dp(20), dp(20));
        card.setFocusable(true);
        GradientDrawable background = new GradientDrawable();
        background.setColor(CARD_COLOR);
        background.setCornerRadius(dp(16));
        background.setStroke(dp(last ? 3 : 1), last ? GOLD_COLOR : Color.DKGRAY);
        card.setBackground(background);
        return card;
    }

    private LinearLayout.LayoutParams cardParams() {
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(0, dp(180), 1f);
        params.leftMargin = dp(12);
        params.rightMargin = dp(12);
        return params;
    }

    private void startEngine(String engine) {
        SharedPreferences.Editor prefs = getSharedPreferences(PREFS_NAME, MODE_PRIVATE).edit();
        prefs.putString(PREF_LAST_ENGINE, engine).apply();
        Intent intent = new Intent();
        if (ENGINE_AKHENATEN.equals(engine)) {
            intent.setClassName(this, AKHENATEN_ACTIVITY);
        } else {
            intent.setClass(this, TutankhamunActivity.class);
        }
        startActivity(intent);
        finish();
    }

    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }
}
