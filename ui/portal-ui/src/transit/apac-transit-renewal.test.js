// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacTransitRenewal } from './apac-transit-renewal.validator.js';

describe('validateApacTransitRenewal', () => {
  test('flags a missing renewal no', () => {
    expect(validateApacTransitRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateApacTransitRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateApacTransitRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateApacTransitRenewal({}).length).toBeGreaterThan(0);
  });

});

export function isApacTransitRenewalWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitRenewalWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitRenewalWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitRenewalWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitRenewalWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitRenewalWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitRenewalWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

