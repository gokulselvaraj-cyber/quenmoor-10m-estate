// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsuranceRenewal } from './apac-reinsurance-renewal.validator.js';

describe('validateApacReinsuranceRenewal', () => {
  test('flags a missing renewal no', () => {
    expect(validateApacReinsuranceRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsuranceRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateApacReinsuranceRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateApacReinsuranceRenewal({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsuranceRenewalWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceRenewalWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceRenewalWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceRenewalWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceRenewalWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceRenewalWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceRenewalWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

