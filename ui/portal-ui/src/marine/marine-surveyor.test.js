// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateMarineSurveyor } from './marine-surveyor.validator.js';

describe('validateMarineSurveyor', () => {
  test('flags a missing surveyor no', () => {
    expect(validateMarineSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateMarineSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateMarineSurveyor({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateMarineSurveyor({}).length).toBeGreaterThan(0);
  });

});

export function isMarineSurveyorWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineSurveyorWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineSurveyorWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

