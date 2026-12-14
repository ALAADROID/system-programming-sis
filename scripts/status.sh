#!/usr/bin/env bash

set -euo pipefail

# Docker resource names
APP_CONTAINER="sis-app"
DB_CONTAINER="sis-postgres"
NETWORK_NAME="sis-network"
DB_VOLUME="sis-postgres-data"

echo "Student Information System Status"
echo "---------------------------------"

# Check application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker inspect -f 'Application: {{.State.Status}}' "$APP_CONTAINER"
else
    echo "Application: Not created"
fi

# Check PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker inspect -f 'PostgreSQL: {{.State.Status}}' "$DB_CONTAINER"
else
    echo "PostgreSQL: Not created"
fi

# Check Docker network
if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
    echo "Network: Exists"
else
    echo "Network: Not created"
fi

# Check database volume
if docker volume inspect "$DB_VOLUME" >/dev/null 2>&1; then
    echo "Database Volume: Exists"
else
    echo "Database Volume: Not created"
fi
