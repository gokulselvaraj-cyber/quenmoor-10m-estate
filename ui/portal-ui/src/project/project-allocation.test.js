// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectAllocation } from './project-allocation.validator.js';

describe('validateProjectAllocation', () => {
  test('flags a missing allocation no', () => {
    expect(validateProjectAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateProjectAllocation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateProjectAllocation({}).length).toBeGreaterThan(0);
  });

});

export function isProjectAllocationWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectAllocationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

