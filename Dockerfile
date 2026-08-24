FROM python:3.12-slim

# Install C++ build tools and CMake
RUN apt-get update && \
    apt-get install -y \
    g++ \
    cmake \
    make \
    && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /app

# Copy Python dependencies
COPY requirements.txt .

RUN pip install --no-cache-dir -r requirements.txt

# Copy project files
COPY api ./api
COPY routing-engine ./routing-engine
COPY data ./data
RUN echo "=== C++ SOURCE FILES ===" && \
    find /app/routing-engine/src -maxdepth 1 -type f -print

# Remove any local CMake build files
RUN rm -rf routing-engine/build

# Build C++ routing engine
RUN cmake -S routing-engine -B routing-engine/build && \
    cmake --build routing-engine/build

# Expose FastAPI port
EXPOSE 8000

# Start FastAPI
CMD ["sh", "-c", "uvicorn api.main:app --host 0.0.0.0 --port ${PORT:-8000}"]