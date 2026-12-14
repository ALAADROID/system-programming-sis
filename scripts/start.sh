#!/usr/bin/env bash

set -euo pipefail

# Load environment variables
set -a
source .env
set +a

# Docker resource names
NETWORK_NAME="sis-network"
DB_CONTAINER="sis-postgres"
DB_VOLUME="sis-postgres-data"

# Track resources created by this script
NETWORK_CREATED=false
DB_CONTAINER_CREATED=false

# Cleanup on failure
cleanup() {
    local exit_code=$?
    trap - EXIT

    if [[ "$exit_code" -ne 0 ]]; then
        echo "Startup failed. Cleaning up..."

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

# Validate environment variables
: "${POSTGRES_DB:?Missing POSTGRES_DB}"
: "${POSTGRES_USER:?Missing POSTGRES_USER}"
: "${POSTGRES_PASSWORD:?Missing POSTGRES_PASSWORD}"
: "${DB_PORT:?Missing DB_PORT}"

echo "Starting Student Information System..."

# Create Docker network if it does not exist
if ! docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    docker network create --driver bridge "$NETWORK_NAME"
    NETWORK_CREATED=true
fi

# Create named volume if it does not exist
if ! docker volume inspect "$DB_VOLUME" >/dev/null 2>&1; then
    docker volume create "$DB_VOLUME"
fi

# Start PostgreSQL container if it does not exist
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
    # Start existing container if stopped
    if [ "$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER")" != "true" ]; then
        docker start "$DB_CONTAINER"
    fi
fi

# Wait for PostgreSQL readiness
echo "Waiting for PostgreSQL..."

for attempt in {1..30}; do
    if docker exec "$DB_CONTAINER" \
        pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB"; then
        echo "PostgreSQL is ready!"
        break
    fi

    if [ "$attempt" -eq 30 ]; then
        echo "Error: PostgreSQL did not become ready."
        exit 1
    fi

    sleep 2
done
