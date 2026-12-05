
passed=0
failed=0

if [ -f ./craps.exe ]; then CRAPS=./craps.exe; else CRAPS=./craps; fi

check() {
    name="$1"
    expected="$2"
    shift 2
    output=$("$@")
    if echo "$output" | grep -q "$expected"; then
        echo "PASS: $name"
        passed=$((passed + 1))
    else
        echo "FAIL: $name"
        failed=$((failed + 1))
    fi
}

check "pass probability"     "49.29%"             $CRAPS pass 10
check "dontpass probability" "47.93%"             $CRAPS dontpass 10
check "place 6 probability"  "45.45%"             $CRAPS place 10 6
check "place 8 payout"       "Payout if win: 11.67" $CRAPS place 10 8
check "pass house edge"      "1.41%"              $CRAPS pass 10
check "invalid bet"          "Error"              $CRAPS banana 10
check "invalid place number" "Error"              $CRAPS place 10 7
check "no arguments"         "Usage"              $CRAPS

echo "Passed: $passed  Failed: $failed"
[ "$failed" -eq 0 ]