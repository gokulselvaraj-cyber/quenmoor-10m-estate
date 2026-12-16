// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacProjectJournal } from './apac-project-journal.validator.js';

describe('validateApacProjectJournal', () => {
  test('flags a missing journal no', () => {
    expect(validateApacProjectJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateApacProjectJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacProjectJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateApacProjectJournal({}).length).toBeGreaterThan(0);
  });

});

export function isApacProjectJournalWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectJournalWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectJournalWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectJournalWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacProjectJournalWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

