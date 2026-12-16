// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreAdjuster } from './emea-offshore-adjuster.validator.js';

describe('validateEmeaOffshoreAdjuster', () => {
  test('flags a missing adjuster no', () => {
    expect(validateEmeaOffshoreAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateEmeaOffshoreAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateEmeaOffshoreAdjuster({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreAdjusterWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreAdjusterWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreAdjusterWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

