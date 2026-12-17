# Student Information System (SIS)

An individual System Programming term project built with C++17, PostgreSQL, Docker and Bash.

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
  `docker build -t sis-app:latest .`
