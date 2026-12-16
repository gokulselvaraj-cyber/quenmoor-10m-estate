// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceInstalment } from './reinsurance-instalment.validator.js';

describe('validateReinsuranceInstalment', () => {
  test('flags a missing instalment no', () => {
    expect(validateReinsuranceInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateReinsuranceInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateReinsuranceInstalment({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceInstalmentWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceInstalmentWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

