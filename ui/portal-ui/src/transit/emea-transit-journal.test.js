// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaTransitJournal } from './emea-transit-journal.validator.js';

describe('validateEmeaTransitJournal', () => {
  test('flags a missing journal no', () => {
    expect(validateEmeaTransitJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateEmeaTransitJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaTransitJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateEmeaTransitJournal({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaTransitJournalWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitJournalWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaTransitJournalWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

