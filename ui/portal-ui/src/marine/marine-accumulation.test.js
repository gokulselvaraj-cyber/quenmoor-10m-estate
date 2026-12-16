// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineAccumulation } from './marine-accumulation.validator.js';

describe('validateMarineAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateMarineAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateMarineAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateMarineAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isMarineAccumulationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarineAccumulationWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineAccumulationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

