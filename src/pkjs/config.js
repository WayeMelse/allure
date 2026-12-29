// Textes de la page de reglages : selon la langue du telephone
// (navigator.language). Anglais par defaut.
var language = (navigator.language || 'en').substring(0, 2);

var TEXTS = {
  en: {
    intro: 'This information is used to compute heart-rate zones, calories and distance. It stays on your phone and your watch.',
    profile: 'Profile', sex: 'Sex', male: 'Male', female: 'Female',
    age: 'Age (years)', height: 'Height (cm)', weight: 'Weight (kg)',
    save: 'Save',
    stride: 'Step length', strideHint: 'Optional. When the switch is off, Allure estimates your step length from your height.', strideSwitch: 'Use my own step length', strideWalk: 'Walking step (cm)', strideRun: 'Running step (cm)',
    units: 'Units', metric: 'Metric (km, kg)', imperial: 'Imperial (mi, lb)', walkSwitch: 'Use my own walking step length', runSwitch: 'Use my own running step length'
  },
  fr: {
    intro: 'Ces informations servent \u00e0 calculer les zones cardiaques, les calories et la distance parcourue. Elles restent sur votre t\u00e9l\u00e9phone et votre montre.',
    profile: 'Profil', sex: 'Sexe', male: 'Homme', female: 'Femme',
    age: '\u00c2ge (ans)', height: 'Taille (cm)', weight: 'Poids (kg)',
    save: 'Enregistrer',
    stride: 'Longueur de pas', strideHint: 'Facultatif. Si l\u2019option est d\u00e9sactiv\u00e9e, Allure estime votre longueur de pas \u00e0 partir de votre taille.', strideSwitch: 'Utiliser ma longueur de pas', strideWalk: 'Pas en marche (cm)', strideRun: 'Pas en course (cm)',
    units: 'Unit\u00e9s', metric: 'M\u00e9trique (km, kg)', imperial: 'Imp\u00e9rial (mi, lb)', walkSwitch: 'Utiliser ma longueur de pas en marche', runSwitch: 'Utiliser ma longueur de pas en course'
  },
  de: {
    intro: 'Diese Angaben dienen zur Berechnung der Herzfrequenzzonen, Kalorien und Strecke. Sie bleiben auf dem Telefon und auf der Uhr.',
    profile: 'Profil', sex: 'Geschlecht', male: 'M\u00e4nnlich', female: 'Weiblich',
    age: 'Alter (Jahre)', height: 'Gr\u00f6\u00dfe (cm)', weight: 'Gewicht (kg)',
    save: 'Speichern',
    stride: 'Schrittl\u00e4nge', strideHint: 'Optional. Ist der Schalter aus, sch\u00e4tzt Allure Ihre Schrittl\u00e4nge anhand Ihrer Gr\u00f6\u00dfe.', strideSwitch: 'Eigene Schrittl\u00e4nge verwenden', strideWalk: 'Schritt beim Gehen (cm)', strideRun: 'Schritt beim Laufen (cm)',
    units: 'Einheiten', metric: 'Metrisch (km, kg)', imperial: 'Imperial (mi, lb)', walkSwitch: 'Eigene Schrittl\u00e4nge beim Gehen verwenden', runSwitch: 'Eigene Schrittl\u00e4nge beim Laufen verwenden'
  },
  es: {
    intro: 'Estos datos sirven para calcular las zonas de frecuencia card\u00edaca, las calor\u00edas y la distancia recorrida. Se quedan en el tel\u00e9fono y en el reloj.',
    profile: 'Perfil', sex: 'Sexo', male: 'Hombre', female: 'Mujer',
    age: 'Edad (a\u00f1os)', height: 'Altura (cm)', weight: 'Peso (kg)',
    save: 'Guardar',
    stride: 'Longitud de paso', strideHint: 'Opcional. Si el interruptor est\u00e1 desactivado, Allure estima su longitud de paso a partir de su altura.', strideSwitch: 'Usar mi longitud de paso', strideWalk: 'Paso al caminar (cm)', strideRun: 'Paso al correr (cm)',
    units: 'Unidades', metric: 'M\u00e9trico (km, kg)', imperial: 'Imperial (mi, lb)', walkSwitch: 'Usar mi longitud de paso al caminar', runSwitch: 'Usar mi longitud de paso al correr'
  },
  it: {
    intro: 'Questi dati servono a calcolare le zone cardiache, le calorie e la distanza percorsa. Restano sul telefono e sull\'orologio.',
    profile: 'Profilo', sex: 'Sesso', male: 'Uomo', female: 'Donna',
    age: 'Et\u00e0 (anni)', height: 'Altezza (cm)', weight: 'Peso (kg)',
    save: 'Salva',
    stride: 'Lunghezza del passo', strideHint: 'Facoltativo. Con l\u2019interruttore spento, Allure stima la lunghezza del passo dalla tua altezza.', strideSwitch: 'Usa la mia lunghezza del passo', strideWalk: 'Passo camminando (cm)', strideRun: 'Passo correndo (cm)',
    units: 'Unit\u00e0', metric: 'Metrico (km, kg)', imperial: 'Imperiale (mi, lb)', walkSwitch: 'Usa la mia lunghezza del passo camminando', runSwitch: 'Usa la mia lunghezza del passo correndo'
  },
  pt: {
    intro: 'Estes dados servem para calcular as zonas de frequ\u00eancia card\u00edaca, as calorias e a dist\u00e2ncia percorrida. Ficam no telefone e no rel\u00f3gio.',
    profile: 'Perfil', sex: 'Sexo', male: 'Masculino', female: 'Feminino',
    age: 'Idade (anos)', height: 'Altura (cm)', weight: 'Peso (kg)',
    save: 'Guardar',
    stride: 'Comprimento do passo', strideHint: 'Opcional. Com o interruptor desligado, o Allure estima o comprimento do passo a partir da sua altura.', strideSwitch: 'Usar o meu comprimento do passo', strideWalk: 'Passo a caminhar (cm)', strideRun: 'Passo a correr (cm)',
    units: 'Unidades', metric: 'M\u00e9trico (km, kg)', imperial: 'Imperial (mi, lb)', walkSwitch: 'Usar o meu comprimento do passo a caminhar', runSwitch: 'Usar o meu comprimento do passo a correr'
  }
};

var CLOCK_TEXTS = {
  en: { clock: 'Clock', clock12: 'Use 12-hour clock', ampm: 'Show AM/PM', hideZero: 'Hide the leading zero in the hour' },
  fr: { clock: 'Horloge', clock12: 'Horloge 12 heures', ampm: 'Afficher AM/PM', hideZero: 'Masquer le z\u00e9ro devant l\u2019heure' },
  de: { clock: 'Uhr', clock12: '12-Stunden-Format verwenden', ampm: 'AM/PM anzeigen', hideZero: 'F\u00fchrende Null bei der Stunde ausblenden' },
  es: { clock: 'Reloj', clock12: 'Usar reloj de 12 horas', ampm: 'Mostrar AM/PM', hideZero: 'Ocultar el cero inicial de la hora' },
  it: { clock: 'Orologio', clock12: 'Usa il formato a 12 ore', ampm: 'Mostra AM/PM', hideZero: 'Nascondi lo zero iniziale dell\u2019ora' },
  pt: { clock: 'Rel\u00f3gio', clock12: 'Usar rel\u00f3gio de 12 horas', ampm: 'Mostrar AM/PM', hideZero: 'Ocultar o zero inicial da hora' }
};
var tc = CLOCK_TEXTS[language] || CLOCK_TEXTS.en;
var t = TEXTS[language] || TEXTS.en;

var ALERT_TEXTS = {
  en: { title: 'Alerts', vibKm: 'Vibrate at each km or mile', vibZone: 'Vibrate when the heart-rate zone changes', sndKm: 'Beep at each km or mile', sndZone: 'Beep when the heart-rate zone changes', hint: 'Zone alerts wait at least 20 seconds between two alerts. No sound if the watch is muted or in Quiet Time.' },
  fr: { title: 'Alertes', vibKm: 'Vibrer \u00e0 chaque km ou mile', vibZone: 'Vibrer quand la zone cardiaque change', sndKm: 'Bip \u00e0 chaque km ou mile', sndZone: 'Bip quand la zone cardiaque change', hint: 'Les alertes de zone attendent au moins 20 secondes entre deux alertes. Pas de son si la montre est en sourdine.' },
  de: { title: 'Hinweise', vibKm: 'Vibrieren bei jedem km oder jeder Meile', vibZone: 'Vibrieren bei Wechsel der Herzfrequenzzone', sndKm: 'Signalton bei jedem km oder jeder Meile', sndZone: 'Signalton bei Wechsel der Herzfrequenzzone', hint: 'Zonenhinweise warten mindestens 20 Sekunden. Kein Ton, wenn die Uhr stummgeschaltet ist.' },
  es: { title: 'Avisos', vibKm: 'Vibrar en cada km o milla', vibZone: 'Vibrar al cambiar la zona card\u00edaca', sndKm: 'Pitido en cada km o milla', sndZone: 'Pitido al cambiar la zona card\u00edaca', hint: 'Los avisos de zona esperan al menos 20 segundos. Sin sonido si el reloj est\u00e1 silenciado.' },
  it: { title: 'Avvisi', vibKm: 'Vibra a ogni km o miglio', vibZone: 'Vibra al cambio di zona cardiaca', sndKm: 'Segnale acustico a ogni km o miglio', sndZone: 'Segnale acustico al cambio di zona cardiaca', hint: 'Gli avvisi di zona attendono almeno 20 secondi. Nessun suono se l\u2019orologio \u00e8 silenzioso.' },
  pt: { title: 'Alertas', vibKm: 'Vibrar a cada km ou milha', vibZone: 'Vibrar quando a zona card\u00edaca muda', sndKm: 'Sinal sonoro a cada km ou milha', sndZone: 'Sinal sonoro quando a zona card\u00edaca muda', hint: 'Os alertas de zona esperam pelo menos 20 segundos. Sem som se o rel\u00f3gio estiver silenciado.' }
};
var ta = ALERT_TEXTS[language] || ALERT_TEXTS.en;

var VIBRATION_TEXTS = {
  en: { label: 'Alert vibrations', low: 'Discreet', normal: 'Normal', high: 'Reinforced' },
  fr: { label: 'Vibrations des alertes', low: 'Discr\u00e8tes', normal: 'Normales', high: 'Renforc\u00e9es' },
  de: { label: 'Hinweisvibrationen', low: 'Dezent', normal: 'Normal', high: 'Verst\u00e4rkt' },
  es: { label: 'Vibraciones de los avisos', low: 'Discretas', normal: 'Normales', high: 'Reforzadas' },
  it: { label: 'Vibrazioni degli avvisi', low: 'Discrete', normal: 'Normali', high: 'Rinforzate' },
  pt: { label: 'Vibra\u00e7\u00f5es dos alertas', low: 'Discretas', normal: 'Normais', high: 'Refor\u00e7adas' }
};
var tv = VIBRATION_TEXTS[language] || VIBRATION_TEXTS.en;


var RESTING_TEXTS = {
  en: { on: 'Use my resting heart rate', rate: 'Resting heart rate (bpm)', hint: 'Optional. When on, heart-rate zones use your heart-rate reserve (Karvonen method). Measure it at rest, for example just after waking up.' },
  fr: { on: 'Utiliser ma fr\u00e9quence cardiaque au repos', rate: 'FC au repos (bpm)', hint: 'Facultatif. Si l\u2019option est activ\u00e9e, les zones cardiaques utilisent votre r\u00e9serve cardiaque (m\u00e9thode de Karvonen). Mesurez-la au repos, par exemple au r\u00e9veil.' },
  de: { on: 'Meinen Ruhepuls verwenden', rate: 'Ruhepuls (bpm)', hint: 'Optional. Wenn aktiviert, nutzen die Herzfrequenzzonen Ihre Herzfrequenzreserve (Karvonen-Methode). Messen Sie ihn in Ruhe, z. B. direkt nach dem Aufwachen.' },
  es: { on: 'Usar mi frecuencia card\u00edaca en reposo', rate: 'Frecuencia en reposo (bpm)', hint: 'Opcional. Si est\u00e1 activado, las zonas card\u00edacas usan su reserva card\u00edaca (m\u00e9todo de Karvonen). M\u00eddala en reposo, por ejemplo al despertar.' },
  it: { on: 'Usa la mia frequenza cardiaca a riposo', rate: 'FC a riposo (bpm)', hint: 'Facoltativo. Se attivo, le zone cardiache usano la tua riserva cardiaca (metodo di Karvonen). Misurala a riposo, ad esempio al risveglio.' },
  pt: { on: 'Usar a minha frequ\u00eancia card\u00edaca em repouso', rate: 'FC em repouso (bpm)', hint: 'Opcional. Se ativado, as zonas card\u00edacas usam a sua reserva card\u00edaca (m\u00e9todo de Karvonen). Me\u00e7a-a em repouso, por exemplo ao acordar.' }
};
var trh = RESTING_TEXTS[language] || RESTING_TEXTS.en;

var INTERVAL_TEXTS = {
  en: { label: 'Regular alert', off: 'Off', min: 'min', vib: 'Vibrate at each interval', snd: 'Beep at each interval' },
  fr: { label: 'Alerte r\u00e9guli\u00e8re', off: 'D\u00e9sactiv\u00e9e', min: 'min', vib: 'Vibrer \u00e0 chaque intervalle', snd: 'Bip \u00e0 chaque intervalle' },
  de: { label: 'Regelm\u00e4\u00dfiger Hinweis', off: 'Aus', min: 'Min.', vib: 'Bei jedem Intervall vibrieren', snd: 'Signalton bei jedem Intervall' },
  es: { label: 'Aviso peri\u00f3dico', off: 'Desactivado', min: 'min', vib: 'Vibrar en cada intervalo', snd: 'Pitido en cada intervalo' },
  it: { label: 'Avviso periodico', off: 'Disattivato', min: 'min', vib: 'Vibra a ogni intervallo', snd: 'Segnale acustico a ogni intervallo' },
  pt: { label: 'Alerta regular', off: 'Desligado', min: 'min', vib: 'Vibrar a cada intervalo', snd: 'Sinal sonoro a cada intervalo' }
};
var ti = INTERVAL_TEXTS[language] || INTERVAL_TEXTS.en;
var intervalOptions = [{ "label": ti.off, "value": "0" }].concat(
  [2, 5, 10, 15, 20, 30, 60].map(function (m) {
    return { "label": m + ' ' + ti.min, "value": String(m) };
  }));

// Libelles imperiaux deduits des libelles metriques deja traduits.
var heightFt = t.height.replace('(cm)', '(ft)');
var heightIn = t.height.replace('(cm)', '(in)');
var weightLb = t.weight.replace('(kg)', '(lb)');
var walkInch = t.strideWalk.replace('(cm)', '(in)');
var runInch = t.strideRun.replace('(cm)', '(in)');

var GOALS_TEXTS = {
  en: { title: 'Goals', steps: 'Session step goal', dist: 'Session distance goal (km)', weekDist: '7-day distance goal (km)', weekSessions: '7-day session goal', hint: 'Set a session goal (steps or distance) for the Bullseye achievement. Set a goal to 0 to disable it.' },
  fr: { title: 'Objectifs', steps: 'Objectif de pas par s\u00e9ance', dist: 'Objectif de distance par s\u00e9ance (km)', weekDist: 'Objectif de distance sur 7 jours (km)', weekSessions: 'Objectif de s\u00e9ances sur 7 jours', hint: 'D\u00e9finissez un objectif par s\u00e9ance (pas ou distance) pour le succ\u00e8s \u00ab Dans le mille \u00bb. Mettez un objectif \u00e0 0 pour le d\u00e9sactiver.' },
  de: { title: 'Ziele', steps: 'Schrittziel pro Einheit', dist: 'Streckenziel pro Einheit (km)', weekDist: '7-Tage-Streckenziel (km)', weekSessions: 'Ziel f\u00fcr Einheiten in 7 Tagen', hint: 'Lege ein Ziel pro Einheit (Schritte oder Strecke) f\u00fcr \u201eVolltreffer\u201c fest. Setze ein Ziel auf 0, um es zu deaktivieren.' },
  es: { title: 'Objetivos', steps: 'Objetivo de pasos por sesi\u00f3n', dist: 'Objetivo de distancia por sesi\u00f3n (km)', weekDist: 'Objetivo de distancia en 7 d\u00edas (km)', weekSessions: 'Objetivo de sesiones en 7 d\u00edas', hint: 'Define un objetivo por sesi\u00f3n (pasos o distancia) para el logro \u00abEn el blanco\u00bb. Pon un objetivo en 0 para desactivarlo.' },
  it: { title: 'Obiettivi', steps: 'Obiettivo passi per sessione', dist: 'Obiettivo distanza per sessione (km)', weekDist: 'Obiettivo distanza su 7 giorni (km)', weekSessions: 'Obiettivo sessioni su 7 giorni', hint: 'Imposta un obiettivo per sessione (passi o distanza) per il traguardo \u00abNel segno\u00bb. Imposta un obiettivo a 0 per disattivarlo.' },
  pt: { title: 'Metas', steps: 'Meta de passos por sess\u00e3o', dist: 'Meta de dist\u00e2ncia por sess\u00e3o (km)', weekDist: 'Meta de dist\u00e2ncia em 7 dias (km)', weekSessions: 'Meta de sess\u00f5es em 7 dias', hint: 'Defina uma meta por sess\u00e3o (passos ou dist\u00e2ncia) para a conquista \u00abNa mosca\u00bb. Coloque uma meta em 0 para desativ\u00e1-la.' }
};
var tg = GOALS_TEXTS[language] || GOALS_TEXTS.en;

var GRAPH_TEXTS = {
  "en": {
    "title": "Graphs",
    "label": "Heart-rate graph: time window",
    "unlimited": "Unlimited",
    "hint": "Limited windows show the latest active minutes. Unlimited shows the whole session."
  },
  "fr": {
    "title": "Graphiques",
    "label": "Graphique FC : dur\u00e9e affich\u00e9e",
    "unlimited": "Illimit\u00e9",
    "hint": "Les fen\u00eatres montrent les derni\u00e8res minutes actives. Illimit\u00e9 affiche toute la s\u00e9ance."
  },
  "de": {
    "title": "Diagramme",
    "label": "Herzfrequenzdiagramm: Zeitfenster",
    "unlimited": "Unbegrenzt",
    "hint": "Zeitfenster zeigen die letzten aktiven Minuten. Unbegrenzt zeigt die gesamte Einheit."
  },
  "es": {
    "title": "Gr\u00e1ficos",
    "label": "Gr\u00e1fico de frecuencia card\u00edaca: duraci\u00f3n",
    "unlimited": "Sin l\u00edmite",
    "hint": "Las ventanas muestran los \u00faltimos minutos activos. Sin l\u00edmite muestra toda la sesi\u00f3n."
  },
  "it": {
    "title": "Grafici",
    "label": "Grafico della frequenza cardiaca: durata",
    "unlimited": "Illimitato",
    "hint": "Le finestre mostrano gli ultimi minuti attivi. Illimitato mostra tutta la sessione."
  },
  "pt": {
    "title": "Gr\u00e1ficos",
    "label": "Gr\u00e1fico da frequ\u00eancia card\u00edaca: dura\u00e7\u00e3o",
    "unlimited": "Ilimitado",
    "hint": "As janelas mostram os \u00faltimos minutos ativos. Ilimitado mostra toda a sess\u00e3o."
  }
};
var tgraph = GRAPH_TEXTS[language] || GRAPH_TEXTS.en;

var AUTO_PAUSE_TEXTS = {
  en: { title: 'Automatic suspension', on: 'Suspend the session automatically', hint: 'Walking and running: the session is suspended when you stop walking for 15 seconds. Training: when your wrist barely moves and your heart rate drops, or when your heart rate stays in the blue zone for a minute after leaving it. Measurements stop and the time counts as a pause. It resumes on its own when you move again or your heart rate rises. Turn it off for strength training, where you rest between sets. Training requires the heart-rate sensor.' },
  fr: { title: 'Suspension automatique', on: 'Suspendre la s\u00e9ance automatiquement', hint: 'Marche et course : la s\u00e9ance est suspendue quand vous cessez de marcher pendant 15 secondes. Entra\u00eenement : quand votre poignet bouge \u00e0 peine et que votre rythme cardiaque baisse, ou quand votre c\u0153ur reste une minute en zone bleue apr\u00e8s en \u00eatre sorti. Les mesures s\u2019arr\u00eatent et ce temps compte comme une pause. Elle reprend toute seule quand vous bougez de nouveau ou que votre c\u0153ur remonte. \u00c0 d\u00e9sactiver pour la musculation, o\u00f9 vous r\u00e9cup\u00e9rez entre les s\u00e9ries. L\u2019entra\u00eenement n\u00e9cessite le capteur cardiaque.' },
  de: { title: 'Automatisches Anhalten', on: 'Einheit automatisch anhalten', hint: 'Gehen und Laufen: Die Einheit wird angehalten, wenn Sie 15 Sekunden lang nicht mehr gehen. Training: wenn sich Ihr Handgelenk kaum bewegt und Ihr Puls sinkt, oder wenn Ihr Puls eine Minute im blauen Bereich bleibt, nachdem er ihn verlassen hatte. Die Messungen stoppen und die Zeit z\u00e4hlt als Pause. Sie l\u00e4uft von selbst weiter, sobald Sie sich wieder bewegen oder Ihr Puls steigt. Beim Krafttraining mit Pausen zwischen den S\u00e4tzen ausschalten. Das Training ben\u00f6tigt den Herzfrequenzsensor.' },
  es: { title: 'Suspensi\u00f3n autom\u00e1tica', on: 'Suspender la sesi\u00f3n autom\u00e1ticamente', hint: 'Caminar y correr: la sesi\u00f3n se suspende cuando deja de caminar durante 15 segundos. Entrenamiento: cuando su mu\u00f1eca apenas se mueve y su frecuencia card\u00edaca baja, o cuando su frecuencia card\u00edaca se queda un minuto en la zona azul despu\u00e9s de haber salido de ella. Las mediciones se detienen y ese tiempo cuenta como pausa. Se reanuda sola cuando vuelve a moverse o su frecuencia card\u00edaca sube. Desact\u00edvela para el entrenamiento de fuerza, con descansos entre series. El entrenamiento requiere el sensor card\u00edaco.' },
  it: { title: 'Sospensione automatica', on: 'Sospendi la sessione automaticamente', hint: 'Camminata e corsa: la sessione viene sospesa quando smetti di camminare per 15 secondi. Allenamento: quando il polso si muove appena e la frequenza cardiaca scende, oppure quando la frequenza cardiaca resta un minuto nella zona blu dopo esserne uscita. Le misure si fermano e quel tempo conta come pausa. Riprende da sola quando ti muovi di nuovo o la frequenza cardiaca risale. Disattivala per l\u2019allenamento di forza, con recuperi tra le serie. L\u2019allenamento richiede il sensore cardiaco.' },
  pt: { title: 'Suspens\u00e3o autom\u00e1tica', on: 'Suspender a sess\u00e3o automaticamente', hint: 'Caminhada e corrida: a sess\u00e3o \u00e9 suspensa quando deixa de caminhar durante 15 segundos. Treino: quando o pulso quase n\u00e3o se mexe e a frequ\u00eancia card\u00edaca desce, ou quando a frequ\u00eancia card\u00edaca fica um minuto na zona azul depois de ter sa\u00eddo dela. As medi\u00e7\u00f5es param e esse tempo conta como pausa. Retoma sozinha quando volta a mexer-se ou a frequ\u00eancia card\u00edaca sobe. Desative-a no treino de for\u00e7a, com descansos entre s\u00e9ries. O treino requer o sensor card\u00edaco.' }
};
var tap = AUTO_PAUSE_TEXTS[language] || AUTO_PAUSE_TEXTS.en;

var MUSIC_TEXTS = {
  en: { title: 'Music', on: 'Show the Music screen', hint: 'During a session, press Down until the Music screen: it shows the track playing on your phone. On this screen the middle button plays or pauses, and a long press on Down skips to the next track. Works with Android phones.' },
  fr: { title: 'Musique', on: 'Afficher l\u2019\u00e9cran Musique', hint: 'Pendant une s\u00e9ance, appuyez sur Bas jusqu\u2019\u00e0 l\u2019\u00e9cran Musique : il montre le morceau en cours sur votre t\u00e9l\u00e9phone. Sur cet \u00e9cran, le bouton du milieu met en lecture ou en pause, et un appui long sur Bas passe au morceau suivant. Fonctionne avec les t\u00e9l\u00e9phones Android.' },
  de: { title: 'Musik', on: 'Musik-Bildschirm anzeigen', hint: 'Dr\u00fccken Sie w\u00e4hrend einer Einheit auf Unten bis zum Musik-Bildschirm: Er zeigt den Titel, der auf Ihrem Telefon l\u00e4uft. Auf diesem Bildschirm startet oder pausiert die mittlere Taste die Wiedergabe, und langes Dr\u00fccken auf Unten springt zum n\u00e4chsten Titel. Funktioniert mit Android-Telefonen.' },
  es: { title: 'M\u00fasica', on: 'Mostrar la pantalla M\u00fasica', hint: 'Durante una sesi\u00f3n, pulse Abajo hasta la pantalla M\u00fasica: muestra la canci\u00f3n que suena en su tel\u00e9fono. En esta pantalla, el bot\u00f3n central reproduce o pausa, y una pulsaci\u00f3n larga en Abajo pasa a la siguiente canci\u00f3n. Funciona con tel\u00e9fonos Android.' },
  it: { title: 'Musica', on: 'Mostra la schermata Musica', hint: 'Durante una sessione, premi Gi\u00f9 fino alla schermata Musica: mostra il brano in riproduzione sul telefono. In questa schermata il pulsante centrale avvia o mette in pausa, e una pressione lunga su Gi\u00f9 passa al brano successivo. Funziona con i telefoni Android.' },
  pt: { title: 'M\u00fasica', on: 'Mostrar o ecr\u00e3 M\u00fasica', hint: 'Durante uma sess\u00e3o, prima Baixo at\u00e9 ao ecr\u00e3 M\u00fasica: mostra a faixa que est\u00e1 a tocar no telefone. Neste ecr\u00e3, o bot\u00e3o do meio reproduz ou pausa, e um toque longo em Baixo passa \u00e0 faixa seguinte. Funciona com telefones Android.' }
};
var tmu = MUSIC_TEXTS[language] || MUSIC_TEXTS.en;

var TIMELINE_TEXTS = {
  en: { title: 'Timeline', on: 'Show the timeline', hint: 'After a session, the timeline replays it step by step: start, zone changes, distance and calorie milestones, end. When it is off, the summary opens directly.' },
  fr: { title: 'Frise', on: 'Afficher la frise', hint: 'Apr\u00e8s une s\u00e9ance, la frise la retrace \u00e9tape par \u00e9tape : d\u00e9part, changements de zone, paliers de distance et de calories, fin. D\u00e9sactiv\u00e9e, le r\u00e9sum\u00e9 s\u2019ouvre directement.' },
  de: { title: 'Zeitleiste', on: 'Zeitleiste anzeigen', hint: 'Nach einer Einheit zeigt die Zeitleiste sie Schritt f\u00fcr Schritt: Start, Zonenwechsel, Strecken- und Kalorienmarken, Ende. Ist sie aus, \u00f6ffnet sich direkt die Zusammenfassung.' },
  es: { title: 'Cronolog\u00eda', on: 'Mostrar la cronolog\u00eda', hint: 'Tras una sesi\u00f3n, la cronolog\u00eda la repasa paso a paso: inicio, cambios de zona, hitos de distancia y calor\u00edas, final. Si est\u00e1 desactivada, el resumen se abre directamente.' },
  it: { title: 'Cronologia', on: 'Mostra la cronologia', hint: 'Dopo una sessione, la cronologia la ripercorre passo dopo passo: inizio, cambi di zona, traguardi di distanza e calorie, fine. Se \u00e8 disattivata, si apre subito il riepilogo.' },
  pt: { title: 'Cronologia', on: 'Mostrar a cronologia', hint: 'Ap\u00f3s uma sess\u00e3o, a cronologia percorre-a passo a passo: in\u00edcio, mudan\u00e7as de zona, marcos de dist\u00e2ncia e calorias, fim. Desativada, o resumo abre diretamente.' }
};
var ttl = TIMELINE_TEXTS[language] || TIMELINE_TEXTS.en;

module.exports = [
  { "type": "heading", "defaultValue": "Allure" },
  { "type": "text", "defaultValue": t.intro },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": t.units },
      {
        "type": "radiogroup",
        "messageKey": "Units",
        "label": t.units,
        "defaultValue": "0",
        "options": [
          { "label": t.metric, "value": "0" },
          { "label": t.imperial, "value": "1" }
        ]
      }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": tc.clock },
      { "type": "toggle", "messageKey": "Clock12h", "label": tc.clock12,
        "defaultValue": false },
      { "type": "toggle", "messageKey": "ShowAmPm", "label": tc.ampm,
        "defaultValue": true },
      { "type": "toggle", "messageKey": "HideHourZero", "label": tc.hideZero,
        "defaultValue": false }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": tgraph.title },
      {
        "type": "select",
        "messageKey": "HrGraphMinutes",
        "label": tgraph.label,
        "defaultValue": "0",
        "serializeValueAs": "integer",
        "options": [
          { "label": "15 min", "value": "15" },
          { "label": "30 min", "value": "30" },
          { "label": "1 h", "value": "60" },
          { "label": tgraph.unlimited, "value": "0" }
        ]
      },
      { "type": "text", "defaultValue": tgraph.hint }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": tap.title },
      { "type": "toggle", "messageKey": "AutoPause", "label": tap.on,
        "defaultValue": false },
      { "type": "text", "defaultValue": tap.hint }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": tmu.title },
      { "type": "toggle", "messageKey": "MusicScreen", "label": tmu.on,
        "defaultValue": true },
      { "type": "text", "defaultValue": tmu.hint }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": ttl.title },
      { "type": "toggle", "messageKey": "ShowTimeline", "label": ttl.on,
        "defaultValue": true },
      { "type": "text", "defaultValue": ttl.hint }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": ta.title },
      {
        "type": "select",
        "messageKey": "VibrationLevel",
        "label": tv.label,
        "defaultValue": "1",
        "serializeValueAs": "integer",
        "options": [
          { "label": tv.low, "value": "0" },
          { "label": tv.normal, "value": "1" },
          { "label": tv.high, "value": "2" }
        ]
      },
      { "type": "toggle", "messageKey": "VibrateKm", "label": ta.vibKm,
        "defaultValue": false },
      { "type": "toggle", "messageKey": "VibrateZone", "label": ta.vibZone,
        "defaultValue": false },
      { "type": "toggle", "messageKey": "SoundKm", "label": ta.sndKm,
        "defaultValue": false },
      { "type": "toggle", "messageKey": "SoundZone", "label": ta.sndZone,
        "defaultValue": false },
      { "type": "select", "messageKey": "IntervalMin", "label": ti.label,
        "defaultValue": "0", "options": intervalOptions },
      { "type": "toggle", "messageKey": "VibrateInterval", "label": ti.vib,
        "defaultValue": false },
      { "type": "toggle", "messageKey": "SoundInterval", "label": ti.snd,
        "defaultValue": false },
      { "type": "text", "defaultValue": ta.hint }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": t.profile },
      {
        "type": "radiogroup",
        "messageKey": "Sex",
        "label": t.sex,
        "defaultValue": "1",
        "options": [
          { "label": t.male, "value": "1" },
          { "label": t.female, "value": "0" }
        ]
      },
      { "type": "input", "messageKey": "Age", "label": t.age,
        "defaultValue": 35, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 10, "max": 100, "step": 1, "required": true } },
      { "type": "input", "messageKey": "Height", "label": t.height,
        "defaultValue": 175, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 120, "max": 230, "step": 1, "required": true } },
      { "type": "input", "messageKey": "HeightFt", "label": heightFt,
        "defaultValue": 5, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 4, "max": 7, "step": 1, "required": true } },
      { "type": "input", "messageKey": "HeightIn", "label": heightIn,
        "defaultValue": 9, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 0, "max": 11, "step": 1, "required": true } },
      { "type": "input", "messageKey": "Weight", "label": t.weight,
        "defaultValue": 75, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 30, "max": 250, "step": 1, "required": true } },
      { "type": "input", "messageKey": "WeightLb", "label": weightLb,
        "defaultValue": 165, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 66, "max": 550, "step": 1, "required": true } },
      { "type": "toggle", "messageKey": "RestingHrOn", "label": trh.on,
        "defaultValue": false },
      { "type": "input", "messageKey": "RestingHr", "label": trh.rate,
        "defaultValue": 60, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 35, "max": 110, "step": 1, "required": true } },
      { "type": "text", "defaultValue": trh.hint }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": t.stride },
      { "type": "text", "defaultValue": t.strideHint },
      { "type": "toggle", "messageKey": "StrideWalkOn", "label": t.walkSwitch,
        "defaultValue": false },
      { "type": "input", "messageKey": "StrideWalk", "label": t.strideWalk,
        "defaultValue": 70, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 30, "max": 100, "step": 1, "required": true } },
      { "type": "input", "messageKey": "StrideWalkInch", "label": walkInch,
        "defaultValue": 28, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 12, "max": 39, "step": 1, "required": true } },
      { "type": "toggle", "messageKey": "StrideRunOn", "label": t.runSwitch,
        "defaultValue": false },
      { "type": "input", "messageKey": "StrideRun", "label": t.strideRun,
        "defaultValue": 100, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 40, "max": 160, "step": 1, "required": true } },
      { "type": "input", "messageKey": "StrideRunInch", "label": runInch,
        "defaultValue": 39, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 16, "max": 63, "step": 1, "required": true } }
    ]
  },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": tg.title },
      { "type": "input", "messageKey": "GoalSessionSteps", "label": tg.steps,
        "defaultValue": 0, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 0, "max": 30000, "step": 500, "required": true } },
      { "type": "input", "messageKey": "GoalSessionDistanceKm", "label": tg.dist,
        "defaultValue": 0, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 0, "max": 50, "step": 1, "required": true } },
      { "type": "input", "messageKey": "GoalWeekDistanceKm", "label": tg.weekDist,
        "defaultValue": 50, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 0, "max": 200, "step": 5, "required": true } },
      { "type": "input", "messageKey": "GoalWeekSessions", "label": tg.weekSessions,
        "defaultValue": 0, "serializeValueAs": "integer",
        "attributes": { "type": "number", "min": 0, "max": 14, "step": 1, "required": true } },
      { "type": "text", "defaultValue": tg.hint }
    ]
  },
  { "type": "submit", "defaultValue": t.save }
];
