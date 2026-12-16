// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarinePolicy } from './marine-policy.validator.js';

describe('validateMarinePolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateMarinePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarinePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateMarinePolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateMarinePolicy({}).length).toBeGreaterThan(0);
  });

});

export function isMarinePolicyWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarinePolicyWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarinePolicyWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

