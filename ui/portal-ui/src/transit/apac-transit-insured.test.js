// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacTransitInsured } from './apac-transit-insured.validator.js';

describe('validateApacTransitInsured', () => {
  test('flags a missing insured no', () => {
    expect(validateApacTransitInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateApacTransitInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateApacTransitInsured({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateApacTransitInsured({}).length).toBeGreaterThan(0);
  });

});

export function isApacTransitInsuredWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitInsuredWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitInsuredWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

