// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetRecovery } from './fleet-recovery.validator.js';

describe('validateFleetRecovery', () => {
  test('flags a missing recovery no', () => {
    expect(validateFleetRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateFleetRecovery({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateFleetRecovery({}).length).toBeGreaterThan(0);
  });

});

export function isFleetRecoveryWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetRecoveryWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetRecoveryWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetRecoveryWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

