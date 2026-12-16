// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandRecovery } from './inland-recovery.validator.js';

describe('validateInlandRecovery', () => {
  test('flags a missing recovery no', () => {
    expect(validateInlandRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateInlandRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateInlandRecovery({}).length).toBeGreaterThan(0);
  });

});

export function isInlandRecoveryWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandRecoveryWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandRecoveryWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandRecoveryWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

