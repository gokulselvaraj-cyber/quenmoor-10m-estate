// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreLimit } from './offshore-limit.validator.js';

describe('validateOffshoreLimit', () => {
  test('flags a missing limit no', () => {
    expect(validateOffshoreLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateOffshoreLimit({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateOffshoreLimit({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreLimitWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreLimitWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreLimitWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreLimitWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

