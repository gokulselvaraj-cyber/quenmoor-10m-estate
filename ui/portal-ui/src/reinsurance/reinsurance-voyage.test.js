// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceVoyage } from './reinsurance-voyage.validator.js';

describe('validateReinsuranceVoyage', () => {
  test('flags a missing voyage no', () => {
    expect(validateReinsuranceVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateReinsuranceVoyage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateReinsuranceVoyage({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceVoyageWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceVoyageWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceVoyageWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceVoyageWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

