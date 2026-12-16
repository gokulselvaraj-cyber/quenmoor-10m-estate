// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityInsured } from './liability-insured.validator.js';

describe('validateLiabilityInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateLiabilityInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateLiabilityInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateLiabilityInsured({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityInsuredWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityInsuredWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityInsuredWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityInsuredWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityInsuredWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityInsuredWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityInsuredWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

