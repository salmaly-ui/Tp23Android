package com.example.securitydemo;

public class SecurityValidator {

    static {
        System.loadLibrary("security-validator");
    }

    public native boolean checkSecurityStatus();
    public native String getNativeMessage();
    public native int computeValue(int input);

    private boolean securityBreach = false;
    private String securityReport = "";

    public boolean performSecurityCheck() {
        boolean result = checkSecurityStatus();
        securityBreach = result;

        if (securityBreach) {
            securityReport = "SECURITY WARNING: Environment compromised\n" +
                    "Native controls detected suspicious activity\n" +
                    "Some functions will be disabled";
        } else {
            securityReport = "SECURITY OK: Environment clean\n" +
                    "All native functions available";
        }

        return result;
    }

    public boolean isSecure() {
        return !securityBreach;
    }

    public String getSecurityReport() {
        return securityReport;
    }
}