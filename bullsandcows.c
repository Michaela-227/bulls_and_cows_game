#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LEN 4

void create_random_num(char rand_num[]);
bool bulls_and_cows_game(char secret_num[]);
void get_guessing_num(char guessing_num[]);


int main()
{
	srand(time(NULL));
	char random_num[NUM_LEN+1];
	create_random_num(random_num);
	bool is_correct;
	is_correct = bulls_and_cows_game(random_num);
	if (is_correct)
		printf("Congratulation, you guessed the correct answer!");
	else
		printf("You were unable to guess the correct number and you ran out of attempts");
	return 0;
}

void create_random_num(char rand_num[]) 
{
	int i, j;
	char num;
	bool duplicate;
	for (i = 0; i < NUM_LEN; i++)
	{
		num = '0' + rand() % 10;
		do 
		{
			duplicate = false;
			for (j = i - 1; j >= 0; j--)
			{
				if (rand_num[j] == num) 
				{
					duplicate = true;
					break;
				}
			}
			if (duplicate)
				num = '0' + rand() % 10;
		} while (duplicate);
		rand_num[i] = num;
	}
	rand_num[NUM_LEN] = '\0';
}

bool bulls_and_cows_game(char secret_num[])
{
	char guessing_num[NUM_LEN + 1];
	char answer[NUM_LEN + 1];
	answer[0] = 'p';
	answer[1] = '0';
	answer[2] = 'b';
	answer[3] = '0';
	answer[4] = '\0';
	bool res;
	int i,j;
	int num_of_attempts = 0;
	while (num_of_attempts < 10)
	{
		answer[1] = '0';
		answer[3] = '0';
		get_guessing_num(guessing_num);
		for (i = 0; i < NUM_LEN; i++) 
		{
			for (j = 0; j < NUM_LEN; j++) 
			{
				if (guessing_num[i] == secret_num[j])
				{
					if (i == j)
						answer[3]++;
					else
						answer[1]++;
					break;
				}
			}
		}
		num_of_attempts++;
		printf("%s", answer);
		printf("\n");
		if (answer[3] == '4')
			break;
		else if (num_of_attempts < 10)
		{
			printf("Wrong number,try again!\n");
		}
	}
	if (answer[3] == '4')
		res = true;
	else
		res = false;
	return res;
}

void get_guessing_num(char guessing_num[])
{
	printf("Please enter a 4-digit number: ");
	scanf_s("%s", guessing_num, NUM_LEN + 1);
}


