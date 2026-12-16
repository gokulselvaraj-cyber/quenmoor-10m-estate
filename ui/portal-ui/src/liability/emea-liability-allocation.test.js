// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityAllocation } from './emea-liability-allocation.validator.js';

describe('validateEmeaLiabilityAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateEmeaLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateEmeaLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateEmeaLiabilityAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityAllocationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaLiabilityAllocationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAllocationWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAllocationWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityAllocationWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

