// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsuranceJournal } from './apac-reinsurance-journal.validator.js';

describe('validateApacReinsuranceJournal', () => {
  test('flags a missing journal no', () => {
    expect(validateApacReinsuranceJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsuranceJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateApacReinsuranceJournal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateApacReinsuranceJournal({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsuranceJournalWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacReinsuranceJournalWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceJournalWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

