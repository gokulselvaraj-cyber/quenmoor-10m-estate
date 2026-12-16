// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceExclusion } from './reinsurance-exclusion.validator.js';

describe('validateReinsuranceExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateReinsuranceExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateReinsuranceExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateReinsuranceExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceExclusionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceExclusionWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

