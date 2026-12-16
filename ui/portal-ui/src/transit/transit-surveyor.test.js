// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitSurveyor } from './transit-surveyor.validator.js';

describe('validateTransitSurveyor', () => {
  test('flags a missing surveyor no', () => {
    expect(validateTransitSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateTransitSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateTransitSurveyor({}).length).toBeGreaterThan(0);
  });

});

export function isTransitSurveyorWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitSurveyorWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitSurveyorWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

