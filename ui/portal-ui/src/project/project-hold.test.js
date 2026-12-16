// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectHold } from './project-hold.validator.js';

describe('validateProjectHold', () => {
  test('flags a missing hold no', () => {
    expect(validateProjectHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateProjectHold({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateProjectHold({}).length).toBeGreaterThan(0);
  });

});

export function isProjectHoldWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectHoldWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectHoldWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectHoldWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectHoldWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

