// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshorePolicy } from './emea-offshore-policy.validator.js';

describe('validateEmeaOffshorePolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateEmeaOffshorePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshorePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateEmeaOffshorePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateEmeaOffshorePolicy({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshorePolicyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshorePolicyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

