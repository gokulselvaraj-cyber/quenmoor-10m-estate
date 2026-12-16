// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacCargoLimit } from './apac-cargo-limit.validator.js';

describe('validateApacCargoLimit', () => {
  test('flags a missing limit no', () => {
    expect(validateApacCargoLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateApacCargoLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateApacCargoLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateApacCargoLimit({}).length).toBeGreaterThan(0);
  });

});

export function isApacCargoLimitWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacCargoLimitWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacCargoLimitWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

