# 🏥 Hospital Management System

A simple **Hospital Management System** developed using **C Programming Language**. This project helps manage hospital and patient records through a terminal-based interface.

## 📌 Features

* Store hospital details
* Store patient records
* Sort hospitals by:

  * Price
  * Beds
  * Name
  * Rating
* Search hospitals by city
* Search hospitals within a budget range
* Emergency hospital lookup
* Permanent data storage using file handling

## 🛠️ Technologies Used

* C Programming
* Structures
* Arrays
* File Handling
* Bubble Sort
* Searching Algorithms

## 📂 Project Structure

```text
Hospital-Management-System/
│
├── hospital_management.c
├── hospitals.txt
├── patients.txt
└── README.md
```

## 🏗️ Data Structures

### Hospital Structure

```c
struct Hospital {
    char name[50];
    char city[50];
    int beds;
    float price;
    float rating;
    int reviews;
};
```

### Patient Structure

```c
struct Patient {
    char name[50];
    int age;
};
```

## ⚙️ Functionalities

### 1. Display Hospital Data

Shows all hospital records.

### 2. Display Patient Data

Shows all patient records.

### 3. Sort Hospitals

Hospitals can be sorted by:

* Price
* Beds
* Name
* Rating

### 4. Search Hospitals

Users can search hospitals:

* By city
* By price range

### 5. Emergency Feature

Displays the nearest or best-rated hospital during emergencies.

## 💾 File Handling

The system uses:

* `hospitals.txt` → stores hospital records
* `patients.txt` → stores patient records

Data is automatically:

* loaded during startup
* saved before exiting

##  How to Run

### Compile

```bash
gcc hospital_management.c -o hospital
```

### Run

```bash
./hospital
```

## 📋 Sample Menu

```text
===== HOSPITAL MANAGEMENT MENU =====
1. Print Hospital Data
2. Print Patient Data
3. Sort by Price
4. Sort by Beds
5. Sort by Name
6. Sort by Rating
7. Search by City
8. Search by Price Range
9. Emergency Hospital
10. Exit
```

## 📚 Concepts Used

* Structures
* Functions
* Arrays
* File Handling
* Bubble Sort
* Searching
* String Handling

## ✅ Advantages

* Easy to use
* Permanent data storage
* Efficient hospital searching
* Organized patient management

## ❌ Limitations

* Console-based interface
* Fixed patient capacity
* Bubble sort is slower for large datasets

## 🚀 Future Improvements

* GUI-based application
* Database integration
* Online appointment booking
* Login authentication
* Real-time hospital updates


