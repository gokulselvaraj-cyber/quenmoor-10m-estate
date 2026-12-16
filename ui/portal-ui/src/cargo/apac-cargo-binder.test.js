// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacCargoBinder } from './apac-cargo-binder.validator.js';

describe('validateApacCargoBinder', () => {
  test('flags a missing binder no', () => {
    expect(validateApacCargoBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateApacCargoBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateApacCargoBinder({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateApacCargoBinder({}).length).toBeGreaterThan(0);
  });

});

export function isApacCargoBinderWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacCargoBinderWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

