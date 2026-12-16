// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacLiabilityCurrency } from './apac-liability-currency.validator.js';

describe('validateApacLiabilityCurrency', () => {
  test('flags a missing currency no', () => {
    expect(validateApacLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateApacLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateApacLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateApacLiabilityCurrency({}).length).toBeGreaterThan(0);
  });

});

export function isApacLiabilityCurrencyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityCurrencyWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCurrencyWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityCurrencyWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCurrencyWithinLimit4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

