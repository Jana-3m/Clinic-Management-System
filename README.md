# Clinic Management System (C)

This is a **Clinic Management System** implemented in **C**, designed to simulate a simple hospital/clinic appointment system.
It features **Admin Mode** for staff and **User Mode** for patients.
It makes use of linked lists to load and store patient's data during run time, with data persistence using text files.

---

## Features

### Admin Mode
- View all patients and their records
- Add a new patient
- Edit patient details (username, name, age, gender, reservations)
- Reserve appointments for patients
- Cancel existing reservations

### User Mode
- View today’s available & booked reservations.
- View personal record (name, age, gender, reservations)

### Persistence
- Patient data and reservations are stored in `users.txt`
- Data is loaded automatically at program start
- Changes are saved automatically on exit

---

## How It Works
- **Time slots available (5 total):**
  - 2:00 – 2:30 pm  
  - 2:30 – 3:00 pm  
  - 3:00 – 3:30 pm  
  - 4:00 – 4:30 pm  
  - 4:30 – 5:00 pm  

- Reservations are tracked using an array (`slotTaken[]`) and each patient’s `reservations[5]`.
- Admin password (default): `1234`
- After 3 unsuccessful admin password attempts you are denied access and redirected to General Menu

---

## Files Structure

├── Clinic Management System.c
├── users.txt    
└── README.md

