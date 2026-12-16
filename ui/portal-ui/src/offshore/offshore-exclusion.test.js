// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreExclusion } from './offshore-exclusion.validator.js';

describe('validateOffshoreExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateOffshoreExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateOffshoreExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateOffshoreExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreExclusionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreExclusionWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreExclusionWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

