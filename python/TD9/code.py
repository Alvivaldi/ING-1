"""Exercice 1 (Toujours la classe !)
Créer un fichier ship.py et créer une classe Ship pour y ajouter une méthode constructeur.
Définir avec une encapsulation privée les attributs suivants :
— __name (str) : le nom du bateau
— __captain (str) : le patronyme du capitaine du bateau
— __speed (float) : la vitesse du bateau
— __crew (list) : la liste des membres d’équipage
— __cannons (int) : le nombre de canons du bateau
Cette méthode constructeur prend 4 paramètres nommés :
— name : valeur par défaut " ? ? ?"
— captain : valeur par défaut " ? ? ?"
— speed : valeur par défaut 0.0
— cannons : valeur par défaut 0
et va initialiser les attributs correspondants"""



class Ship:
    def __init__(
        self,
        name: str = "???",
        captain: str = "???",
        speed: float = 0.0,
        cannons: int = 0,
    ):
        self.__name: str = name
        self.__captain: str = captain
        self.__speed: float = speed
        self.__crew: list[str] = []
        self.__cannons: int = cannons

    def get_name(self) -> str:
        return self.__name

    def get_captain(self) -> str:
        return self.__captain

    def get_crew(self) -> list[str]:
        return self.__crew

    def get_speed(self) -> float:
        return self.__speed

    def get_cannons(self) -> int:
        return self.__cannons
    def display(self) -> None:
        print(
            f"Nom : {self.__name} | Capitaine : {self.__captain} | "
            f"Vitesse : {self.__speed} | Canons : {self.__cannons} | "
            f"Équipage : {self.__crew}"
        )

s1=Ship()
print(s1._Ship__name)
"""marche pas sucre syntaxique pour pas modif sans faire exprès """
"""print(s1.__name)"""
print(s1.display())