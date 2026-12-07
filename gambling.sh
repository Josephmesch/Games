#Joseph Mesch
#4/8/2026
#ENR210
#Dice Gambling Game

#!/bin/bash

#initial variables
player_money=25
comp_money=25
time=1.5

#intro
echo "Hello! What is your name?"
read player_name
sleep $time #I used sleep to make the user experiance more interesting
echo "Hello $player_name!"
sleep $time

#Having some fun with the project ;)
if [[ $player_name == "john" ]]; then
			echo "What is your last name?"
			read last_name
			if [[ $last_name == "soupir" ]]; then
						echo "Hello professor!"
						sleep $time
						echo "I made an \"if\" statement to identify you"
						sleep $time
						echo "Maybe I should  add a function to make you win the game automatically"
						sleep $time
						echo "Hope you have fun playing my game!"
						player_name="Professor Soupir"
						
			fi
fi

#explaination of how the game works

echo " "
echo "================================================="
echo " "
echo "This is a game where you bet money on dice rolls."
sleep $time
echo " "
echo "The objective is to guess what the sum of two rolled dice will be, then bet money on that guess."
sleep 2
echo " "
echo "$player_name you will start with $player_money dollars."
sleep $time
echo " "
echo "Good Luck! Have fun!"
echo " "
echo "================================================="
sleep 0.75

#main game loop
while [[ $player_money -gt 0 && $comp_money -gt 0 ]]; do
				
				#calculates the dice sum
				dice1=$(( ($RANDOM % 6) + 1 ))
				dice2=$(( ($RANDOM % 6) + 1 )) #add third die for more fun
				dice_sum=$(( $dice1 + $dice2 ))

				#reads the user inputs
				#echo "The Sum is $dice_sum." #UNCOMMENT THIS LINE IF YOU WANT TO TEST MY CODE EASILY
				echo " "

				echo "What number do you think the sum will be? Enter # [2-12]"
				read player_sum	
				
				#checks to see if your guess is a valid number between 2 and 12
				while [[ $player_sum -lt 2 || $player_sum -gt 12 ]]; do
							echo "You need to enter a valid number 2-12."
							sleep 0.5
							echo "What number do you think the sum will be? Enter # [2-12]"
							read player_sum		
				done

				echo " "

				echo "Ok now how much money would you like to bet?"
				read player_bet
				
				#checks to see if your bet is more than you have or a negative bet
				while [[ $player_bet -lt 1 || $player_bet -gt $player_money ]]; do
							echo "You cannot bet more than you have or a negative amount"
							sleep 0.5
							echo "Ok now how much money would you like to bet?"
							read player_bet
				done

				echo " "
				echo "========================================================"

				comp_bet=$player_bet				

				#determines whether the player won or lost. and adds or removes money between the two parties
				if [[ $player_sum -ne $dice_sum ]]; then
								player_money=$(( $player_money - $player_bet ))
								comp_money=$(( $comp_money + $player_bet ))
								echo "$player_name you lost. The sum was $dice_sum. Better luck next time."
								echo "You now have $player_money dollars"
								echo " "
				elif [[ $player_sum -eq $dice_sum ]]; then
								player_money=$(( $player_money + $comp_bet ))
								comp_money=$(( $comp_money - $comp_bet ))
								echo "$player_name you won! The sum was $dice_sum. Want to try again?"
								echo "You now have $player_money dollars"
								echo " "
				fi

done
