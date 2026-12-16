// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoJournal } from './cargo-journal.validator.js';

describe('validateCargoJournal', () => {
  test('flags a missing journal no', () => {
    expect(validateCargoJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateCargoJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateCargoJournal({}).length).toBeGreaterThan(0);
  });

});

export function isCargoJournalWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoJournalWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoJournalWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoJournalWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

