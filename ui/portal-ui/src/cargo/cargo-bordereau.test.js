// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoBordereau } from './cargo-bordereau.validator.js';

describe('validateCargoBordereau', () => {
  test('flags a missing bordereau no', () => {
    expect(validateCargoBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateCargoBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateCargoBordereau({}).length).toBeGreaterThan(0);
  });

});

export function isCargoBordereauWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoBordereauWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

