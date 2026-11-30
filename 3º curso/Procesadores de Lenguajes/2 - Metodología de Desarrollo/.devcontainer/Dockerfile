# Due to the build block in the devcontainer.json, GitHub Codespaces runs:
#            docker build -f .devcontainer/Dockerfile .
# The resulting image becomes your Codespace environment

# FROM specifies the parent image on which the generated Docker image will be based. 
FROM mcr.microsoft.com/devcontainers/base:ubuntu-22.04

# Sets an environment variable inside the image and applies to all subsequent commandsAvoid interactive apt prompts
# It means: "Never ask me questions. Just use defaults."
ENV DEBIAN_FRONTEND=noninteractive

# RUN executes a command at "image build time"
RUN apt update && \
    apt install -y \
    build-essential \
    flex \
    bison \
    libfl-dev
