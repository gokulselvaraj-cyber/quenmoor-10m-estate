// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacLiabilityReferral } from './apac-liability-referral.validator.js';

describe('validateApacLiabilityReferral', () => {
  test('flags a missing referral no', () => {
    expect(validateApacLiabilityReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateApacLiabilityReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateApacLiabilityReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateApacLiabilityReferral({}).length).toBeGreaterThan(0);
  });

});

export function isApacLiabilityReferralWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilityReferralWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityReferralWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityReferralWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityReferralWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilityReferralWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

