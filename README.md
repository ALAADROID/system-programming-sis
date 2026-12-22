# Student Information System (SIS)

![C++](https://img.shields.io/badge/C++-17-00599C)
![PostgreSQL](https://img.shields.io/badge/PostgreSQL-libpqxx-336791)
![Docker](https://img.shields.io/badge/Docker-Compose%20%2F%20CLI-2496ED)
![CMake](https://img.shields.io/badge/Build-CMake-064F8C)
![Bash](https://img.shields.io/badge/Automation-Bash-4EAA25)
![Release](https://img.shields.io/badge/Release-v1.0-brightgreen)
![License](https://img.shields.io/badge/License-MIT-blue)
![University Project](https://img.shields.io/badge/University-System%20Programming-informational)

An individual System Programming term project built with C++17, PostgreSQL (`libpqxx`), CMake, Docker, and Bash automation scripts, featuring CRUD student record management, input validation, integration tests, and containerized deployment.

## Features
- Add, list, update and delete student records.
- PostgreSQL integration using libpqxx.
- Input validation and exception handling.
- Database integration tests.
- Docker containers and Bash orchestration.

## Technologies
C++17, CMake, PostgreSQL, libpqxx, Docker, Bash, GitHub Actions.

## Quick Start
```bash
cp .env.example .env
# Edit .env and set a secure password
./scripts/start.sh
docker exec -it sis-app ./build/sis-app
```

## Run Tests
```bash
docker exec sis-app ./build/sis-tests
```

## Management
```bash
./scripts/status.sh
./scripts/stop.sh
```

**Warning:** `./scripts/reset.sh` permanently deletes the database volume and its data.

## Docker Hub
https://hub.docker.com/r/alaadroid/sis-project-app

Available tags: `v1.0`, `latest`.

## Documentation
- [Installation Guide](INSTALL.md)
- [User Manual](MANUAL.md)

## Troubleshooting

- If the application cannot connect to PostgreSQL, check the containers:
  `./scripts/status.sh`
- If the database is not ready, wait a few seconds and check its logs:
  `docker logs sis-postgres`
- If environment variables are missing, verify that `.env` exists and
  contains the required database settings.
- If the application image is outdated, rebuild it using:
  `./scripts/start.sh`
