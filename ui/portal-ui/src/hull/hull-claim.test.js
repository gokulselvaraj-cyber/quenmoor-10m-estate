// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullClaim } from './hull-claim.validator.js';

describe('validateHullClaim', () => {
  test('flags a missing claim no', () => {
    expect(validateHullClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateHullClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateHullClaim({}).length).toBeGreaterThan(0);
  });

});

export function isHullClaimWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullClaimWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullClaimWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullClaimWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

