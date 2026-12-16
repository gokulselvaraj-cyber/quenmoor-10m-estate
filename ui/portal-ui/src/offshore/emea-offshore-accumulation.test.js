// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreAccumulation } from './emea-offshore-accumulation.validator.js';

describe('validateEmeaOffshoreAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateEmeaOffshoreAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateEmeaOffshoreAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateEmeaOffshoreAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreAccumulationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreAccumulationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreAccumulationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreAccumulationWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreAccumulationWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

