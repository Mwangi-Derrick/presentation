# Smart Farm Monitoring and Advisory System (SFMAS)

## 📋 Project Overview

**Course:** EEC 2202 - Structured Programming  
**Institution:** Jomo Kenyatta University of Agriculture and Technology (JKUAT)  
**Department:** Electrical & Electronic Engineering  
**Academic Year:** 2024/2025

The Smart Farm Monitoring and Advisory System (SFMAS) is a C-programming-based simulation that monitors critical agricultural parameters and provides intelligent recommendations to farmers. The system demonstrates the practical application of structured programming concepts to solve real-world agricultural challenges.

---

## 🎯 Project Objectives

### Main Objective
To design a C-based simulation of a smart farm monitoring system capable of tracking environmental parameters and generating advisory alerts based on predefined thresholds.

### Specific Objectives
1. Simulate sensor readings for farm parameters (soil moisture, temperature, humidity, water level)
2. Process readings using C structures, functions, and conditional logic
3. Implement rule-based recommendations for farmers
4. Demonstrate scalability to full IoT and cloud-based platforms
5. Present processed data through a terminal-based dashboard

---

## 🏗️ System Architecture

The system follows a three-layer architecture:

```
┌─────────────────────────────────┐
│    User Interface Layer         │ ← Input/Output handling
├─────────────────────────────────┤
│    Application Logic Layer      │ ← Processing & Analysis
├─────────────────────────────────┤
│    Data Storage Layer           │ ← Structures & Arrays
└─────────────────────────────────┘
```

### Major Components:
- **Input Module** - Collects farm data (manual or simulated)
- **Data Validation Module** - Ensures data integrity
- **Data Storage Module** - Organizes data using C structures
- **Threshold Comparison Module** - Analyzes parameters against safety limits
- **Alert Generation Module** - Creates warning messages
- **Recommendation Engine** - Generates actionable farming advice
- **Dashboard Output Module** - Displays information clearly

---

## 💻 System Requirements

### Minimum Requirements:
- **Operating System:** Windows, Linux, or macOS
- **Compiler:** GCC (GNU Compiler Collection) or any standard C compiler
- **Memory:** 512 MB RAM minimum
- **Storage:** 10 MB free disk space

### Software Dependencies:
- Standard C library (stdio.h, stdlib.h, string.h, time.h)
- Terminal/Command prompt access

---

## 🚀 Installation & Setup

### Step 1: Download the Source Code
Save the program file as `sfmas.c` in your desired directory.

### Step 2: Compile the Program

**For Windows (using MinGW or GCC):**
```bash
gcc sfmas.c -o sfmas.exe
```

**For Linux/macOS:**
```bash
gcc sfmas.c -o sfmas
```

### Step 3: Verify Compilation
If compilation is successful, you'll see no error messages and the executable file will be created.

---

## ▶️ How to Run the Program

### Windows:
```bash
sfmas.exe
```

### Linux/macOS:
```bash
./sfmas
```

### Alternative (if executable doesn't work):
```bash
gcc sfmas.c -o sfmas && ./sfmas
```

---

## 📖 User Guide

### Starting the Program
1. Run the compiled executable
2. Read the welcome message
3. Press Enter to continue

### Input Mode Selection
You'll be prompted to choose an input mode:

**Option 1: Manual Input**
- Enter your own sensor values
- Useful for testing specific scenarios
- Allows custom farm zone names

**Option 2: Simulation Mode**
- System auto-generates realistic random values
- Quick testing and demonstration
- Uses default farm zone name

### Entering Data (Manual Mode)
When prompted, enter the following values:

1. **Farm Zone Name** - Any descriptive name (e.g., "Main Field A")
2. **Soil Moisture** - Percentage value (0-100)
3. **Temperature** - Degrees Celsius (-10 to 60)
4. **Humidity** - Percentage value (0-100)
5. **Water Tank Level** - Percentage value (0-100)

### Understanding the Dashboard

The dashboard displays:
- **Current readings** for all parameters
- **Status indicators:**
  - ✓ OPTIMAL - Best conditions
  - ✓ GOOD - Acceptable conditions
  - ⚠️ LOW/HIGH - Action may be needed

### Reading Alerts
Alerts appear when parameters exceed safe thresholds:
- **Low Soil Moisture** - Below 30%
- **High Temperature** - Above 35°C
- **Low Humidity** - Below 40%
- **Low Water Level** - Below 20%

### Following Recommendations
The system provides specific actions to take for each alert, including:
- Irrigation requirements
- Heat management strategies
- Humidity control methods
- Water supply maintenance
- Combined risk warnings

### Continuing Monitoring
After viewing results:
- Press 'y' or 'Y' to perform another check
- Press 'n' or 'N' to exit the program

---

## 🧪 Testing Guide

### Test Case 1: Optimal Conditions
**Input (Manual Mode):**
- Soil Moisture: 65%
- Temperature: 28°C
- Humidity: 60%
- Water Level: 70%

**Expected Output:**
- All parameters show ✓ OPTIMAL or ✓ GOOD
- "ALL CLEAR" status
- No alerts or recommendations

### Test Case 2: Low Soil Moisture
**Input (Manual Mode):**
- Soil Moisture: 25%
- Temperature: 30°C
- Humidity: 50%
- Water Level: 60%

**Expected Output:**
- Alert: "Soil moisture critically low"
- Recommendation: "Irrigation required"
- Status shows 1 active alert

### Test Case 3: Multiple Hazards
**Input (Manual Mode):**
- Soil Moisture: 20%
- Temperature: 38°C
- Humidity: 35%
- Water Level: 15%

**Expected Output:**
- 4 separate alerts
- Multiple recommendations
- Critical drought risk warning
- Status shows multiple active alerts

### Test Case 4: Invalid Data
**Input (Manual Mode):**
- Soil Moisture: 150% (invalid)
- Temperature: 25°C
- Humidity: -10% (invalid)
- Water Level: 50%

**Expected Output:**
- Validation error messages
- Program asks to try again
- No dashboard displayed

### Test Case 5: Simulation Mode
**Action:** Select option 2 (Simulation Mode)

**Expected Output:**
- Random realistic values generated
- Dashboard displays automatically
- Alerts/recommendations based on generated values

---

## 🔧 Troubleshooting

### Problem: "Command not found" error
**Solution:** Make sure you're in the correct directory where the executable is located. Use `cd` command to navigate.

### Problem: Compilation errors
**Solution:** 
- Check that GCC is installed: `gcc --version`
- Verify the source file name is correct
- Ensure no syntax errors in code

### Problem: Program crashes on input
**Solution:** 
- Ensure you're entering numeric values for parameters
- Don't enter text where numbers are expected
- Keep values within valid ranges

### Problem: Screen doesn't clear properly
**Solution:** This is normal - the clear screen feature works differently on different systems. Functionality is not affected.

### Problem: Special characters (⚠️, ✓) don't display
**Solution:** 
- Update terminal to support UTF-8
- Or ignore - program still works, just with different symbols
- Windows users: Use Windows Terminal instead of CMD

---

## 📊 Program Features Summary

| Feature | Description | Implementation |
|---------|-------------|----------------|
| **Data Input** | Manual or simulated sensor data | scanf() / rand() |
| **Data Validation** | Checks value ranges | Conditional logic |
| **Threshold Analysis** | Compares against safety limits | if/else statements |
| **Alert System** | Warns of hazardous conditions | Boolean flags |
| **Recommendations** | Provides farming advice | Rule-based engine |
| **Dashboard** | Visual data presentation | Formatted printf() |
| **Multi-monitoring** | Continuous operation | while loop |

---

## 📚 Technical Documentation

### Data Structures Used

**1. struct FarmData**
```c
Stores: soilMoisture, temperature, humidity, waterLevel, farmZone
Purpose: Organize all farm parameter readings
```

**2. struct Thresholds**
```c
Stores: minSoilMoisture, maxTemperature, minHumidity, minWaterLevel
Purpose: Define safety limits for analysis
```

**3. struct AlertStatus**
```c
Stores: lowMoisture, highTemp, lowHumidity, lowWater (Boolean flags)
Purpose: Track which parameters are out of range
```

### Key Functions

| Function | Purpose | Module |
|----------|---------|--------|
| `getUserInput()` | Collect manual sensor data | Input Module |
| `generateSimulatedData()` | Create random realistic values | Input Module |
| `validateFarmData()` | Check data validity | Validation Module |
| `analyzeThresholds()` | Compare against limits | Threshold Comparison |
| `generateAlerts()` | Create warning messages | Alert Generation |
| `generateRecommendations()` | Provide farming advice | Recommendation Engine |
| `displayDashboard()` | Show formatted output | Dashboard Output |

---

## 🌟 Future Enhancements

### Potential Extensions:
1. **Multi-field Support** - Monitor multiple farm zones simultaneously using arrays
2. **Data Logging** - Save readings to file for historical analysis
3. **Trend Analysis** - Calculate averages and detect patterns over time
4. **Weather Integration** - Include forecast data in recommendations
5. **Hardware Integration** - Connect to actual Arduino/Raspberry Pi sensors
6. **Cloud Dashboard** - Web-based visualization using IoT platforms
7. **SMS Alerts** - Automated notifications via mobile networks
8. **AI Predictions** - Machine learning for yield forecasting

---
## 👥 Group Members

| Name | Registration Number 
| :--- | :--- 
| Mninh Charles Kiama | ENE211-0009/2023 
| Muhiri Derrick Mwangi | ENE211-0016/2023 
| Odhiambo Oloo James | ENE211-0040/2024 
| Jushuh Watuia Maingi | ENE211-0049/2024 
| Muthee Geoffrey Kamuka | ENE211-0201/2024 
| Omondi Kevin Otieno | ENE211-0049/2024 

---


---

## 📄 License & Academic Integrity

This project is submitted as coursework for EEC 2202 - Structured Programming at JKUAT. All code is original work by the listed group members. The system is designed for educational purposes to demonstrate structured programming concepts.

---

## 🙏 Acknowledgments

- **JKUAT Department of Electrical & Electronic Engineering** - For providing the learning opportunity
- **Course Instructor** - For guidance and feedback
- **Agricultural Extension Officers** - For insights into real farming challenges
- **Open Source Community** - For C programming resources and documentation

---

## 📅 Version History

| Version | Date | Changes |
|---------|------|---------|
| 1.0 | 1/26/2026 | Initial release with core functionality |

---

**Last Updated:** January 2025  
**Project Status:** ✅ Complete and Tested

---

## Quick Reference Card

### Compilation
```bash
gcc sfmas.c -o sfmas
```

### Execution
```bash
./sfmas    # Linux/Mac
sfmas.exe  # Windows
```

### Safe Parameter Ranges
- Soil Moisture: ≥ 30%
- Temperature: ≤ 35°C
- Humidity: ≥ 40%
- Water Level: ≥ 20%

### Input Modes
1. Manual - Custom values
2. Simulation - Auto-generated

---

**End of README**