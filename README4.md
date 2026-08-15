Library Management System

CloudExify Summer Internship 2026, Project 4 

Name:Radhiyeh Nasir
Intern ID:CX-INT-2026-CPP-0295

## Description

A console-based Library Management System built in C++ — the capstone project of the internship. It combines structs, vectors, pointers, real date-based fine calculation, and file persistence into a complete system for managing books, members, and borrowing activity, with validation rules that mirror how a real library would operate.

## Features

- **Add Book** — title, author, ISBN, total copies, and price; rejects duplicate ISBNs
- **Add Member** — name and email, with email format validation and duplicate-email rejection
- **Issue Book** — uses pointers to locate and directly update book/member records; enforces a 3-book limit per member and blocks re-issuing a book already out to the same member; sets a 14-day due date
- **Return Book** — calculates real overdue fines based on actual calendar days between due date and return date (Rs 5/day), not a placeholder value
- **Search Book** — matches by title or ISBN substring
- **View All Books / View Members** — formatted, aligned tables
- **Member History** — full borrowing history for a single member, including fines and return status
- **Finance Report** — total books, members, issues, returns, fines collected, and total library inventory value
- **Save / Load Data** — persists books, members, and issue records across three separate files
- **Full input validation** — invalid numeric input, negative values, and malformed emails are all caught without crashing or infinite-looping

## Pointers & Structs Usage

This project is built around three structs (`Book`, `Member`, `Issue`) stored in vectors. Lookups are done through `findbook()` and `findmem()`, both of which return pointers (`Book*`, `Member*`) directly into the vector's data. Issuing and returning books modifies these records in place through the pointer using `->`, rather than working on copies — the same approach used in the Banking System project, extended here to a system with three interacting record types instead of one.

## How to Run

### Requirements
- A C++ compiler (e.g. g++, or Code::Blocks/Dev-C++ with MinGW)

### Compile and run (command line)
```bash
g++ library.cpp -o library
./library        # Mac/Linux
library.exe      # Windows
```

### Or using Code::Blocks / Dev-C++
1. Open the `.cpp` file
2. Build/Compile: `Ctrl + F9`
3. Run: `Ctrl + F10`

## How to Use

1. Choose an option from the menu (1-12)
2. **Add Book** and **Add Member** first to populate the system
3. **Issue Book** using a valid Book ID and Member ID
4. **Return Book** to close out an issue and calculate any overdue fine
5. **Search Book**, **View All Books**, **View Members**, and **Member History** to browse data
6. **Finance Report** for an overview of library activity and value
7. **Save Data** before exiting to keep all records
8. **Load Data** to restore previously saved records
9. **Exit** to quit

---

## CloudExify C++ Internship — Full Submission Summary

All four projects completed across Month 1 and Month 2:

| Project | Description | Repository |
|---|---|---|
| 1 | Number Guessing Game | [CloudExify-Project-1](https://github.com/radhiyeh-nasir/CloudExify-Project-1) |
| 2 | Student Record System (structs) | [CloudExify-Project-2](https://github.com/radhiyeh-nasir/CloudExify-Project-2) |
| 3 | Simple Banking System (pointers) | [CloudExify-Project-3](https://github.com/radhiyeh-nasir/CloudExify-Project-3) |
| 4 | Library Management System (final) | [CloudExify-Project-4](https://github.com/radhiyeh-nasir/CloudExify-Project-4) |

### What I Learned

Across these four projects I went from basic I/O and control flow to building a multi-entity system with persistent storage. Key concepts covered:
- Core C++ syntax, loops, and functions (Project 1)
- Structs and arrays of structs for grouping related data, plus bubble sort (Project 2)
- Pointers and the `->` operator for directly modifying data through references instead of copies (Project 3)
- Combining structs, vectors, and pointers across multiple interacting data types, along with real date arithmetic for fine calculation and layered input validation to make the system behave realistically (Project 4)

### Challenges Faced

The biggest challenge across the internship was learning pointers and how they interact with structs — understanding the difference between working with a copy of data versus a pointer that lets you modify the original record directly (using `->` instead of `.`) took the most practice, especially once the Banking and Library systems required finding and updating records stored in vectors rather than simple standalone variables.

## Notes

All four projects were built independently using the CloudExify project guides as structural references only. All logic, code style, validation rules, and bonus features were implemented by the author.
