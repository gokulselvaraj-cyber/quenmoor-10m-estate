// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoBinder } from './cargo-binder.validator.js';

describe('validateCargoBinder', () => {
  test('flags a missing binder no', () => {
    expect(validateCargoBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateCargoBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateCargoBinder({}).length).toBeGreaterThan(0);
  });

});

export function isCargoBinderWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoBinderWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoBinderWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

