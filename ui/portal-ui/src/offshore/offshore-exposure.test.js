// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreExposure } from './offshore-exposure.validator.js';

describe('validateOffshoreExposure', () => {
  test('flags a missing exposure no', () => {
    expect(validateOffshoreExposure({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreExposure({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateOffshoreExposure({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateOffshoreExposure({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreExposureWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreExposureWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreExposureWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreExposureWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

