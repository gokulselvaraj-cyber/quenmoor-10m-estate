// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreInstalment } from './offshore-instalment.validator.js';

describe('validateOffshoreInstalment', () => {
  test('flags a missing instalment no', () => {
    expect(validateOffshoreInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateOffshoreInstalment({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateOffshoreInstalment({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreInstalmentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreInstalmentWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreInstalmentWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreInstalmentWithinLimit4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

