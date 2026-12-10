# Use the official Debian Bookworm slim image as the base for the build stage
FROM debian:bookworm-slim as build

# Set the working directory
WORKDIR /src

# Copy the source files and header files into the container
COPY simulation /src/simulation
COPY include /src/include 


# Update the package list and install the build-essential package which includes g++
RUN apt-get update && apt-get install -y build-essential && apt-get clean

# Compile the simulation code using g++
RUN g++ -o hpc_disease_simulation simulation/simulation.cpp simulation/main.cpp -I include

# Use the official Debian Bookworm slim image as the base for the run stage
FROM debian:bookworm-slim as run 

# Set the working directory
WORKDIR /app

COPY disease_in.ini /app/
# Copy the compiled binary from the build stage
COPY --from=build /src/hpc_disease_simulation /app

# Set the working directory for runtime
#WORKDIR /scratch

# Set the entry point to the simulation binary
ENTRYPOINT ["/app/hpc_disease_simulation"]
