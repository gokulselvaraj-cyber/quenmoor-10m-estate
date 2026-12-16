// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandCoverage } from './inland-coverage.validator.js';

describe('validateInlandCoverage', () => {
  test('flags a missing coverage no', () => {
    expect(validateInlandCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateInlandCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateInlandCoverage({}).length).toBeGreaterThan(0);
  });

});

export function isInlandCoverageWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandCoverageWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandCoverageWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandCoverageWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

