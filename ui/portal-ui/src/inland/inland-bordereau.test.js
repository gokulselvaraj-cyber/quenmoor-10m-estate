// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandBordereau } from './inland-bordereau.validator.js';

describe('validateInlandBordereau', () => {
  test('flags a missing bordereau no', () => {
    expect(validateInlandBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateInlandBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateInlandBordereau({}).length).toBeGreaterThan(0);
  });

});

export function isInlandBordereauWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandBordereauWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandBordereauWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandBordereauWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandBordereauWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

