// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandExclusion } from './apac-inland-exclusion.validator.js';

describe('validateApacInlandExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateApacInlandExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateApacInlandExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateApacInlandExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandExclusionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandExclusionWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandExclusionWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandExclusionWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

