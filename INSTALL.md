# Installation Guide

## Requirements
- Ubuntu 22.04 or compatible Linux system
- Docker
- Git

## Setup
1. Clone the repository.
2. Enter the project directory.
3. Create the environment file:
   cp .env.example .env
4. Edit .env and configure the database password.
5. Start the system:
   ./scripts/start.sh

## Run the Application
docker exec -it sis-app ./build/sis-app

## Run Tests
docker exec sis-app ./build/sis-tests

## Stop the System
./scripts/stop.sh
