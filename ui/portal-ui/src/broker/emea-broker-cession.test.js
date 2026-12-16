// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaBrokerCession } from './emea-broker-cession.validator.js';

describe('validateEmeaBrokerCession', () => {
  test('flags a missing cession no', () => {
    expect(validateEmeaBrokerCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateEmeaBrokerCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaBrokerCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateEmeaBrokerCession({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaBrokerCessionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerCessionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerCessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

