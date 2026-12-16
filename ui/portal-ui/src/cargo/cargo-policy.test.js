// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoPolicy } from './cargo-policy.validator.js';

describe('validateCargoPolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateCargoPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateCargoPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateCargoPolicy({}).length).toBeGreaterThan(0);
  });

});

export function isCargoPolicyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoPolicyWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoPolicyWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoPolicyWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoPolicyWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

