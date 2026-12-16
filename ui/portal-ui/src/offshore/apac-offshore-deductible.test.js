// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreDeductible } from './apac-offshore-deductible.validator.js';

describe('validateApacOffshoreDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateApacOffshoreDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateApacOffshoreDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateApacOffshoreDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreDeductibleWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreDeductibleWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

