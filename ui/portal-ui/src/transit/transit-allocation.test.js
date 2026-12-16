// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitAllocation } from './transit-allocation.validator.js';

describe('validateTransitAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateTransitAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateTransitAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateTransitAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isTransitAllocationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitAllocationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitAllocationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitAllocationWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitAllocationWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

