#!/bin/sh
DOCKER_NAME=up_cp_generator_dev
DOCKER_TAG="latest"

DOCKER_BUILDKIT=1 docker build --no-cache -t $DOCKER_NAME:$DOCKER_TAG -f Dockerfile.dev ./..
# DOCKER_BUILDKIT=1 docker build -t $DOCKER_NAME:$DOCKER_TAG -f Dockerfile.dev ./..