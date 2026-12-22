# User Manual

## Starting the System
Run:
./scripts/start.sh

## Opening the Application
Run:
docker exec -it sis-app ./build/sis-app

## Main Menu
The application provides the following operations:
1. Add a student.
2. List all students.
3. Update a student.
4. Delete a student.
0. Exit.

## Student Information
Each student record contains:
- ID (automatically generated)
- Name
- Surname
- Department
- Email

## Input Validation
- Required text fields cannot be empty.
- Email addresses must contain @.
- Duplicate email addresses are rejected.

## Running Tests
docker exec sis-app ./build/sis-tests

## Checking Status
./scripts/status.sh

## Stopping the System
./scripts/stop.sh

## Resetting the System
Run ./scripts/reset.sh to remove the containers, network and database volume.

Warning: Reset permanently deletes all stored student records.

## Database Persistence
Student records are stored in a Docker named volume named
`sis-postgres-data`.

Stopping the system with `./scripts/stop.sh` does not delete
the database volume, so student records remain available
when the system starts again.

## Resetting and Data Safety
Use `./scripts/reset.sh` only when you intentionally want
to remove the database volume and permanently delete all
stored student records.

If you want to stop the application without losing data,
use `./scripts/stop.sh` instead.
