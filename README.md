
# Smart Event Registration & Management System (SERMS)

A console-based event registration and management system developed using C programming language.

## About the Project

SERMS is designed to simplify event management and student registration. It provides separate interfaces for administrators and students, allowing event management and participant registration through a menu-driven system.

## Features

### Admin Panel
- Admin authentication
- Add, view, update and delete events
- Search events by Event ID
- View participant lists
- Search and delete participants

### Student Portal
- Register for events
- View personal registrations
- Update registration information
- Cancel event registrations

### Data Management
- Structure-based data organization
- Binary file storage
- Duplicate registration checking
- Event existence validation

## Technologies Used

- C Programming Language
- Standard C Libraries
- Structures
- Functions
- File Handling
- Binary Files (.dat)

## Project Structure

```text
SERMS/
├── src/
│   └── main.c
├── docs/
│   └── project-overview.md
├── assets/
│   └── screenshots/
├── .gitignore
├── LICENSE
├── README.md
└── CONTRIBUTING.md
```

## Installation & Execution

### 1. Clone the repository

```bash
git clone https://github.com/YOUR-USERNAME/smart-event-registration-management-system.git
```

### 2. Navigate to the project

```bash
cd smart-event-registration-management-system
```

### 3. Compile

```bash
gcc src/main.c -o serms
```

### 4. Run

Windows:

```bash
serms.exe
```

Linux/macOS:

```bash
./serms
```

## Default Admin Credentials

This project currently uses demonstration credentials.

Do not use these credentials for a real deployment.

## Project Information

- Project Name: Smart Event Registration & Management System
- Group: WhiteRose
- Language: C
- Project Type: Academic Project

## Future Improvements

- Improved input validation
- Better authentication and security
- Database integration
- Improved data management
- Modular source-code architecture
- Graphical user interface

## License

This project is licensed under the MIT License.
