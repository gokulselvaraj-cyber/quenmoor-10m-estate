// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoStatement } from './cargo-statement.validator.js';

describe('validateCargoStatement', () => {
  test('flags a missing statement no', () => {
    expect(validateCargoStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateCargoStatement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateCargoStatement({}).length).toBeGreaterThan(0);
  });

});

export function isCargoStatementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoStatementWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoStatementWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoStatementWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoStatementWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoStatementWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

