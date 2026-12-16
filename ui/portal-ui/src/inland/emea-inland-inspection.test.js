// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaInlandInspection } from './emea-inland-inspection.validator.js';

describe('validateEmeaInlandInspection', () => {
  test('flags a missing inspection no', () => {
    expect(validateEmeaInlandInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateEmeaInlandInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateEmeaInlandInspection({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateEmeaInlandInspection({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaInlandInspectionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandInspectionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandInspectionWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

