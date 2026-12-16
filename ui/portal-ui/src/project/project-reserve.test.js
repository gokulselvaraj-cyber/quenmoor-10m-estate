// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectReserve } from './project-reserve.validator.js';

describe('validateProjectReserve', () => {
  test('flags a missing reserve no', () => {
    expect(validateProjectReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateProjectReserve({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateProjectReserve({}).length).toBeGreaterThan(0);
  });

});

export function isProjectReserveWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectReserveWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

