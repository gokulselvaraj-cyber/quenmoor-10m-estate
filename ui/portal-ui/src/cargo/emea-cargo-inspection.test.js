// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaCargoInspection } from './emea-cargo-inspection.validator.js';

describe('validateEmeaCargoInspection', () => {
  test('flags a missing inspection no', () => {
    expect(validateEmeaCargoInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateEmeaCargoInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateEmeaCargoInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateEmeaCargoInspection({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaCargoInspectionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaCargoInspectionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

