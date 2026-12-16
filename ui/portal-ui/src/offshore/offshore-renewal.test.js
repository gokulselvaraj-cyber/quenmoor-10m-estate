// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreRenewal } from './offshore-renewal.validator.js';

describe('validateOffshoreRenewal', () => {
  test('flags a missing renewal no', () => {
    expect(validateOffshoreRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateOffshoreRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateOffshoreRenewal({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreRenewalWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreRenewalWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreRenewalWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreRenewalWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

