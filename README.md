Craps Odds Calculator

A command-line program written in C that calculates the win probability, payout, expected value and house edge of craps bets. The project is packaged and automated with Docker, Kubernetes and GitHub Actions, verified with C unit tests and bash tests, and has a HTML.

*** Selin Ekin *** Software Development and Operations ***


1. What the project does

You give the program a bet type, a bet amount and a number. It prints:

- the win probability
- the payout if you win
- the expected value (average profit or loss per bet)
- the house edge (the casino's average profit as a percentage of the bet)

Supported bets: pass, dontpass, place (on 4, 5, 6, 8, 9, 10).


2. How craps works

Craps is played with two dice. One player (the shooter) rolls, and everyone bets on the outcome. A round has two phases.

Phase 1: the come-out roll (first roll)

Roll	Result for Pass Line
7 or 11	Win ("natural")
2, 3, 12	Lose ("craps")
4, 5, 6, 8, 9, 10	This number becomes the point; it gets used in phase two

Phase 2: the point phase

The shooter keeps rolling. Pass Line wins if the point is rolled again, and loses if a 7 comes first. All other numbers are ignored / Not important.

Bets in this project

Pass Line: bet with the shooter. Pays 1:1.
Don't Pass: bet against the shooter. Pays 1:1. A come-out 12 is a tie, so the casino keeps its edge.
Place bet: bet that a chosen number (4, 5, 6, 8, 9 or 10) is rolled before a 7. Pays 9:5 on 4/10, 7:5 on 5/9, 7:6 on 6/8.


3. The math behind the code
Ways to roll each total

Two dice have 6 x 6 = 36 combinations.

Total	2	3	4	5	6	7	8	9	10	11	12
Ways	1	2	3	4	5	6	5	4	3	2	1

Formula used in ways(): total - 1 for totals up to 7, 13 - total for totals above 7.

Chance of making a point

Once a point is set, only the point and 7 matter:

pointChance = ways(point) / (ways(point) + ways(7)) = w / (w + 6)

Pass Line win probability
P(win) = P(7 or 11)  +  sum over points of  P(point is set) x P(point is made)
       = 8/36 + ...  = 244/495 = 49.29%
Don't Pass
P(win) = 1 - P(pass wins) - P(12) = 47.93%
P(lose) = P(pass wins)     (a come-out 12 is a tie, not a loss)
Expected value (one formula for every bet)
expectedValue = amount x ( P(win) x payout - P(lose) )
houseEdge     = -expectedValue / amount

A negative expected value means the casino wins on average.

Bet	Win probability	House edge
Pass	49.29%	1.41%
Don't Pass	47.93%	1.36%
Place 4 or 10	33.33%	6.67%
Place 5 or 9	40.00%	4.00%
Place 6 or 8	45.45%	1.52%


4. Requirements
Tool	Used for	Check with
gcc	compile the C code	gcc --version
Git Bash or WSL (on Windows)	run bash tests	bash --version
Docker Desktop	build and run the image	docker --version
kubectl + a cluster (Docker Desktop Kubernetes or minikube)	run pods	kubectl version --client
Git + GitHub account	run GitHub Actions	git --version
A web browser	the HTML page	


5. Running the C program directly
Compile

gcc -Wall -o craps src/craps.c

-Wall turns on all common warnings.
-o craps names the output file. On Windows the file becomes craps.exe.

Run
./craps <pass|dontpass|place> <amount> [number]

Linux / Mac / Git Bash:

./craps pass 10
./craps dontpass 50
./craps place 10 6

Windows PowerShell:

.\craps.exe pass 10

How the C file is organized
Function	Role
ways(total)	Counts dice combinations that add up to total. Everything else is built on this.
pointChance(point)	Probability of rolling the point before a 7
passChance()	Probability that a Pass Line bet wins
validPlace(n)	Checks that n is 4, 5, 6, 8, 9 or 10
winChance(bet, number)	Win probability for any bet; returns -1 if the input is invalid
loseChance(bet, number)	Lose probability (differs from 1 - win for Don't Pass because of the tie)
payout(bet, number)	Profit per 1 unit bet when you win
expectedValue(bet, amount, number)	amount x (win x payout - lose)
main()	Reads command-line arguments, validates them, prints results
Important C concepts used
argc / argv: how a C program receives command-line arguments. argv[1] is the bet, argv[2] the amount, argv[3] the number.
atof / atoi: convert text to a decimal number or an integer.
strcmp: compares two strings; returns 0 when they are equal.
(double) cast: without it, 5 / 11 is integer division and gives 0.
return 1 from main: a non-zero exit code means failure. Docker, Kubernetes and GitHub Actions all use the exit code to know whether something worked.
#ifndef TESTING: the main() is only compiled when TESTING is not defined. The unit test file defines TESTING and then #includes craps.c, so it gets all the functions without two main() functions clashing.


6. Testing

I used two kinds of tests because they check different things.

	C unit tests	Bash tests
File	tests/test_craps.c	tests/test.sh
Tests	Individual functions	The finished program from the outside
How	Calls functions and compares numbers	Runs ./craps ... and searches the text output with grep
Catches	Math mistakes	Argument handling, error messages, output format

C unit tests
gcc -o test_craps tests/test_craps.c -lm
./test_craps          # Windows PowerShell: .\test_craps.exe


What is tested: ways(7) == 6, ways(2) == 1, ways(13) == 0, Pass = 244/495, Place 6 = 5/11, an invalid place number returns -1, Place 4 pays 9:5, and the Pass house edge is 1.41%.

Bash tests
gcc -o craps src/craps.c
bash tests/test.sh

What is tested: Pass, Don't Pass and Place 6 probabilities, the Place 8 payout, the Pass house edge, an invalid bet name, an invalid place number, and no arguments (usage message).

The script picks craps.exe on Windows or craps on Linux:

bash
if [ -f ./craps.exe ]; then CRAPS=./craps.exe; else CRAPS=./craps; fi

7. Docker
What is it and why?

Docker packages a program together with everything it needs into an image. A running copy of an image is a container. The benefit is reproducibility: works everywhere.

Image: the recipe and frozen result.
Container: a running instance of an image.

The Dockerfile

Instruction	What it does	Role in this project
FROM gcc:13	Starting image	Linux with the gcc compiler already installed
WORKDIR /app	Sets the working folder	All following commands run in /app
COPY src/ src/ and COPY tests/ tests/	Copies files into the image	Brings my code and tests inside
RUN gcc ... -o craps	Runs a command at build time	Compiles the program
RUN ... ./test_craps	Runs the C unit tests at build time	If a test fails, the image does not build
RUN sed ... && bash tests/test.sh	Runs the bash tests at build time	sed removes Windows line endings (\r) that would break bash on Linux
ENTRYPOINT ["./craps"]	The command that runs when the container starts	docker run craps-calc pass 10 passes pass 10 as arguments


Commands
docker build -t craps-calc .
docker run --rm craps-calc pass 10
docker run --rm craps-calc place 25 8
docker run --rm craps-calc place 10 7     # error case
build creates the image; -t craps-calc names (tags) it; . is the folder containing the Dockerfile.
run starts a container; --rm deletes it when it finishes.
Layer caching

8. Kubernetes
What is it and why?

Docker runs one container. Kubernetes (K8s) manages many containers: it starts them, decides where they run, restarts them, and scales them. Key words:

Pod: the smallest unit in K8s; wraps one or more containers.
Job: runs pods until a number of them have completed successfully.
Cluster: the set of machines (or one local machine with minikube / Docker Desktop) where K8s runs.
Manifest (YAML): a file that describes the desired state; kubectl apply -f tells K8s to make it real.
Why a Job and not a Deployment?

One pod: k8s/pod.yaml
yaml
apiVersion: v1
kind: Pod
metadata:
  name: craps-pod
spec:
  restartPolicy: Never          # run once, don't restart
  containers:
    - name: craps
      image: craps-calc
      imagePullPolicy: Never    # use the local image, don't download
      args: ["pass", "10"]      # arguments for ENTRYPOINT ./craps
Multiple pods: k8s/job.yaml
yaml
apiVersion: batch/v1
kind: Job
metadata:
  name: craps-job
spec:
  completions: 3                # 3 pods must finish successfully
  parallelism: 3                # run all 3 at the same time
  template:
    spec:
      restartPolicy: Never
      containers:
        - name: craps
          image: craps-calc
          imagePullPolicy: Never
          args: ["place", "10", "6"]
Commands
kubectl apply -f k8s/pod.yaml
kubectl apply -f k8s/job.yaml
kubectl get pods
kubectl logs craps-pod
kubectl logs -l job-name=craps-job
kubectl delete -f k8s/pod.yaml
kubectl delete -f k8s/job.yaml

With Docker Desktop's Kubernetes the cluster can see the local craps-calc image directly. With minikube, first run minikube docker-env (or minikube image load craps-calc) so the cluster can find the image.

9. GitHub Actions
What is it and why?

GitHub Actions is CI (continuous integration): every time I push code, GitHub starts a clean machine and runs my checks automatically. This proves the project works on a machine that is not mine and catches mistakes before they spread.

Key words: workflow (the YAML file), trigger (on:), job (a group of steps on one machine), step (one action or command), runner (the machine, here ubuntu-latest).

.github/workflows/ci.yml
yaml
name: CI

on: [push, pull_request]

jobs:
  build-and-test:
    runs-on: ubuntu-latest
    steps:
      - name: Checkout code
        uses: actions/checkout@v4

      - name: Compile
        run: gcc -Wall -Wextra -o craps src/craps.c -lm

      - name: C unit tests
        run: gcc -o test_craps tests/test_craps.c -lm && ./test_craps

      - name: Bash tests
        run: bash tests/test.sh

      - name: Build Docker image
        run: docker build -t craps-calc .

      - name: Run Docker container
        run: docker run --rm craps-calc pass 10
Step	Purpose
Checkout	Downloads my repository onto the runner
Compile	Proves the code compiles with no warnings
C unit tests	Proves each function is correct
Bash tests	Proves the whole program behaves correctly
Build Docker image	Proves the Dockerfile works
Run Docker container	Proves the image runs

If any step returns a non-zero exit code, the pipeline stops and shows a red X.

How to run it
git add .
git commit -m "Craps calculator"
git remote add origin https://github.com/<user>/<repo>.git
git push -u origin main

10. HTML interface

index.html is a web page with a dropdown (bet type), an amount field, a number field (shown only for place bets) and a Calculate button. It shows the win probability, payout, expected value and house edge, in the same format as the C program. A Roll the dice button simulates two dice with Math.floor(Math.random() * 6) + 1.


11. Design decisions and limitations
Field bet removed to keep the code simple. It needs a special formula because 2 and 12 pay extra.
Round-level odds: the program computes the final result of a whole round. It does not simulate each roll.
Place bets in isolation: it calculates "number before a 7", the standard way to compute place bet odds.
Don't Pass uses the "bar 12" rule (Las Vegas standard); some casinos bar the 2 instead.
Not included: Come / Don't Come bets, free odds bets, proposition bets (hardways, any seven), Buy / Lay bets.
The math is the real casino math. The simplifications are in which bets are included, not in how odds are computed.