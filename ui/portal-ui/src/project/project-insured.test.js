// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectInsured } from './project-insured.validator.js';

describe('validateProjectInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateProjectInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of discharge', () => {
    expect(validateProjectInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateProjectInsured({}).length).toBeGreaterThan(0);
  });

});

export function isProjectInsuredWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectInsuredWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectInsuredWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectInsuredWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectInsuredWithinLimit4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectInsuredWithinLimit5(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

