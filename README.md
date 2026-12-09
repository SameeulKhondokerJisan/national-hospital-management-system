# National Hospital & Medical Operations Management System

[![CI](https://github.com/SameeulKhondokerJisan/national-hospital-management-system/actions/workflows/ci.yml/badge.svg)](https://github.com/SameeulKhondokerJisan/national-hospital-management-system/actions/workflows/ci.yml)

## Overview
The National Hospital & Medical Operations Management System is a console-based healthcare management application written in C. The system simulates the core operations of a hospital including patient records, doctor management, appointment scheduling, pharmacy inventory, billing, and revenue analytics.

The system also includes authentication, logging, and file-based data storage to maintain hospital records.

## Features

### Authentication System
- Admin login with username and password
- Passwords stored as djb2 hashes (a simple teaching hash, not secure for real credentials)
- Automatic administrator initialization

### Patient Management
- Add patient records
- View patient information
- Store patient demographics and disease details

### Doctor Management
- Add doctor profiles
- View doctor records
- Track specialization and consultation fees

### Appointment Management
- Schedule appointments between patients and doctors
- Maintain appointment records with dates

### Pharmacy Inventory
- Add medicines to inventory
- Track medicine quantities and pricing
- Automatic low-stock alerts when inventory falls below reorder level

### Billing System
- Generate patient bills
- Combine treatment and medicine costs
- Record billing timestamps

### Revenue Analytics
The system analyzes billing data and provides statistical insights including:

- Total number of bills
- Average bill amount
- Variance
- Standard deviation

### Activity Logging
System operations are logged including:

- Admin login
- Patient registration
- Doctor additions
- Appointment scheduling
- Medicine inventory updates
- Billing generation
- Analytics generation
- System exit

## Technologies Used
- C Programming Language
- Standard C Libraries
- File-based persistent storage

## System Data Files

| File | Purpose |
|-----|-----|
| hospital_users.dat | Authentication records |
| patients.dat | Patient data |
| doctors.dat | Doctor records |
| appointments.dat | Appointment data |
| medicines.dat | Pharmacy inventory |
| bills.dat | Billing records |
| hospital_logs.txt | System activity logs |

## Build and run

Needs a C compiler (gcc or clang) and make.

```bash
make            # builds ./hospital_management_system with -std=c11 -Wall -Wextra -Wpedantic
./hospital_management_system
make test       # smoke test: wrong password, invalid menu input, normal exit, CRLF input, overlong entry
```

Without make: `gcc -std=c11 -O2 hospital_management_system.c -o hospital_management_system -lm`. The program creates its `.dat` data files and its log file on first run.

Every entry is read as a whole line and checked, so typing a letter where a number is expected asks again instead of looping forever. An entry longer than its field is refused and asked for again instead of being cut short, and input with Windows line endings works. GitHub Actions builds the program with gcc and clang, with warnings treated as errors, and runs the smoke test on every push and pull request.

## Project Report

Design and feature walkthrough: [docs/HMS-project-report.pdf](docs/HMS-project-report.pdf)

## Default Admin Login

Created automatically on first run.

Username: admin  
Password: admin123

The password is stored as a djb2 hash, which is fine for a classroom exercise but not for real accounts; change the default password before using the program with real data.

## Program Menu

1. Add Patient  
2. View Patients  
3. Add Doctor  
4. View Doctors  
5. Create Appointment  
6. Add Medicine  
7. View Medicines  
8. Generate Bill  
9. Revenue Analytics  
10. Exit  

## Learning Objectives

This project demonstrates:

- Hospital management system design
- File handling in C
- Authentication using hashing
- Healthcare workflow simulation
- Inventory management
- Billing systems
- Statistical analytics
- Console-based management applications

## Author
Jisan
