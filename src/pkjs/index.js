var Clay = require('@rebble/clay');
var clayConfig = require('./config');
var customClay = require('./custom-clay');
var clay = new Clay(clayConfig, customClay);

// ---- Music screen: the track playing on the phone, from the Pebble app's
// Music plugin (Android). The watch asks to play/pause or skip.
var MUSIC_PLUGIN = '00000000-0000-0000-0001-000000000003';
var MUSIC_PLAY_PAUSE = 1;
var MUSIC_NEXT = 2;
var musicPlaying = false;
var lastMusicMessage = '';

function musicText(property, limit) {
  var p = property || {};
  var text = (p.shortText && p.shortText.text) || (p.longText && p.longText.text) || '';
  // Watch fonts have no emoji: drop characters outside the basic plane.
  return text.replace(/[\uD800-\uDFFF]/g, '').replace(/\s+/g, ' ').trim().slice(0, limit);
}

function sendTrack(instances) {
  var track = (instances || [])[0];
  var properties = (track && track.properties) || {};
  var playing = properties.playing && properties.playing.boolean;
  musicPlaying = !!(playing && playing.value);
  var message = {
    MusicTitle: musicText(properties.title, 40),
    MusicArtist: musicText(properties.artist, 34),
    MusicPlaying: musicPlaying ? 1 : 0
  };
  var key = JSON.stringify(message);
  if (key === lastMusicMessage) { return; }
  Pebble.sendAppMessage(message, function() { lastMusicMessage = key; },
                        function() {});
}

Pebble.addEventListener('ready', function() {
  if (typeof Pebble.subscribeToSource !== 'function') { return; }
  try {
    Pebble.subscribeToSource({
      category: 'music',
      item: 'track',
      properties: ['title', 'artist', 'playing'],
      onData: function(envelope) { sendTrack(envelope.instances); },
      onError: function(error) {
        console.log('Music unavailable: ' + (error && error.code));
      }
    });
  } catch (e) {
    console.log('Music subscription failed: ' + e);
  }
});

Pebble.addEventListener('appmessage', function(e) {
  var command = (e.payload || {}).MusicCommand;
  if (command !== MUSIC_PLAY_PAUSE && command !== MUSIC_NEXT) { return; }
  if (typeof Pebble.invokeAction !== 'function') { return; }
  var request = command === MUSIC_NEXT
    ? { plugin: MUSIC_PLUGIN, action: 'next_track', args: {} }
    : { plugin: MUSIC_PLUGIN, action: 'set_playing', args: { on: !musicPlaying } };
  Pebble.invokeAction(request).then(function(result) {
    if (!result.ok) { console.log('Music action failed: ' + result.code); }
  });
});
