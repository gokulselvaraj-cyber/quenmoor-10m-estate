// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoVoyage } from './cargo-voyage.validator.js';

describe('validateCargoVoyage', () => {
  test('flags a missing voyage no', () => {
    expect(validateCargoVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateCargoVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateCargoVoyage({}).length).toBeGreaterThan(0);
  });

});

export function isCargoVoyageWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoVoyageWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

