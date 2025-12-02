#include "../utils/input.hpp"

#include <string>
#include <variant>
#include <iostream>

int main() {
    InputData::LineList instruction_sequence = std::get<InputData::LineList>(
        InputData(1).data()
    );

    const int SMALLEST = 0;
    const int BIGGEST = 99;
    const int DIAL_SIZE = 100;
    int count = 50;
    int is_zero = 0;

    for(std::string instruction: instruction_sequence){
        char direction = instruction[0];           
        int amount = std::stoi( instruction.substr(1) );
        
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
    
    std::cout << count << " " << is_zero << std::endl;

    return 0;
}