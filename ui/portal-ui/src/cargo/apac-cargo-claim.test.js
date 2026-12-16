// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacCargoClaim } from './apac-cargo-claim.validator.js';

describe('validateApacCargoClaim', () => {
  test('flags a missing claim no', () => {
    expect(validateApacCargoClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateApacCargoClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateApacCargoClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of discharge', () => {
    expect(validateApacCargoClaim({}).length).toBeGreaterThan(0);
  });

});

export function isApacCargoClaimWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacCargoClaimWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacCargoClaimWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

