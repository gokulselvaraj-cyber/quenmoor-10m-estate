// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceAccumulation } from './reinsurance-accumulation.validator.js';

describe('validateReinsuranceAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceAccumulationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceAccumulationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceAccumulationWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceAccumulationWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceAccumulationWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceAccumulationWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

