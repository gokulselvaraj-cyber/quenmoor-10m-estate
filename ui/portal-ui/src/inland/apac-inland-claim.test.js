// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacInlandClaim } from './apac-inland-claim.validator.js';

describe('validateApacInlandClaim', () => {
  test('flags a missing claim no', () => {
    expect(validateApacInlandClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateApacInlandClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateApacInlandClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateApacInlandClaim({}).length).toBeGreaterThan(0);
  });

});

export function isApacInlandClaimWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandClaimWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandClaimWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandClaimWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandClaimWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacInlandClaimWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandClaimWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

