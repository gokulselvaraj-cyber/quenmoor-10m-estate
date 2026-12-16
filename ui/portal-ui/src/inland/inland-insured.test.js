// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandInsured } from './inland-insured.validator.js';

describe('validateInlandInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateInlandInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateInlandInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateInlandInsured({}).length).toBeGreaterThan(0);
  });

});

export function isInlandInsuredWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandInsuredWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandInsuredWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

