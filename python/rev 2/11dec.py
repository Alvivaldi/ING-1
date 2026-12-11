#fichier, open close, write, read 
import os
import time
def clear() -> None:
    # 'nt' = Windows, sinon POSIX (Linux, macOS, etc.)
    os.system("cls" if os.name == "nt" else "clear")


def display_game(list):
    print("\n")
    for i in list:
        if not i[1]:
            print("_ ",end="")
            
        else:
            print(i[0],end="")
    print("\n")

def init_game():
    mot=input("Entrez un mot a faire deviner : ").strip()
    list=[]
    for i in range(len(mot)):
        list.append([mot[i],False])
    
    return list,mot
def input_guess(list,mot):
    guess=input("Entrez une lettre ou une propostion complète").strip()
    if len(guess)==1:
        check(list,guess)
        
        return
    if len(guess)==len(list):
        guess_word(mot,guess,list)

def check_win(list,mot):
    for i in list:
        if i[1]==False:
            return False
    win(mot)
    return True

def guess_word(mot,guess,list):
    if mot.lower()==guess.lower():
        for i in list:
            i[1]=True
        
def check(list,car):
    for i in list:
        if i[0].lower()==car.lower():
            print("lettre bonne")
            i[1]=True
            print(list)
    return list

def win(mot):
    print("Bravo, tu a trouvé le mot",mot)
    end=True


def game():
    end=False
    list,mot=init_game()
    print(mot,type(mot))
    while end==False:
        clear()
        display_game(list)
        input_guess(list,mot)
        end=check_win(list,mot)
    return
game()