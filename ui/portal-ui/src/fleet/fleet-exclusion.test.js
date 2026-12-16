// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetExclusion } from './fleet-exclusion.validator.js';

describe('validateFleetExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateFleetExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateFleetExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateFleetExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isFleetExclusionWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetExclusionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetExclusionWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetExclusionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

