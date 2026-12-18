# 🚗 Car Parking Management System (C++ & Web Dashboard)

A complete **Car Parking Management System** built in **C++**, featuring both a **Console Application** (`PARKING.cpp`) and an interactive **Web Dashboard** (`parking_dashboard_connected.html`) powered by a custom **Local C++ HTTP Server** (`ParkingServer.cpp`).

---

## ✨ Features

### 1. Local C++ HTTP Server & Web Dashboard (`ParkingServer.cpp` + HTML)
- **Custom Winsock Server:** Built in C++ (`ws2_32`) running locally on `http://127.0.0.1:8080`.
- **Real-Time Sync & Persistence:** Uses REST endpoints (`GET /api/state` and `POST /api/state`) to save all parking slots, bookings, and history in `parking_data.json`.
- **Standalone Option:** You can also open `parking_dashboard_connected.html` directly in any browser if you just want to preview the dashboard UI.

### 2. Console Application (`PARKING.cpp`)
- **Automated Slot Allocation:** Automatically assigns the nearest available parking slot out of 30 slots.
- **Wrong-Slot Verification:** Checks whether the vehicle is parked in the assigned slot before confirming entry.
- **Duplicate Entry Prevention:** Blocks re-entry if a vehicle is already parked inside.
- **Dynamic Hourly Fee Calculation:** Uses `<ctime>` to track entry/exit timestamps and calculate parking fees (`₹20/hour`).
- **Slot Relocation & File Storage:** Allows changing parking slots via Token ID (`P-1001`, etc.) and saves records in `data.text` and `exit.text`.

---

## 🚀 How to Run

### Method 1: Run Web Dashboard with C++ Server (Recommended — Windows / Dev-C++)
1. Keep **`ParkingServer.cpp`** and **`parking_dashboard_connected.html`** in the **same folder**.
2. Open **`ParkingServer.cpp`** in **Dev-C++**.
3. Add the Winsock linker flag **`-lws2_32`**:
   - Go to **Tools → Compiler Options** (or **Project → Project Options → Parameters → Linker**).
   - Add `-lws2_32` and click **OK**.
4. **Compile & Run** (`F11`) `ParkingServer.cpp` (keep the black console window open).
5. Now open the dashboard:
   - Press **`Win + R`** on your keyboard, type `http://127.0.0.1:8080`, and press **Enter** (or open any browser and visit `http://127.0.0.1:8080`).

### Method 2: Open Standalone Dashboard (Without Server)
- Simply double-click **`parking_dashboard_connected.html`** to open the dashboard directly in your web browser.

### Method 3: Run Console Version (`PARKING.cpp`)
- Open **`PARKING.cpp`** in **Dev-C++** (or any C++ compiler) and press **Compile & Run (`F11`)**.

---

## 📸 Console Output Screenshots 

### Vehicle Entery Output
![Vehicle Entry](ENTRY.OUTPUT.jpeg)

### Vehicle Exit & Billing Output
![Vehicle Exit](EXIT.OUTPUT.jpeg)

---

## 👨‍💻 Author
**Krishna Kumar Khatik**  
B.Tech CSE Student | MITS Gwalior  
GitHub: [@KrishnaKumarkhatik96-droid](https://github.com)


 
