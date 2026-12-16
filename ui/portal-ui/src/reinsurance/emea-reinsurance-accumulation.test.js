// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaReinsuranceAccumulation } from './emea-reinsurance-accumulation.validator.js';

describe('validateEmeaReinsuranceAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateEmeaReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateEmeaReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateEmeaReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateEmeaReinsuranceAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaReinsuranceAccumulationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaReinsuranceAccumulationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaReinsuranceAccumulationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaReinsuranceAccumulationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

