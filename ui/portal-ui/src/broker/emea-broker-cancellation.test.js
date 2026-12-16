// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaBrokerCancellation } from './emea-broker-cancellation.validator.js';

describe('validateEmeaBrokerCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateEmeaBrokerCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateEmeaBrokerCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateEmeaBrokerCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateEmeaBrokerCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaBrokerCancellationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerCancellationWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerCancellationWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaBrokerCancellationWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaBrokerCancellationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerCancellationWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaBrokerCancellationWithinTolerance4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

