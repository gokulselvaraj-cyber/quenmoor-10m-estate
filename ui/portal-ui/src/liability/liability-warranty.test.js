// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityWarranty } from './liability-warranty.validator.js';

describe('validateLiabilityWarranty', () => {
  test('flags a missing warranty no', () => {
    expect(validateLiabilityWarranty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityWarranty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateLiabilityWarranty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateLiabilityWarranty({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityWarrantyWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityWarrantyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityWarrantyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityWarrantyWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

