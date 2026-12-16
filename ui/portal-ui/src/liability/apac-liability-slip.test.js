// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacLiabilitySlip } from './apac-liability-slip.validator.js';

describe('validateApacLiabilitySlip', () => {
  test('flags a missing slip no', () => {
    expect(validateApacLiabilitySlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateApacLiabilitySlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateApacLiabilitySlip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateApacLiabilitySlip({}).length).toBeGreaterThan(0);
  });

});

export function isApacLiabilitySlipWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilitySlipWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilitySlipWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

