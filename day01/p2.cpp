#include "../utils/input.hpp"

#include <string>
#include <variant>
#include <iostream>
#include <cmath>

int countZeros(int start, int amount, char direction, int DIAL_SIZE) {
    // Amount is Negative
    if (amount <= 0) return 0;

    int clicks;

    if (direction == 'R') {
        // start + k ≡ 0 (mod 100) → k ≡ -start (mod 100)
        // Smallest positive k:
        clicks = (DIAL_SIZE - (start % DIAL_SIZE)) % DIAL_SIZE;
        if (clicks == 0) clicks = DIAL_SIZE; // if start == 0, first hit after full lap
    } else { // 'L'
        // start - k ≡ 0 (mod 100) → k ≡ start (mod 100)
        clicks = start % DIAL_SIZE;
        if (clicks == 0) clicks = DIAL_SIZE; // if start == 0, first hit after full lap
    }

    // Did Not Hit Zero
    if (amount < clicks) {
        return 0;
    }

    int remaining = amount - clicks;
    int extra = remaining / DIAL_SIZE;  // integer division
    int zerosThisMove = 1 + extra;

    return zerosThisMove;
}

int main() {
    InputData::LineList instruction_sequence = std::get<InputData::LineList>(
        InputData(1).data()
    );

    const int SMALLEST = 0;
    const int BIGGEST = 99;
    const int DIAL_SIZE = 100;
    int count = 50;
    int clicks = 0;
    int is_zero = 0;

    for(std::string instruction: instruction_sequence){
        char direction = instruction[0];           
        int amount = std::stoi( instruction.substr(1) );

        clicks += countZeros(count, amount, direction, DIAL_SIZE);
        
        if(direction == 'L'){
            int shift = count - amount;

            if(shift < SMALLEST) {
                count = (shift % DIAL_SIZE + DIAL_SIZE) % DIAL_SIZE;
            } else {
                count = shift;
            }
        }

        if(direction == 'R'){
            int shift = count + amount;

            if(shift > BIGGEST) {
                count = shift % DIAL_SIZE;
            } else {
                count = shift;
            }

        }

        if( count == 0) {
            is_zero += 1;
        }
    
    }
    
    std::cout << count << " " << is_zero << " " << clicks << std::endl;

    return 0;
}