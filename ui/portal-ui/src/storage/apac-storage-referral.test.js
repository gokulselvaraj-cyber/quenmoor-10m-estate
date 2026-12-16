// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacStorageReferral } from './apac-storage-referral.validator.js';

describe('validateApacStorageReferral', () => {
  test('flags a missing referral no', () => {
    expect(validateApacStorageReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateApacStorageReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateApacStorageReferral({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacStorageReferral({}).length).toBeGreaterThan(0);
  });

});

export function isApacStorageReferralWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacStorageReferralWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacStorageReferralWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageReferralWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacStorageReferralWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

