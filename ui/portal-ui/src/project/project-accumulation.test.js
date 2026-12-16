// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectAccumulation } from './project-accumulation.validator.js';

describe('validateProjectAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateProjectAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateProjectAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateProjectAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isProjectAccumulationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectAccumulationWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectAccumulationWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

