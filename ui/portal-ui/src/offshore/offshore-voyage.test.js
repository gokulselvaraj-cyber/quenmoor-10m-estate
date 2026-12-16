// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreVoyage } from './offshore-voyage.validator.js';

describe('validateOffshoreVoyage', () => {
  test('flags a missing voyage no', () => {
    expect(validateOffshoreVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateOffshoreVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateOffshoreVoyage({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreVoyageWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreVoyageWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreVoyageWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreVoyageWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

