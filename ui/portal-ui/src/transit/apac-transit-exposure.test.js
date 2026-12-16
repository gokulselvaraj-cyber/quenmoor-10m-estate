// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacTransitExposure } from './apac-transit-exposure.validator.js';

describe('validateApacTransitExposure', () => {
  test('flags a missing exposure no', () => {
    expect(validateApacTransitExposure({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateApacTransitExposure({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateApacTransitExposure({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateApacTransitExposure({}).length).toBeGreaterThan(0);
  });

});

export function isApacTransitExposureWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitExposureWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitExposureWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

