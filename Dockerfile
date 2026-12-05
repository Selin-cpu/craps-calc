# 1 - Base image
FROM gcc:13

# 2 - Working folder inside the container
WORKDIR /app

# 3 - Copy the code and tests from your computer into the image
COPY src/ src/
COPY tests/ tests/

# 4 - Compile the program
RUN gcc -Wall -o craps src/craps.c -lm

# 5 - Run the C unit tests. If one fails, the build stops
RUN gcc -o test_craps tests/test_craps.c -lm && ./test_craps

# 6 - Run the bash tests
RUN sed -i 's/\r$//' tests/test.sh && bash tests/test.sh

# 7 - Default command: run the program; arguments from "docker run" are added after it
ENTRYPOINT ["./craps"]