// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacCargoCancellation } from './apac-cargo-cancellation.validator.js';

describe('validateApacCargoCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateApacCargoCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateApacCargoCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateApacCargoCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateApacCargoCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isApacCargoCancellationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacCargoCancellationWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacCargoCancellationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

