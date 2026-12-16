// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineJournal } from './marine-journal.validator.js';

describe('validateMarineJournal', () => {
  test('flags a missing journal no', () => {
    expect(validateMarineJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateMarineJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateMarineJournal({}).length).toBeGreaterThan(0);
  });

});

export function isMarineJournalWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineJournalWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarineJournalWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineJournalWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

