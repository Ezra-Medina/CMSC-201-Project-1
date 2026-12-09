"""
File:    pytzee.py
Author:  Ezra Medina
Date:    10/23/2024
Section: Section 10
E-mail:  ezram1@umbc.edu
Description: A python version of the game yatzee
"""


import random

TOTAL_DICE = 5
DICE_FACES = 6



def roll_dice():
    """
    :return: a list containing five integers representing dice rolls between 1 and 6.
    """
    roll_list = []
    for i in range(TOTAL_DICE):
        roll_list.append(random.randint(1, 6))
    return roll_list


#main play function. Some functions are found in here
def play_game(num_rounds):

    #variables
    rounds = 1
    score = 0
    three_roll = 0
    four_roll = 0
    full_house_roll = 0
    small_straight_roll = 0
    large_straight_roll = 0
    yahtzee_roll = 0
    y_count = 0
    chance_roll = 0

    #count variables
    d1 = 0
    d2 = 0
    d3 = 0
    d4 = 0
    d5 = 0
    d6 = 0

    # Scorecard
    while num_rounds >= rounds:
        print(f"***** Beginning Round {rounds} *****")
        print(f"       Your score is: {score}")#7 spaces

        dice = roll_dice()

        # dice display
        for i in range(len(dice)):
            print(f"    {dice[i]}", end=" ") #4 spaces

        print('\n')

        #variables and list options
        bool_score = True
        valid = True
        option_list = ["threeofakind", "fourofakind", "fullhouse", "smallstraight", "largestraight", "yahtzee",
                       "chance", "count ", "skip","count1","count2", "count3", "count4", "count5", "count6", "3ofakind",
                        "4ofakind"]

        #runs program
        while not bool_score != True:

            #player input and string
            roll = str(input("How would you like to count this dice roll?:")).split(' ')
            my_roll = ''.join(roll)


            #gibberish filter
            while my_roll not in option_list:
                print('Invalid count. please print again\n')
                roll = str(input("How would you like to count this dice roll?:")).lower().split(' ')
                my_roll = ''.join(roll)


            #validates input
            while valid:

                # validates input
                if my_roll in option_list:
                    valid = False

                #if input isn't valid
                else:
                    print('This is not a valid input. Plase try again.')
                    roll = str(input("How would you like to count this dice roll?:")).lower().split(' ')
                    my_roll = ''.join(roll)

            # if the player chooses a three of a kind
            if ((my_roll == option_list[0]) or (my_roll == option_list[15])) and (three_roll == 0):

                list.sort(dice)

                #counter variable
                counter = 1
                three_bool = False

                #calculates counter
                for x in range(0, len(dice)):

                    # counts similar numbers
                    if dice[x - 1] == dice[x]:
                        counter += 1

                    # checks counter
                    if counter == 3:
                        three_bool = True

                #calculates score if counter measures are met
                if three_bool:
                    three_roll += three_of_a_kind(score, dice)
                    score += three_roll
                    print('You chose three of a kind!\n')
                    bool_score = False

                # if invalid
                elif not three_bool:
                    print('There is no three of a kind. Please try again')
                    print(counter)

            # if the player chooses a four of a kind
            elif ((my_roll == option_list[1]) or (my_roll == option_list[16])) and (four_roll == 0):
                list.sort(dice)

                #counter variable
                counter = 1
                four_bool = False

                #loop for counter
                for x in range(1, len(dice)):

                    #checks for same numbers
                    if dice[x - 1] == dice[x]:
                        counter += 1

                    #checks counter
                    if counter == 4:
                        four_bool = True

                # calculates score if counter is met
                if four_bool:
                    print('You chose four of a kind!\n')
                    four_roll = four_of_a_kind(score, dice)
                    score += four_roll
                    bool_score = False

                # if score isn't met
                elif not four_bool:
                    print('There is no four of a kind. Please try again')

            # if the player chooses a full house
            elif my_roll == option_list[2] and full_house_roll == 0:

                list.sort(dice)

                #full house variable
                full_bool = False

                #pair type 1 count (x, x, y, y ,y)
                if (dice[0] == dice[1]) and (dice[2] == dice[3] == dice[4]):
                    full_bool = True

                #pair type 2 count (x, x, x, y ,y)
                elif (dice[0] == dice[1] == dice[2]) == (dice[3] == dice[4]):
                    full_bool = True

                if full_bool: #and second counter is equal to 1:
                    print('You chose full house and got 25 points! \n')
                    full_house_roll = 25
                    score += 25
                    bool_score = False

                if not full_bool:
                    print('There is no full house. Please try again')

            # if the player chooses a small straight
            elif my_roll == option_list[3] and small_straight_roll == 0:

                straight_tracker = False
                counter = 0
                list_1 = [1, 2, 3, 4]
                list_2 = [2, 3, 4, 5]
                list_3 = [3, 4, 5, 6]

                #counts for list 1
                for i in list_1:

                    #counter for list 1
                    if i in dice:
                        counter += 1

                        #validator for list 1
                        if counter == 4:
                            straight_tracker = True

                #resets counter and goes to list 2
                counter = 0
        
                for i in list_2:

                    #counter for list 2
                    if i in dice:
                        counter += 1

                        #validator for list 2
                        if counter == 4:
                            straight_tracker = True

                #resets counter and goes to list 3
                counter = 0
                
                for i in list_3:

                    #counter for list 3
                    if i in dice:
                        counter += 1

                        #validator for list 3
                        if counter == 4:
                            straight_tracker = True

                # adds points if straight tracker is true
                if straight_tracker:
                    print('You chose a small striaght and got 30')
                    small_straight_roll = small_straight(small_straight_roll)
                    score += small_straight_roll
                    bool_score = False

                # validates small straight
                elif not straight_tracker:
                    print('There is no small straight. Please try again')

            # if the player chooses a large straight
            elif my_roll == option_list[4] and large_straight_roll == 0:

                #variables and lists
                straight_tracker = False
                counter = 0
                list_1 = [1, 2, 3, 4, 5]
                list_2 = [2, 3, 4, 5, 6]

                # counts for list 1
                for i in list_1:

                    # counter for list 1
                    if i in dice:
                        counter += 1

                        # validator for list 1
                        if counter == 5:
                            straight_tracker = True

                #resets counter and checks for list 2
                counter = 0

                for i in list_2:

                    # counter for list 2
                    if i in dice:
                        counter += 1

                        # validator for list 2
                        if counter == 4:
                            straight_tracker = True

                # adds points if tracker is set to true
                if straight_tracker:
                        print('You chose a large straight and got 40 points!\n')
                        large_straight_roll = large_straight(large_straight_roll)
                        score += large_straight_roll
                        bool_score = False

                # validates traker
                if not straight_tracker:
                    print('There is no large straight. Please try again')

            # if the player chooses yahtzee
            elif my_roll == option_list[5]:
                list.sort(dice)

                # counter variable
                yahtzee_bool = False

                # loop to count counter variable
                for x in range(1, len(dice)):

                    #yahtzee conditional
                    if dice[0] == dice[1] == dice[2] == dice[3] == dice[4]:
                        yahtzee_bool = True

                    #counts up yahtzee points
                    if yahtzee_bool:
                        
                        # runs if you have more than one yahtzee
                        if y_count >= 1:
                            yahtzee_roll += yahtzee_2(yahtzee_roll)
                            y_count += 1
                            print(f'You chose a Yahtzee and got 100 points!! You currently have {y_count} Yahtzee\'s!!')
                            bool_score = False

                        # runs if you have only one yahtzee
                        elif y_count == 0:
                            yahtzee_roll += yahtzee_1(yahtzee_roll)
                            y_count += 1
                            print(f'You chose a Yahtzee and got 50 points!')
                            bool_score = False

                # validates yahtzee 
                if not yahtzee_bool:
                    print('There is no yahtzee. Please try again')

            # if the player chooses chance
            elif my_roll == option_list[6] and chance_roll == 0:

                # variable for chance print
                chance_score = 0

                # counts chance score
                chance_roll += chance(chance_roll, dice)
                chance_score += chance(chance_score,dice)
                score += chance_roll
                bool_score = False
                print(f"You chose a chance and got {chance_score} points!\n")

            # if the player chooses count
            elif 'count' in my_roll:


                # if the roll contains 1
                if roll[1] == "1" and d1 == 0 and (1 in dice):

                    # loops for 1 count
                    for i in range(len(dice)):

                        # counts up 1's scores
                        if dice[i] == 1:
                            d1 += 1
                            score += 1
                            bool_score = False

                    print('Accepted the 1!\n')


                # if the roll contains 2
                elif roll[1] == "2" and d2 == 0 and (2 in dice):

                    # loops for 2 count
                    for i in range(len(dice)):

                        # counts up 2's scores
                        if dice[i] == 2:
                            d2 += 2
                            score += 2
                            bool_score = False
                    print('Accepted the 2!\n')


                # if the roll contains 3
                elif roll[1] == "3" and d3 == 0 and (3 in dice):

                    # loop for 3 count
                    for i in range(len(dice)):

                        # counts up 3's scores
                        if dice[i] == 3:
                            d3 += 3
                            score += 3
                            bool_score = False

                    print('Accepted the 3!\n')

                # if the roll contains 4
                elif roll[1] == "4" and d4 == 0 and (4 in dice):

                    #loop for 4 count
                    for i in range(len(dice)):

                        # counts up 4's scores
                        if dice[i] == 4:
                            d4 += 4
                            score += 4
                            bool_score = False

                    print('Accepted the 4!\n')

                # if the roll contains 5
                elif roll[1] == "5" and d5 == 0 and (5 in dice):

                    #loop for 5 count
                    for i in range(len(dice)):

                        # counts up 5's scores
                        if dice[i] == 5:
                            d5 += 5
                            score += 5
                            bool_score = False

                    print('Accepted the 5!\n')

                # if the roll contains 6
                elif roll[1] == "6" and d6 == 0 and (6 in dice):

                    #loop for 6 count
                    for i in range(len(dice)):

                        # counts up 6's scors
                        if dice[i] == 6:
                            d6 += 6
                            score += 6
                            bool_score = False

                    print('Accepted the 6!\n')

                # if the count already has something in it
                else:
                    print('You already have a score in that slot\n')

            #if the player chooses skip
            elif my_roll == option_list[8]:
                print('\n')
                bool_score = False

            #validates user input
            else:
                print('Please try again')

        #scorecard
        if not bool_score:
            print(f"       Scorecard:")
            print('1\'s   2\'s   3\'s   4\'s   5\'s   6\'s')
            print(f" {d1}     {d2}     {d3}     {d4}     {d5}     {d6}\n")
            print("Three of a Kind   Four of a Kind   Full House   Small Straight   Large Straight   Yahtzee   Chance")
            print(
                f"      {three_roll}                   {four_roll}            {full_house_roll}              {small_straight_roll}               "
                f"{large_straight_roll}              {yahtzee_roll}         {chance_roll}  \n")

            rounds += 1

            if d1 + d2 + d3 + d4 + d5 + d6 >= 63:
                score += 35
    print(f"your final score was {score}")

#function for three of a kind
def three_of_a_kind(s, d):

    # counts points for three of a kind
    for i in range(len(d)):
        s += d[i]
        i += 1

    return s

#function for four of a kind
def four_of_a_kind(s, d):

    #counts points for four of a kind
    for i in range(len(d)):
        s += d[i]
        i += 1

    return s

#function for full house
def full_house(s):
    s += 25

    return s

#function for small straight
def small_straight(s):
    s += 30

    return s

#function for large straight
def large_straight(s):
    s += 40
    
    return s

#function for yahtzee if 0
def yahtzee_1(s):
    s += 50

    return s

#function for yahtzee if <1
def yahtzee_2(s):
    s += 100

    return s

#function for chance
def chance(s, d):

    #counts chance
    for i in range(len(d)):
        s += d[i]
        i += 1

    return s

#main funciton
if __name__ == '__main__':
    num_rounds = int(input('What is the number of rounds that you want to play? '))
    seed = int(input('Enter the seed or 0 to use a random seed: '))
    if seed:
        random.seed(seed)
    play_game(num_rounds)
