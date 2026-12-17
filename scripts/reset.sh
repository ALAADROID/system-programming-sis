#!/usr/bin/env bash

set -euo pipefail

APP_CONTAINER="sis-app"
DB_CONTAINER="sis-postgres"
NETWORK_NAME="sis-network"
DB_VOLUME="sis-postgres-data"

echo "Resetting Student Information System..."

# Remove application container
docker rm -f "$APP_CONTAINER" 2>/dev/null || true

# Remove database container
docker rm -f "$DB_CONTAINER" 2>/dev/null || true

# Remove network
docker network rm "$NETWORK_NAME" 2>/dev/null || true

# Remove database volume (permanent data deletion)
docker volume rm "$DB_VOLUME" 2>/dev/null || true

echo "System reset completed successfully."
