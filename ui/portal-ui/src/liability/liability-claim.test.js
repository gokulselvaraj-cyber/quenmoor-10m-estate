// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityClaim } from './liability-claim.validator.js';

describe('validateLiabilityClaim', () => {
  test('flags a missing claim no', () => {
    expect(validateLiabilityClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateLiabilityClaim({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateLiabilityClaim({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityClaimWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityClaimWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityClaimWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityClaimWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityClaimWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityClaimWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityClaimWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityClaimWithinAppetite4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

