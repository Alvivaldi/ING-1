import random
import time
import os
def clear() -> None:
    # 'nt' = Windows, sinon POSIX (Linux, macOS, etc.)
    os.system("cls" if os.name == "nt" else "clear")
print("bonjour")
reponses=["pierre","feuille","ciseau","puit"]


def charg():
    i=0
    while i!=50:
        print("|",end="")
        time.sleep(0.02)
        i+=1
    print("")

def result(bot,player,result):

    clear()
    charg()
    clear()
    print("Tu a joué ",player)
    time.sleep(1)
    print("Le bot a joué ",bot)
    time.sleep(1)
    if result==0:
        print("Tu as gagné ! ")
    if result in (1,3):
        print("Tu as perdu ! ")
    if result==2:
        print("Egalité ! ")
    if result in (1,2):
        time.sleep(2)
        jeu()


def jeu():
    clear()
    rep=input("Pierre feuille ou ciseau ? \n")
    #bot=random.randint(0,3)
    bot=3
    print(bot,rep,reponses[bot],'\n')
    match rep.lower():
        case "pierre"|"p":
            if reponses[bot]=="feuille":
                result(reponses[bot],"pierre",1)
            elif reponses[bot]=="ciseau":
                result(reponses[bot],"pierre",0)
            else:
                result(reponses[bot],"pierre",2)
            
        case "ciseau"|"c":
            if reponses[bot]=="pierre":
                result(reponses[bot],"ciseau",1)
            elif reponses[bot]=="feuille":
                result(reponses[bot],"ciseau",0)
            else:
                result(reponses[bot],"ciseau",2)
        case "feuille"|"f":
            if reponses[bot]=="ciseau":
                result(reponses[bot],"feuille",1)
            elif reponses[bot]=="pierre":
                result(reponses[bot],"feuille",0)

            else:
                result(reponses[bot],"feuille",2)
        
    
jeu()