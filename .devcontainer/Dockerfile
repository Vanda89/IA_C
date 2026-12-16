FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

# Outils C / C++, images et Python
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    gcc \
    g++ \
    gdb \
    valgrind \
    make \
    binutils \
    ca-certificates \
    imagemagick \
    python3 \
    python3-venv \
    && rm -rf /var/lib/apt/lists/*

# Environnement Python isolé (Ubuntu 24.04 interdit pip sur le Python système)
RUN python3 -m venv /opt/venv
ENV PATH="/opt/venv/bin:$PATH"

# PyTorch en version CPU
RUN pip install --no-cache-dir \
    --index-url https://download.pytorch.org/whl/cpu \
    --extra-index-url https://pypi.org/simple \
    torch==2.5.1+cpu torchvision==0.20.1+cpu

# MNIST,
# - /opt/mnist/raw : les fichiers d'origine, pour PyTorch
# - /opt/mnist/pgm : 10 000 images d'entraînement et 2 000 de test en PGM, pour le C++
COPY export_mnist.py /opt/mnist/export_mnist.py
RUN python /opt/mnist/export_mnist.py \
    --root /opt/mnist/raw \
    --out /opt/mnist/pgm \
    --train 10000 \
    --test 2000