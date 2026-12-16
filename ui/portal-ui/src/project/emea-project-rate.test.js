// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectRate } from './emea-project-rate.validator.js';

describe('validateEmeaProjectRate', () => {
  test('flags a missing rate no', () => {
    expect(validateEmeaProjectRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateEmeaProjectRate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateEmeaProjectRate({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectRateWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectRateWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectRateWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectRateWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectRateWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectRateWithinLimit4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

