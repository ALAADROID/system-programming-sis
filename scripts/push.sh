#!/usr/bin/env bash

set -euo pipefail

DOCKER_USERNAME="alaadroid"
IMAGE_NAME="sis-project-app"
LOCAL_IMAGE="sis-app:latest"

REMOTE_IMAGE="docker.io/${DOCKER_USERNAME}/${IMAGE_NAME}"

echo "Preparing Docker images..."

# Verify local image exists
docker image inspect "$LOCAL_IMAGE" >/dev/null

# Create Docker Hub tags
docker tag "$LOCAL_IMAGE" "${REMOTE_IMAGE}:v1.0"
docker tag "$LOCAL_IMAGE" "${REMOTE_IMAGE}:latest"

# Push images
docker push "${REMOTE_IMAGE}:v1.0"
docker push "${REMOTE_IMAGE}:latest"

echo "Images pushed successfully!"
