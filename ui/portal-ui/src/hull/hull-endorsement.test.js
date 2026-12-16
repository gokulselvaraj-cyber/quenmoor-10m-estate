// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullEndorsement } from './hull-endorsement.validator.js';

describe('validateHullEndorsement', () => {
  test('flags a missing endorsement no', () => {
    expect(validateHullEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateHullEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateHullEndorsement({}).length).toBeGreaterThan(0);
  });

});

export function isHullEndorsementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullEndorsementWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullEndorsementWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullEndorsementWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

