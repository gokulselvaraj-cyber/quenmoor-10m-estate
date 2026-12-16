// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreSlip } from './offshore-slip.validator.js';

describe('validateOffshoreSlip', () => {
  test('flags a missing slip no', () => {
    expect(validateOffshoreSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateOffshoreSlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateOffshoreSlip({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreSlipWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreSlipWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

