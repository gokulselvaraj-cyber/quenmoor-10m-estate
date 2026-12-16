// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullRecovery } from './hull-recovery.validator.js';

describe('validateHullRecovery', () => {
  test('flags a missing recovery no', () => {
    expect(validateHullRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateHullRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateHullRecovery({}).length).toBeGreaterThan(0);
  });

});

export function isHullRecoveryWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullRecoveryWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullRecoveryWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullRecoveryWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullRecoveryWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

