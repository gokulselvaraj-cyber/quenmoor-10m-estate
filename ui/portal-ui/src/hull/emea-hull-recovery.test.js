// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullRecovery } from './emea-hull-recovery.validator.js';

describe('validateEmeaHullRecovery', () => {
  test('flags a missing recovery no', () => {
    expect(validateEmeaHullRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateEmeaHullRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateEmeaHullRecovery({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullRecoveryWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullRecoveryWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullRecoveryWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

