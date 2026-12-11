
--2
SELECT p.id, p.nom, COUNT(a.idPokemon) AS nb_apparitions
FROM Pokemon p
LEFT JOIN Apparition a ON p.id = a.idPokemon
GROUP BY p.id, p.nom
HAVING COUNT(a.idPokemon) > (
    SELECT AVG(nb)
    FROM (
        SELECT COUNT(a2.idPokemon) AS nb
        FROM Pokemon p2
        LEFT JOIN Apparition a2 ON p2.id = a2.idPokemon
        GROUP BY p2.id
    ) AS compte_apparitions
);

--3
SELECT j.pseudonyme, j.sexe, j.niveau, COUNT(p.id) AS nb_pokemons
FROM Joueur j
LEFT JOIN Pokemon p ON j.pseudonyme = p.idJoueur
GROUP BY j.pseudonyme, j.sexe, j.niveau
ORDER BY nb_pokemons DESC, j.niveau DESC;


--4
SELECT p.id, p.nom
FROM Pokemon p
JOIN Apparition a ON p.id = a.idPokemon
GROUP BY p.id, p.nom
HAVING COUNT(DISTINCT a.idEmplacement) = (SELECT COUNT(*) FROM Emplacement);

--5
SELECT j.pseudonyme
FROM Joueur j
JOIN Pokemon p ON j.pseudonyme = p.idJoueur
GROUP BY j.pseudonyme
HAVING COUNT(DISTINCT p.espece) = (SELECT COUNT(DISTINCT espece) FROM Pokemon);

--6
SELECT COUNT(DISTINCT p.idJoueur) AS nb_joueurs
FROM Pokemon p
JOIN Apparition a ON p.id = a.idPokemon
JOIN Emplacement e ON a.idEmplacement = e.id
WHERE e.latitude = (SELECT MAX(latitude) FROM Emplacement);

--7
SELECT e.id, e.nom, e.couleur, COUNT(*) AS nb_prises
FROM Equipe e
JOIN Defense d ON e.id = d.idEquipe
GROUP BY e.id, e.nom, e.couleur
HAVING COUNT(*) >= ALL (
    SELECT COUNT(*)
    FROM Defense
    GROUP BY idEquipe
);

--8
SELECT MIN(a.horaire) AS premiere_apparition, MAX(a.horaire) AS derniere_apparition
FROM Apparition a
JOIN Pokemon p ON a.idPokemon = p.id
JOIN Joueur j ON p.idJoueur = j.pseudonyme
WHERE j.idEquipe IN (
    SELECT idEquipe
    FROM Defense
    GROUP BY idEquipe
    HAVING COUNT(*) >= ALL (
        SELECT COUNT(*)
        FROM Defense
        GROUP BY idEquipe
    )
);

--9
SELECT j1.pseudonyme, j1.niveau, j1.idEquipe
FROM Joueur j1
WHERE j1.niveau = (
    SELECT MAX(j2.niveau)
    FROM Joueur j2
    WHERE j2.idEquipe = j1.idEquipe
);

--10
SELECT p1.nom
FROM Pokemon p1
WHERE p1.pointCombat > (
    SELECT AVG(p2.pointCombat)
    FROM Pokemon p2
    WHERE p2.idJoueur = p1.idJoueur
);