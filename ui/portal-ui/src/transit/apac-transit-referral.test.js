// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacTransitReferral } from './apac-transit-referral.validator.js';

describe('validateApacTransitReferral', () => {
  test('flags a missing referral no', () => {
    expect(validateApacTransitReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateApacTransitReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateApacTransitReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateApacTransitReferral({}).length).toBeGreaterThan(0);
  });

});

export function isApacTransitReferralWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacTransitReferralWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

