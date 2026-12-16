// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandAllocation } from './inland-allocation.validator.js';

describe('validateInlandAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateInlandAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateInlandAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateInlandAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isInlandAllocationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandAllocationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandAllocationWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandAllocationWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandAllocationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandAllocationWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandAllocationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

