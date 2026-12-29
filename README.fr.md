# Allure

Une application d'entraînement pour la **Pebble Time 2** (plateforme `emery`) :
marche, course ou entraînement, avec ta fréquence cardiaque affichée en direct
dans cinq zones d'effort en couleur.

English: [README.md](README.md)

## Fonctions

- Trois activités : marche, course, entraînement, avec un compte à rebours de
  3 secondes, sous forme d'anneau qui se vide dans la couleur de l'activité.
- Fréquence cardiaque en direct. La moitié haute de l'écran change de couleur
  selon la zone d'effort (cinq zones, en pourcentage de ta fréquence maximale
  estimée).
- Durée, pas, distance, allure et vitesse. Le bouton du bas change de métrique.
  Si un objectif de séance est réglé sur le téléphone (pas ou distance), une
  barre se remplit vers lui sur l'écran correspondant et passe au vert une
  fois l'objectif atteint.
- En pause ou en suspension automatique, le bandeau de l'heure est rayé :
  l'état se voit d'un coup d'œil.
- Graphique de fréquence cardiaque réglable : 15 min, 30 min, 1 h ou toute la
  séance (Illimité, par défaut). Les fenêtres utilisent le temps actif, hors
  pauses. Avant d'atteindre la durée choisie, les données disponibles occupent
  toute la largeur du graphique. Les zones apparaissent en couleurs pâles
  derrière la courbe, et la courbe est moyennée sur 60 colonnes pour rester
  lisible sur les longues séances.
- Historique chronologique de huit passages en zone cardiaque au maximum,
  à la place du graphique d'allure. Les colonnes se partagent la largeur,
  grandissent avec la durée du passage et prennent la couleur de sa zone.
  L'échelle verticale progresse par paliers d'une minute ; au neuvième
  passage, la plus ancienne colonne disparaît.
- Écran Musique (facultatif, téléphones Android) : il montre le morceau en
  cours sur le téléphone. Sur cet écran, le bouton du milieu met en lecture
  ou en pause, et un appui long sur Bas passe au morceau suivant.
- Suspension automatique (facultative) : la marche et la course se suspendent
  après 15 secondes sans pas ; l'entraînement quand le poignet ne bouge plus
  et que le cœur redescend, ou après une minute revenu en zone bleue. La
  séance reprend toute seule quand tu bouges de nouveau ou que ton cœur
  remonte.
- Bilan d'effort en fin de séance (de tranquille à épuisant), chaque réponse
  avec la couleur de son niveau d'intensité.
- Résumé de séance : l'icône de l'activité dans un cercle de la couleur de
  l'intensité, quatre cases (durée, distance ou fréquence maximale, fréquence
  moyenne, calories), le temps passé dans chaque zone, la courbe cardiaque de
  toute la séance, puis l'effort, l'intensité et le détail de l'allure.
- Frise de fin de séance : effort ressenti, succès obtenu le cas échéant,
  passages en zone, jalons de distance et de calories, heures de début et de fin.
  Un trait relie les repères dans la barre latérale et les changements de
  zone sont en couleur. La frise peut être désactivée sur le téléphone.
- Journal de sept séances enregistrées au maximum, avec leurs métriques
  détaillées et les temps par zone. Chaque séance reprend la présentation du
  résumé et ajoute une bande des zones dans l'ordre chronologique. En tête du
  Journal, les séances et la distance des 7 derniers jours, avec une barre
  vers l'objectif de la semaine. Lorsqu'il est plein, une confirmation
  précède le remplacement de la plus ancienne séance.
- Réglages sur le téléphone : unités (métriques ou impériales), horloge
  (12 heures avec AM/PM facultatif, ou 24 heures avec ou sans zéro devant
  l'heure), alertes (vibration et son), sexe, âge, taille et poids, plus
  une longueur de pas facultative pour la marche et pour la course.
- La langue suit celle de la montre : anglais, français, allemand, espagnol,
  italien et portugais.

## Comment les valeurs sont calculées

- Fréquence maximale : formule de Tanaka (208 - 0,7 x âge) pour les hommes,
  formule de Gulati (206 - 0,88 x âge) pour les femmes.
- Zones (course et entraînement) : moins de 60 %, 60-70 %, 70-80 %, 80-90 % et
  90 % ou plus de ce maximum. La marche utilise des limites plus basses (53, 64,
  75 et 86 %), car une marche rapide reste loin de l'effort d'une course.
- Fréquence cardiaque au repos facultative : lorsqu'elle est activée et
  exploitable, les seuils utilisent la calibration d'Allure sur la réserve
  cardiaque (basée sur Karvonen), à la place des pourcentages du maximum ci-dessus.
- Alertes (facultatives, réglées sur le téléphone) : vibration et/ou bip à
  chaque kilomètre ou mile (marche et course), et à chaque changement de
  zone cardiaque (20 secondes minimum entre deux alertes). Le bip reste muet
  si la montre est en sourdine.
- Calories : formule de Keytel, à partir de la fréquence moyenne, du poids, de
  l'âge et du sexe.
- Distance : nombre de pas multiplié par une longueur de foulée estimée d'après ta taille (ou réglée par toi sur le
  téléphone). Il n'y a pas de GPS : distance, allure et vitesse sont des
  estimations.

### Passages et totaux par zone

La première zone cardiaque valide commence un passage immédiatement. Une
nouvelle zone doit être maintenue pendant 120 secondes actives consécutives
pour créer un passage. Les excursions plus courtes sont absorbées dans la
dernière zone confirmée, y compris dans son total de temps. À la confirmation,
les 120 secondes sont réattribuées à la nouvelle zone et son début est replacé
au commencement de ce séjour.

Une pause ou une absence de FC annule le changement en attente sans couper le
passage confirmé. Ni les pauses ni les périodes sans FC exploitable ne sont
ajoutées aux totaux de zones.

Cette règle concerne la frise, les colonnes et les totaux par zone, pas la
couleur cardiaque instantanée ni les alertes de zone. Le score d'effort et le
succès d'effort élevé continu conservent leurs calculs fondés sur les mesures.

## Prérequis

- Une Pebble Time 2 (capteur cardiaque indispensable).
- Le SDK Pebble, avec la plateforme `emery`.

## Compiler et installer

```bash
pebble package install @rebble/clay   # page de réglages (première fois)
pebble build
pebble install --emulator emery       # émulateur
pebble install --phone <ip-du-telephone>   # vraie montre, connexion développeur activée
```

## Réglages

Ouvre l'application dans l'application mobile Pebble et appuie sur la roue
dentée. Les valeurs sont conservées sur le téléphone et sur la montre. Tant que
tu ne les as pas enregistrées une fois, des valeurs par défaut sont utilisées
(homme, 35 ans, 175 cm, 75 kg).

En unités impériales, la taille se saisit en pieds et pouces, le poids en
livres et la longueur de pas en pouces. Une longueur de pas personnalisée
se règle séparément pour la marche et pour la course ; une valeur irréaliste
par rapport à ta taille est ignorée.

L'horloge affiche l'heure en 24 heures par défaut. Active l'horloge 12 heures
pour afficher, par exemple, 7:14 au lieu de 07:14, avec un petit AM ou PM
facultatif sous l'heure. En 24 heures, tu peux aussi masquer le zéro devant
l'heure pour afficher 8:05 au lieu de 08:05.

Dans la section Graphiques, choisis la durée affichée du graphique FC. Le choix
est conservé sur la montre et peut changer pendant une séance sans effacer son
historique. Les fenêtres récentes conservent un point toutes les 30 secondes
actives ; la vue Illimité réduit sa résolution sur les longues séances. Les
historiques graphiques restent en RAM pour la séance en cours et ne sont pas
rechargés depuis les entrées du Journal.

## État et limites

- Testée sur une Pebble Time 2 et dans l'émulateur.
- L'enregistrement exige au moins 2 minutes actives et une durée totale de
  18 heures au maximum, pauses comprises. Une séance plus longue n'est pas
  arrêtée automatiquement : sa fin affiche un avertissement et elle ne peut
  pas être enregistrée dans le Journal.
- Distance, allure et vitesse sont affichées en kilomètres ou en miles, selon
  le réglage des unités.
- Les textes allemands, espagnols, italiens et portugais ont été écrits avec
  assistance et n'ont pas été relus par des locuteurs natifs : les corrections
  sont les bienvenues.
- Le chinois n'est pas encore pris en charge ; une montre en chinois affiche
  l'anglais.

## Licences

Le code source est publié sous [licence MIT](LICENSE).
Les polices de `resources/fonts/` gardent leur propre licence (SIL Open Font
License 1.1) : voir [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

Auteur : WayeM
