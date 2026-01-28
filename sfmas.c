/*
================================================================================
    SMART FARM MONITORING AND ADVISORY SYSTEM (SFMAS)
    EEC 2202 - Structured Programming
    JKUAT - Department of Electrical & Electronic Engineering
================================================================================

    This program simulates a farm monitoring system that:
    - Collects environmental data (soil moisture, temperature, humidity, water level)
    - Validates and stores the data
    - Analyzes data against safety thresholds
    - Generates alerts and recommendations for farmers
    
    System Architecture:
    - User Interface Layer (Input/Output)
    - Application Logic Layer (Processing, Analysis, Recommendations)
    - Data Storage Layer (Structures and Arrays)
================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ============================================================================
// DATA STORAGE LAYER - Structure Definitions
// ============================================================================

// Structure to hold farm parameter data
struct FarmData {
    int soilMoisture;      // Percentage (0-100)
    int temperature;       // Degrees Celsius
    int humidity;          // Percentage (0-100)
    int waterLevel;        // Percentage (0-100)
    char farmZone[50];     // Farm zone identifier
};

// Structure to hold threshold values
struct Thresholds {
    int minSoilMoisture;
    int maxTemperature;
    int minHumidity;
    int minWaterLevel;
};

// Structure to hold alert flags
struct AlertStatus {
    int lowMoisture;       // Boolean flag (0 or 1)
    int highTemp;          // Boolean flag (0 or 1)
    int lowHumidity;       // Boolean flag (0 or 1)
    int lowWater;          // Boolean flag (0 or 1)
};

// ============================================================================
// FUNCTION PROTOTYPES (Forward Declarations)
// ============================================================================

// Input Module
void displayWelcome();
void getInputMode(int *mode);
void getUserInput(struct FarmData *data);
void generateSimulatedData(struct FarmData *data);

// Data Validation Module
int validateFarmData(struct FarmData data);
int isValidPercentage(int value);
int isValidTemperature(int value);

// Threshold Comparison Module
struct AlertStatus analyzeThresholds(struct FarmData data, struct Thresholds limits);

// Alert Generation Module
void generateAlerts(struct AlertStatus alerts);

// Recommendation Engine
void generateRecommendations(struct FarmData data, struct AlertStatus alerts);

// Dashboard Output Module
void displayDashboard(struct FarmData data);
void displaySystemStatus(struct AlertStatus alerts);

// Utility Functions
void printSeparator();
void clearScreen();
void pauseScreen();

// ============================================================================
// MAIN FUNCTION - Application Entry Point
// ============================================================================

int main() {
    // Variable declarations
    struct FarmData farmData;
    struct Thresholds safetyLimits;
    struct AlertStatus currentAlerts;
    int inputMode;
    int continueMonitoring = 1;
    char choice;
    
    // Initialize threshold values (Configuration)
    safetyLimits.minSoilMoisture = 30;    // Below 30% triggers alert
    safetyLimits.maxTemperature = 35;      // Above 35°C triggers alert
    safetyLimits.minHumidity = 40;         // Below 40% triggers alert
    safetyLimits.minWaterLevel = 20;       // Below 20% triggers alert
    
    // Initialize random seed for simulation mode
    srand(time(NULL));
    
    // Display welcome screen
    displayWelcome();
    
    // Main monitoring loop
    while (continueMonitoring) {
        // ====================================================================
        // INPUT MODULE - Data Collection
        // ====================================================================
        getInputMode(&inputMode);
        
        if (inputMode == 1) {
            getUserInput(&farmData);
        } else {
            generateSimulatedData(&farmData);
        }
        
        // ====================================================================
        // DATA VALIDATION MODULE - Data Quality Check
        // ====================================================================
        if (!validateFarmData(farmData)) {
            printf("\n[ERROR] Invalid data detected. Please try again.\n");
            pauseScreen();
            continue;
        }
        
        printf("\n[SUCCESS] Data validated successfully!\n");
        pauseScreen();
        
        // ====================================================================
        // DASHBOARD OUTPUT MODULE - Display Current Readings
        // ====================================================================
        clearScreen();
        displayDashboard(farmData);
        
        // ====================================================================
        // THRESHOLD COMPARISON MODULE - Analyze Data
        // ====================================================================
        currentAlerts = analyzeThresholds(farmData, safetyLimits);
        
        // ====================================================================
        // ALERT GENERATION MODULE - Create Alerts
        // ====================================================================
        printSeparator();
        printf("ALERT SYSTEM STATUS\n");
        printSeparator();
        generateAlerts(currentAlerts);
        
        // ====================================================================
        // RECOMMENDATION ENGINE - Generate Advice
        // ====================================================================
        printSeparator();
        printf("RECOMMENDATIONS FOR FARMER\n");
        printSeparator();
        generateRecommendations(farmData, currentAlerts);
        
        // Display system status summary
        displaySystemStatus(currentAlerts);
        
        // Ask if user wants to continue monitoring
        printSeparator();
        printf("\nDo you want to perform another monitoring check? (y/n): ");
        scanf(" %c", &choice);
        
        if (choice == 'n' || choice == 'N') {
            continueMonitoring = 0;
        }
    }
    
    // Exit message
    printf("\n");
    printSeparator();
    printf("Thank you for using Smart Farm Monitoring System!\n");
    printf("Stay informed. Farm smarter.\n");
    printSeparator();
    
    return 0;
}

// ============================================================================
// INPUT MODULE FUNCTIONS
// ============================================================================

void displayWelcome() {
    clearScreen();
    printSeparator();
    printf("       SMART FARM MONITORING AND ADVISORY SYSTEM (SFMAS)\n");
    printSeparator();
    printf("           Department of Electrical & Electronic Engineering\n");
    printf("               Jomo Kenyatta University of Agriculture\n");
    printf("                        and Technology\n");
    printSeparator();
    printf("\nThis system monitors critical farm parameters and provides\n");
    printf("intelligent recommendations to optimize agricultural productivity.\n\n");
    pauseScreen();
}

void getInputMode(int *mode) {
    clearScreen();
    printSeparator();
    printf("DATA INPUT MODE SELECTION\n");
    printSeparator();
    printf("\n1. Manual Input (Enter your own sensor values)\n");
    printf("2. Simulation Mode (Auto-generate realistic values)\n");
    printf("\nSelect input mode (1 or 2): ");
    scanf("%d", mode);
    
    // Validate mode selection
    while (*mode != 1 && *mode != 2) {
        printf("Invalid choice. Please enter 1 or 2: ");
        scanf("%d", mode);
    }
}

void getUserInput(struct FarmData *data) {
    clearScreen();
    printSeparator();
    printf("MANUAL DATA ENTRY\n");
    printSeparator();
    
    printf("\nEnter Farm Zone Name: ");
    scanf(" %[^\n]", data->farmZone);  // Read string with spaces
    
    printf("\nEnter Soil Moisture (%% 0-100): ");
    scanf("%d", &data->soilMoisture);
    
    printf("Enter Temperature (°C): ");
    scanf("%d", &data->temperature);
    
    printf("Enter Humidity (%% 0-100): ");
    scanf("%d", &data->humidity);
    
    printf("Enter Water Tank Level (%% 0-100): ");
    scanf("%d", &data->waterLevel);
}

void generateSimulatedData(struct FarmData *data) {
    // Simulate realistic farm sensor readings
    data->soilMoisture = 15 + rand() % 70;   // Random between 15-85
    data->temperature = 20 + rand() % 25;     // Random between 20-45
    data->humidity = 30 + rand() % 60;        // Random between 30-90
    data->waterLevel = 10 + rand() % 85;      // Random between 10-95
    strcpy(data->farmZone, "Main Field A");
    
    printf("\n[INFO] Simulated sensor data generated successfully.\n");
}

// ============================================================================
// DATA VALIDATION MODULE FUNCTIONS
// ============================================================================

int validateFarmData(struct FarmData data) {
    int valid = 1;
    
    // Validate soil moisture
    if (!isValidPercentage(data.soilMoisture)) {
        printf("[VALIDATION ERROR] Soil moisture must be between 0-100%%\n");
        valid = 0;
    }
    
    // Validate temperature
    if (!isValidTemperature(data.temperature)) {
        printf("[VALIDATION ERROR] Temperature must be between -10 and 60°C\n");
        valid = 0;
    }
    
    // Validate humidity
    if (!isValidPercentage(data.humidity)) {
        printf("[VALIDATION ERROR] Humidity must be between 0-100%%\n");
        valid = 0;
    }
    
    // Validate water level
    if (!isValidPercentage(data.waterLevel)) {
        printf("[VALIDATION ERROR] Water level must be between 0-100%%\n");
        valid = 0;
    }
    
    return valid;
}

int isValidPercentage(int value) {
    return (value >= 0 && value <= 100);
}

int isValidTemperature(int value) {
    return (value >= -10 && value <= 60);
}

// ============================================================================
// THRESHOLD COMPARISON MODULE FUNCTIONS
// ============================================================================

struct AlertStatus analyzeThresholds(struct FarmData data, struct Thresholds limits) {
    struct AlertStatus alerts;
    
    // Initialize all alerts to 0 (no alert)
    alerts.lowMoisture = 0;
    alerts.highTemp = 0;
    alerts.lowHumidity = 0;
    alerts.lowWater = 0;
    
    // Compare each parameter against thresholds
    if (data.soilMoisture < limits.minSoilMoisture) {
        alerts.lowMoisture = 1;
    }
    
    if (data.temperature > limits.maxTemperature) {
        alerts.highTemp = 1;
    }
    
    if (data.humidity < limits.minHumidity) {
        alerts.lowHumidity = 1;
    }
    
    if (data.waterLevel < limits.minWaterLevel) {
        alerts.lowWater = 1;
    }
    
    return alerts;
}

// ============================================================================
// ALERT GENERATION MODULE FUNCTIONS
// ============================================================================

void generateAlerts(struct AlertStatus alerts) {
    int alertCount = 0;
    
    if (alerts.lowMoisture) {
        printf("\n⚠️  ALERT: Soil moisture critically low!\n");
        printf("    Status: IMMEDIATE ATTENTION REQUIRED\n");
        alertCount++;
    }
    
    if (alerts.highTemp) {
        printf("\n⚠️  ALERT: High temperature detected!\n");
        printf("    Status: HEAT STRESS RISK\n");
        alertCount++;
    }
    
    if (alerts.lowHumidity) {
        printf("\n⚠️  ALERT: Low humidity levels!\n");
        printf("    Status: MOISTURE DEFICIT WARNING\n");
        alertCount++;
    }
    
    if (alerts.lowWater) {
        printf("\n⚠️  ALERT: Water tank level low!\n");
        printf("    Status: REFILL NEEDED\n");
        alertCount++;
    }
    
    if (alertCount == 0) {
        printf("\n✓ All parameters within safe operating range.\n");
        printf("  No alerts at this time.\n");
    }
}

// ============================================================================
// RECOMMENDATION ENGINE FUNCTIONS
// ============================================================================

void generateRecommendations(struct FarmData data, struct AlertStatus alerts) {
    int recommendationCount = 0;
    
    // Soil moisture recommendations
    if (alerts.lowMoisture) {
        printf("\n📋 RECOMMENDATION #%d: IRRIGATION REQUIRED\n", ++recommendationCount);
        printf("   Action: Initiate irrigation immediately\n");
        printf("   Target: Raise soil moisture above 30%%\n");
        printf("   Current: %d%%\n", data.soilMoisture);
    }
    
    // Temperature recommendations
    if (alerts.highTemp) {
        printf("\n📋 RECOMMENDATION #%d: HEAT MANAGEMENT\n", ++recommendationCount);
        printf("   Action: Provide shade or increase ventilation\n");
        printf("   Monitor: Watch for signs of heat stress in crops\n");
        printf("   Current: %d°C (Safe limit: 35°C)\n", data.temperature);
    }
    
    // Humidity recommendations
    if (alerts.lowHumidity) {
        printf("\n📋 RECOMMENDATION #%d: HUMIDITY CONTROL\n", ++recommendationCount);
        printf("   Action: Increase watering frequency\n");
        printf("   Consider: Mulching to retain moisture\n");
        printf("   Current: %d%% (Safe limit: 40%%)\n", data.humidity);
    }
    
    // Water level recommendations
    if (alerts.lowWater) {
        printf("\n📋 RECOMMENDATION #%d: WATER SUPPLY\n", ++recommendationCount);
        printf("   Action: Refill water storage tank\n");
        printf("   Priority: HIGH - Prevents irrigation disruption\n");
        printf("   Current: %d%% (Minimum: 20%%)\n", data.waterLevel);
    }
    
    // Combined condition recommendations
    if (alerts.lowMoisture && alerts.highTemp) {
        printf("\n📋 RECOMMENDATION #%d: CRITICAL - DROUGHT RISK\n", ++recommendationCount);
        printf("   Action: URGENT irrigation AND heat protection needed\n");
        printf("   Alert: Combined low moisture and high heat detected\n");
        printf("   Risk Level: SEVERE\n");
    }
    
    if (recommendationCount == 0) {
        printf("\n✓ Farm conditions are optimal.\n");
        printf("  Continue regular monitoring and maintenance.\n");
        printf("  No immediate action required.\n");
    }
}

// ============================================================================
// DASHBOARD OUTPUT MODULE FUNCTIONS
// ============================================================================

void displayDashboard(struct FarmData data) {
    printSeparator();
    printf("         FARM MONITORING DASHBOARD - LIVE READINGS\n");
    printSeparator();
    
    printf("\n📍 Farm Zone: %s\n", data.farmZone);
    printf("\n┌─────────────────────────────────────────────────────────┐\n");
    printf("│  PARAMETER              VALUE           STATUS          │\n");
    printf("├─────────────────────────────────────────────────────────┤\n");
    
    // Soil Moisture
    printf("│  Soil Moisture          %3d%%            ", data.soilMoisture);
    if (data.soilMoisture < 30) {
        printf("⚠️  LOW      │\n");
    } else if (data.soilMoisture < 60) {
        printf("✓ GOOD     │\n");
    } else {
        printf("✓ OPTIMAL  │\n");
    }
    
    // Temperature
    printf("│  Temperature            %3d°C           ", data.temperature);
    if (data.temperature > 35) {
        printf("⚠️  HIGH     │\n");
    } else if (data.temperature > 25) {
        printf("✓ GOOD     │\n");
    } else {
        printf("✓ OPTIMAL  │\n");
    }
    
    // Humidity
    printf("│  Humidity               %3d%%            ", data.humidity);
    if (data.humidity < 40) {
        printf("⚠️  LOW      │\n");
    } else if (data.humidity < 70) {
        printf("✓ GOOD     │\n");
    } else {
        printf("✓ OPTIMAL  │\n");
    }
    
    // Water Level
    printf("│  Water Tank Level       %3d%%            ", data.waterLevel);
    if (data.waterLevel < 20) {
        printf("⚠️  LOW      │\n");
    } else if (data.waterLevel < 50) {
        printf("✓ GOOD     │\n");
    } else {
        printf("✓ OPTIMAL  │\n");
    }
    
    printf("└─────────────────────────────────────────────────────────┘\n");
}

void displaySystemStatus(struct AlertStatus alerts) {
    int totalAlerts = alerts.lowMoisture + alerts.highTemp + 
                      alerts.lowHumidity + alerts.lowWater;
    
    printf("\n");
    printSeparator();
    printf("SYSTEM STATUS SUMMARY\n");
    printSeparator();
    
    if (totalAlerts == 0) {
        printf("\n✓ System Status: ALL CLEAR\n");
        printf("  Farm conditions are within safe operating parameters.\n");
    } else {
        printf("\n⚠️  System Status: ATTENTION REQUIRED\n");
        printf("  Total Active Alerts: %d\n", totalAlerts);
        printf("  Please review recommendations above.\n");
    }
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

void printSeparator() {
    printf("================================================================\n");
}

void clearScreen() {
    // Cross-platform screen clear
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();  // Consume newline from previous input
    getchar();  // Wait for user to press Enter
}

/*
================================================================================
END OF PROGRAM

TESTING NOTES:
- Test with manual input using valid values
- Test with manual input using invalid values (negative, >100, etc.)
- Test simulation mode multiple times
- Verify all alerts trigger correctly
- Verify recommendations match the alerts
- Check dashboard displays properly

EXTENSION IDEAS:
- Add multiple farm zones support using arrays
- Implement data logging to file
- Add historical trend analysis
- Include weather forecast integration
- Add SMS/email alert notifications (simulation)
================================================================================
*/