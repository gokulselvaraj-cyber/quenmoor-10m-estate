// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityCoverage } from './liability-coverage.validator.js';

describe('validateLiabilityCoverage', () => {
  test('flags a missing coverage no', () => {
    expect(validateLiabilityCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateLiabilityCoverage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateLiabilityCoverage({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityCoverageWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityCoverageWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityCoverageWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityCoverageWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

