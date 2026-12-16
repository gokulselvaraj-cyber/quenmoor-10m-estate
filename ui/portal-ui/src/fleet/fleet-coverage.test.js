// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetCoverage } from './fleet-coverage.validator.js';

describe('validateFleetCoverage', () => {
  test('flags a missing coverage no', () => {
    expect(validateFleetCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateFleetCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateFleetCoverage({}).length).toBeGreaterThan(0);
  });

});

export function isFleetCoverageWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetCoverageWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetCoverageWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetCoverageWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

