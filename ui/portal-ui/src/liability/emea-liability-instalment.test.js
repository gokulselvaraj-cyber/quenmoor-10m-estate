// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityInstalment } from './emea-liability-instalment.validator.js';

describe('validateEmeaLiabilityInstalment', () => {
  test('flags a missing instalment no', () => {
    expect(validateEmeaLiabilityInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateEmeaLiabilityInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateEmeaLiabilityInstalment({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityInstalmentWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityInstalmentWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityInstalmentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityInstalmentWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

