package com.example.securitydemo;

import android.os.Bundle;
import android.widget.TextView;
import android.widget.Button;
import android.graphics.Color;
import androidx.appcompat.app.AppCompatActivity;
import androidx.cardview.widget.CardView;
import android.os.Handler;
import android.os.Looper;

public class MainActivity extends AppCompatActivity {

    private SecurityValidator securityValidator;
    private TextView statusText;
    private TextView messageText;
    private TextView computeText;
    private Button computeButton;
    private Handler mainHandler;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        mainHandler = new Handler(Looper.getMainLooper());
        securityValidator = new SecurityValidator();

        initializeViews();
        performSecurityCheck();
        setupButtonListener();
    }

    private void initializeViews() {
        statusText = findViewById(R.id.statusText);
        messageText = findViewById(R.id.messageText);
        computeText = findViewById(R.id.computeText);
        computeButton = findViewById(R.id.computeButton);
    }

    private void performSecurityCheck() {
        new Thread(() -> {
            boolean securityStatus = securityValidator.performSecurityCheck();

            mainHandler.post(() -> {
                updateUI(securityStatus);
            });
        }).start();
    }

    private void updateUI(boolean securityCompromised) {
        if (securityCompromised) {
            statusText.setText(securityValidator.getSecurityReport());
            statusText.setTextColor(Color.RED);
            messageText.setText("Native functions disabled for security reasons");
            messageText.setTextColor(Color.RED);
            computeButton.setEnabled(false);
            computeButton.setAlpha(0.5f);
            computeText.setText("Computation blocked - insecure environment");
        } else {
            statusText.setText(securityValidator.getSecurityReport());
            statusText.setTextColor(Color.parseColor("#2E7D32"));

            String nativeMsg = securityValidator.getNativeMessage();
            messageText.setText(nativeMsg);
            messageText.setTextColor(Color.BLACK);

            computeButton.setEnabled(true);
            computeButton.setAlpha(1.0f);
            computeText.setText("Click the button to compute value");
        }
    }

    private void setupButtonListener() {
        computeButton.setOnClickListener(v -> {
            if (securityValidator.isSecure()) {
                int result = securityValidator.computeValue(7);
                computeText.setText("Computation result (input=7): " + result);
            } else {
                computeText.setText("Operation not allowed - system compromised");
            }
        });
    }
}