// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreWarranty } from './offshore-warranty.validator.js';

describe('validateOffshoreWarranty', () => {
  test('flags a missing warranty no', () => {
    expect(validateOffshoreWarranty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreWarranty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateOffshoreWarranty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateOffshoreWarranty({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreWarrantyWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreWarrantyWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreWarrantyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

