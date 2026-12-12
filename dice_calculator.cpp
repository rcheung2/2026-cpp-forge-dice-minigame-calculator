#include <iostream>

// code begins here

class five_dice{
public:
	five_dice();
	five_dice(long );
	void print_dice();
	long score_dice();
	long* dice;
};

void swap(long* pos1, long* pos2){
	long temp;
	temp = *pos1;
	*pos1 = *pos2;
	*pos2 = temp;
}

void bubble_sort(long* dice){
	for (long runs = 4; runs > 0; --runs){
		for (long i = 0; i < 4; ++i){
			if (dice[i] > dice[i+1]){
				swap(dice + i, dice + i + 1);
			}
		}
	}
}

five_dice::five_dice(){
	// Default constructor. Used when you want user inputs for dice.
	std::cout << "Enter your five dice. (separated by spaces)" << std::endl;
	dice = new long[5];
	for (long i = 0; i < 5; ++i){
		std::cin >> dice[i];
	}
	bubble_sort(dice);
}

five_dice::five_dice(long all_five){
	// Creates a set of 5 dice without needing user input.
	// Good for internal evaluation of many dice rolls.
	dice = new long[5];
	for (long i = 0; i < 5; ++i){
		dice[i] = all_five % 10;
		all_five = all_five / 10;
	}
	bubble_sort(dice);
}

void five_dice::print_dice(){
	std::cout << "Your dice are ";
	for (long i = 0; i < 5; ++i){
		std::cout << dice[i] << " ";
	}
	std::cout << std::endl;
}

long x_of_a_kind(long* dice){
	long current_max_count = 0;
	long max_number;
	
	// checks all 6 possible numbers
	long counter;
	for (long number = 1; number <= 6; ++number){
		counter = 0;
		for (long i = 0; i < 5; ++i){
			if (dice[i] == number){counter += 1;}
		}
		if (counter > current_max_count){
			current_max_count = counter;
			max_number = number;
		}
	}
	return (max_number * 10) + current_max_count;
}

long straight_score(long* dice){
	// check for counting up
	long current_value = dice[0];
	long max_count_up = 1;
	
	// starts from the second item
	for (long i = 0; i < 5; ++i){
		if(dice[i] == current_value + 1 ){
			current_value = dice[i];
			max_count_up += 1;
		}
		else{
			if(dice[i] == current_value){
				current_value = dice[i];
			}
			else{
				current_value = dice[i];
				max_count_up = 1;
			}
		}
	}
	
	// return the score
	return max_count_up;
}

long remaining_pair_finder(long* dice, long length){
	// checks all pairs in the array
	
	for (long i = 0; i < length; ++i){
		for (long j = 0; j < length; ++j){
			if ((i != j) && (i < j)){
				// valid pair to check
				if (dice[i] == dice[j]){
					return 1;
				}
			}
		}
	}
	
	return 0;
	
}

long remaining_pair_check(long ignored_digit, long* dice){
	// count the remaining digits
	long array_length = 0;
	for (long i = 0; i < 5; ++i){
		if(dice[i] != ignored_digit){
			array_length += 1;
		}
	}
	
	// create a temporary array for them
	long* temp_array;
	temp_array = new long[array_length];
	
	long current_pos = 0;
	for (long i = 0; i < 5; ++i){
		if (dice[i] != ignored_digit){
			temp_array[current_pos] = dice[i];
			current_pos += 1;
		}
	}
	
	// look for a pair. return 1 if pair found, return 0 if no pair.
	return remaining_pair_finder(temp_array, array_length);
	
}

long five_dice::score_dice(){
	
	long max_of_a_kind = x_of_a_kind(dice);
	
	// five of a kind
	if (max_of_a_kind % 10 == 5){return 15;}
	
	// four of a kind
	if (max_of_a_kind % 10 == 4){return 12;}
	
	// high straight
	long straight = straight_score(dice);
	if (straight == 5){
		return 9;
	}
	
	// full house or three of a kind
	if (max_of_a_kind % 10 == 3){
		// full house check
		if (remaining_pair_check(max_of_a_kind / 10, dice) == 1){
			return 7;
		}
		
		// three of a kind if fail
		return 5;
	}
	
	// low straight
	if (straight == 4){
		return 4;
	}
	
	// two pairs or one pair
	if (max_of_a_kind % 10 == 2){
		// two pairs check
		if (remaining_pair_check(max_of_a_kind / 10, dice) == 1){
			return 3;
		}
		
		// one pair if fail
		return 2;
	}
		
	// if none of the above exist, return 1
	return 1;
}

// scoring finished, moving on to the logic to find the best set of swaps.

// stack implementation in case it is convenient

struct StackNode{
	long content;
	StackNode* aNext;
};

StackNode* push(StackNode* aTop, long new_content){
	// the long integer represents a set of five dice to score
	StackNode* aNewTop = new StackNode;
	aNewTop -> content = new_content;
	aNewTop -> aNext = aTop;
	return aNewTop;
}

StackNode* pop(StackNode* aTop){
	if (aTop == nullptr){return aTop;}
	StackNode* aNewTop = aTop -> aNext;
	delete aTop;
	return aNewTop;
}

// struct for returning two objects, function for checking for increasing arrays

struct swap_with_average{
	
	// Stores the string that gives the user the recommended swaps.
	// Examples below.
	
	std::string recommended_swap;
	
	// "Recommendation: Swap 2, 4, 5. Keep 2, 3."
	// "Recommendation: Swap nothing. Keep 1, 2, 3, 4, 5."
	// "Recommendation: Swap 1, 2, 3, 4, 5. Keep nothing."
	
	// Stores the average score given the recommended swap.
	double average_score;
};

double keep_potential(long kept_dice){
	if(kept_dice == 0){
		// this can be set as an exception case where there are no dice input.
		double running_total = 0;
		for (long i = 1; i <= 6; ++i){
			running_total += keep_potential(i);
		}
		return running_total / 6;
	}
	else if(kept_dice < 11111){
		// 11111 is the smallest valid 5-dice set.
		// so these have to be under 5 digits.
		double running_total = 0;
		long new_keep;
		new_keep = kept_dice * 10;
		for (long i = 1; i <= 6; ++i){
			running_total += keep_potential(new_keep + i);
		}
		return running_total / 6;
	}
	else{
		// if it gets here, it has just arrived with a set of 5.
		// this is the base case.
		five_dice* test_case;
		test_case = new five_dice(kept_dice);
		double result = (*test_case).score_dice();
		delete test_case;
		return result;
	}
}

long pos_to_num(five_dice test, long keep_pos){
	// check for increasing
	StackNode* temp_stack = nullptr;
	while (keep_pos > 0){
		if (keep_pos % 10 > 5) {return 0;}
		temp_stack = push(temp_stack, keep_pos % 10);
		keep_pos = keep_pos / 10;
	}
	long temp = 0;
	long previous_pos = 0;
	while (temp_stack != nullptr){
		if (previous_pos >= temp_stack -> content){return 0;}
		previous_pos = temp_stack -> content;
		temp = temp * 10 + test.dice[(temp_stack -> content) - 1];
		temp_stack = pop(temp_stack);
	}
	return temp;
}

// this function is the main one to finish working on

swap_with_average swap_recommendation(five_dice test, long swaps){
	
	// if it is 0 or 5 swaps, it is easy.
	
	// after all iterations, use this to get the final answer	
	std::string recommendation;
	
	if ((swaps == 0) || (swaps == 5)){
		double max_score;
		if (swaps == 0){
			recommendation = "keeping everything.";
			max_score = test.score_dice();
			}
		if (swaps == 5){
			recommendation = "keeping nothing.";
			max_score = keep_potential(0);
			}
		
		std::cout << "Expected: ";
		std::cout << max_score;
		std::cout << " points if ";
		std::cout << recommendation;
		std::cout << std::endl;
		// use the results to create the return object	
		swap_with_average result;
		result.recommended_swap = recommendation;
		result.average_score = max_score;
		
		return result;
	}
	
	// This function is intended to give this input/output combo.
	// Input: five_dice test, long swaps
	// swaps is the number of items to swap.
	// indirectly, it will give us the items to keep, which gives us our score.
	// Output: result object
	// It contains (recommended swap) and (average score)
	
	// create a stack of potential kept items
	StackNode* mainstack = nullptr;
	long start_point = 1;
	for (long i = 0; i < swaps - 1; ++i){
		start_point = start_point * 10;
	}
	long current_num;
	for (long i = start_point; i < start_point * 6; ++i){
		current_num = pos_to_num(test, i);
		if(current_num > 0){
			mainstack = push(mainstack, i);
		}
	}
	
	// convert the positions into the numbers
	StackNode* aRunner = mainstack;
	while (aRunner != nullptr){
		aRunner -> content = pos_to_num(test, aRunner -> content);
		aRunner = aRunner -> aNext;
	}
	
	// pop off every element of the stack and come to a final score
	
	double max_score;
	long champion;
	
	long current_item;
	double current_score;
	while (mainstack != nullptr){
		current_item = mainstack -> content;
		current_score = keep_potential(current_item);
		if(current_score > max_score){
			max_score = current_score;
			champion = current_item;
		}
		mainstack = pop(mainstack);
	}
	
	// after all iterations, use this to get the final answer
	if (champion == 0){recommendation = "keeping nothing.";}
	else{recommendation = "keeping " + std::to_string(champion) + ".";}
	if (swaps == 0){recommendation = "keeping everything.";}
	if (swaps == 5){recommendation = "keeping nothing.";}
	
	std::cout << "Expected: ";
	std::cout << max_score;
	std::cout << " points if ";
	std::cout << recommendation;
	std::cout << std::endl;
	// use the results to create the return object	
	swap_with_average result;
	result.recommended_swap = recommendation;
	result.average_score = max_score;
	
	return result;
}

// this one seems done if the above function works

void overall_best_swap(five_dice user_dice){
	swap_with_average* swaps;
	swaps = new swap_with_average[6];
	
	for (long i = 0; i < 6; ++i){
		swaps[i] = swap_recommendation(user_dice, i);
	}
	
	// find the one with the best average
	std::string current_leader;
	double current_max_average;
		
	for (long i = 0; i < 6; ++i){
		if (swaps[i].average_score > current_max_average){
			current_max_average = swaps[i].average_score;
			current_leader = swaps[i].recommended_swap;
		}
	}

	std::cout << "\nRecommended: ";
	std::cout << current_leader;
	std::cout << std::endl;
	std::cout << "Expected score: ";
	std::cout << current_max_average;
	std::cout << std::endl << std::endl;

}

int main(){
	std::cout << "\n";
	five_dice user_dice;

	
	std::cout << "Current score: " << user_dice.score_dice() << '\n' << std::endl;
	
	overall_best_swap(user_dice);
	
	std::cout << "Press Ctrl+C to close the program.\n";
	
	// lets the user see the output
	long x;
	std::cin >> x;
	
	return 0;
}

//code ends here
