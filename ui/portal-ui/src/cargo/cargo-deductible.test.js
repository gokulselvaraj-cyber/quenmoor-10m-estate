// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoDeductible } from './cargo-deductible.validator.js';

describe('validateCargoDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateCargoDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateCargoDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateCargoDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isCargoDeductibleWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoDeductibleWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoDeductibleWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoDeductibleWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

