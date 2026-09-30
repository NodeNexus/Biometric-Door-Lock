// DoorLock.ino: enrol with "e", erase with "x", five wrong fingers pause for 30 s.
const UNLOCK_MS = 3000, MAX_WRONG = 5, LOCKOUT_MS = 30000, REFUSE_MS = 1000;

export default {
  speed: 1,
  note: 'Try the right ring finger first. Then send e, press it twice, and try again.',
  controls: [
    { type: 'buttons', id: 'finger', label: 'Press a finger', items: [['thumb', 'Right thumb'], ['ring', 'Right ring finger'], ['smudge', 'A wet finger']] },
    { type: 'buttons', id: 'key', label: 'Send in the Serial Monitor', items: [['e', 'e, add a finger'], ['x', 'x, erase all']] },
  ],
  create: () => ({ saved: ['thumb'], enrol: null, enrolSince: 0, first: null, openUntil: 0, redUntil: 0, wrong: 0, log: ['Fingers enrolled: 1. Send e to add one, x to erase all.'], now: 0 }),
  step(s, c, dt, now) {
    s.now = now;
    if (s.enrol && now - s.enrolSince > 10000) {
      s.log.push(s.enrol === 'first' ? 'No clear print. Try again.' : 'The two prints did not match. Nothing was saved.');
      s.enrol = null;
    }
  },
  act: {
    key(s, c, key, now) {
      if (now < s.openUntil || now < s.redUntil || s.enrol) return;
      if (key === 'x') { s.saved = []; s.log.push('All fingers erased.'); }
      else { s.enrol = 'first'; s.enrolSince = now; s.log.push('Place the finger.'); }
    },
    finger(s, c, finger, now) {
      if (now < s.openUntil || now < s.redUntil) return;
      if (s.enrol === 'first') {
        if (finger === 'smudge') { s.enrol = null; s.log.push('No clear print. Try again.'); return; }
        s.first = finger;
        s.enrol = 'second';
        s.enrolSince = now;
        s.log.push('Lift it.', 'Place the same finger again.');
      } else if (s.enrol === 'second') {
        s.enrol = null;
        if (finger !== s.first) { s.log.push('The two prints did not match. Nothing was saved.'); return; }
        s.saved.push(finger);
        s.log.push(`Saved as number ${s.saved.length}`);
      } else if (finger !== 'smudge') check(s, finger, now);
    },
  },
  outputs: (s) => [['Green LED', s.now < s.openUntil, '#3f8f5f'], ['Red LED', s.now < s.redUntil, '#c8553d'], ['Latch', s.now < s.openUntil ? 'open' : 'closed']],
  mount(stage, { serial, el }, s) {
    const door = el('div', { className: 'bolt', role: 'img' }, el('i'), el('b'), el('u'));
    stage.append(door);
    const print = serial(stage);
    return () => {
      const open = s.now < s.openUntil;
      door.classList.toggle('open', open);
      door.setAttribute('aria-label', open ? 'The latch is open' : 'The latch is closed');
      while (s.log.length) print(s.log.shift());
    };
  },
};

function check(s, finger, now) {
  const number = s.saved.indexOf(finger) + 1;
  if (number) {
    s.wrong = 0;
    s.openUntil = now + UNLOCK_MS;
    s.log.push(`Opened for finger ${number}`);
    return;
  }
  s.log.push('Refused.');
  s.redUntil = now + REFUSE_MS;
  if (++s.wrong >= MAX_WRONG) {
    s.wrong = 0;
    s.redUntil = now + LOCKOUT_MS;
    s.log.push('Too many wrong fingers. Pausing for 30 seconds.');
  }
}
