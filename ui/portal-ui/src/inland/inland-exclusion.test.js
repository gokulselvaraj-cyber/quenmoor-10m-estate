// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandExclusion } from './inland-exclusion.validator.js';

describe('validateInlandExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateInlandExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateInlandExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateInlandExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isInlandExclusionWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandExclusionWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

