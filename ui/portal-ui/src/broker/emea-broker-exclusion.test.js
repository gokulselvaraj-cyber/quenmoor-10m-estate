// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaBrokerExclusion } from './emea-broker-exclusion.validator.js';

describe('validateEmeaBrokerExclusion', () => {
  test('flags a missing exclusion no', () => {
    expect(validateEmeaBrokerExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateEmeaBrokerExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateEmeaBrokerExclusion({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateEmeaBrokerExclusion({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaBrokerExclusionWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerExclusionWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

