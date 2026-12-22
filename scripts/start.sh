#!/usr/bin/env bash

set -euo pipefail

# Locate project directory
SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
cd "$PROJECT_DIR"

# Load environment variables
set -a
# shellcheck disable=SC1091
source .env
set +a

# Docker resource names
NETWORK_NAME="sis-network"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"
DB_VOLUME="sis-postgres-data"
APP_IMAGE="sis-app:latest"

NETWORK_CREATED=false
DB_CONTAINER_CREATED=false
APP_CONTAINER_CREATED=false

# Cleanup resources created by this script if startup fails
cleanup() {
    local exit_code=$?
    trap - EXIT

    if [[ "$exit_code" -ne 0 ]]; then
        echo "Startup failed. Cleaning up..."

        if [[ "$APP_CONTAINER_CREATED" == true ]]; then
            docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [[ "$DB_CONTAINER_CREATED" == true ]]; then
            docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [[ "$NETWORK_CREATED" == true ]]; then
            docker network rm "$NETWORK_NAME" >/dev/null 2>&1 || true
        fi
    fi

    exit "$exit_code"
}

trap cleanup EXIT

# Validate required environment variables
: "${POSTGRES_DB:?Missing POSTGRES_DB}"
: "${POSTGRES_USER:?Missing POSTGRES_USER}"
: "${POSTGRES_PASSWORD:?Missing POSTGRES_PASSWORD}"
: "${DB_PORT:?Missing DB_PORT}"
: "${DB_HOST:?Missing DB_HOST}"

echo "Starting Student Information System..."

# Create network if needed
if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network create --driver bridge "$NETWORK_NAME"
    NETWORK_CREATED=true
fi

# Create persistent database volume if needed
if ! docker volume inspect "$DB_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DB_VOLUME"
fi

# Create or start PostgreSQL
if ! docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        -p "${DB_PORT}:5432" \
        -e POSTGRES_DB="$POSTGRES_DB" \
        -e POSTGRES_USER="$POSTGRES_USER" \
        -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
        -v "$DB_VOLUME:/var/lib/postgresql" \
        postgres:latest

    DB_CONTAINER_CREATED=true
else
    if [[ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]]; then
        docker start "$DB_CONTAINER"
    fi
fi

# Wait for PostgreSQL
echo "Waiting for PostgreSQL..."

for attempt in {1..30}; do
    if docker exec "$DB_CONTAINER" \
        pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
        echo "PostgreSQL is ready!"
        break
    fi

    if [[ "$attempt" -eq 30 ]]; then
        echo "Error: PostgreSQL did not become ready."
        exit 1
    fi

    sleep 2
done

# Build application image
echo "Building C++ application image..."
DOCKER_BUILDKIT=1 docker build \
    --secret id=host-ca,src=/etc/ssl/certs/ca-certificates.crt \
    -t "$APP_IMAGE" .

# Recreate application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER"
fi

docker run -dit \
    --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --env-file .env \
    --entrypoint sleep \
    "$APP_IMAGE" infinity

APP_CONTAINER_CREATED=true

echo "Application container started!"
docker logs "$APP_CONTAINER"

echo "Student Information System is ready!"
