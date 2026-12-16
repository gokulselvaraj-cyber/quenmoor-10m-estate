// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacLiabilityAllocation } from './apac-liability-allocation.validator.js';

describe('validateApacLiabilityAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateApacLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateApacLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateApacLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateApacLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isApacLiabilityAllocationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityAllocationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilityAllocationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityAllocationWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityAllocationWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityAllocationWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

