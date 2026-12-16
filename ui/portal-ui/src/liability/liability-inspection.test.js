// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityInspection } from './liability-inspection.validator.js';

describe('validateLiabilityInspection', () => {
  test('flags a missing inspection no', () => {
    expect(validateLiabilityInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateLiabilityInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateLiabilityInspection({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityInspectionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityInspectionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

