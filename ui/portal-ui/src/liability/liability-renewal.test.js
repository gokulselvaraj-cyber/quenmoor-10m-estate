// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityRenewal } from './liability-renewal.validator.js';

describe('validateLiabilityRenewal', () => {
  test('flags a missing renewal no', () => {
    expect(validateLiabilityRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateLiabilityRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateLiabilityRenewal({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityRenewalWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityRenewalWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityRenewalWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityRenewalWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityRenewalWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityRenewalWithinAppetite5(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityRenewalWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityRenewalWithinAppetite6(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityRenewalWithinAppetite7(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

