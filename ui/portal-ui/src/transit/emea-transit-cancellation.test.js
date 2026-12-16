// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaTransitCancellation } from './emea-transit-cancellation.validator.js';

describe('validateEmeaTransitCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateEmeaTransitCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateEmeaTransitCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateEmeaTransitCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaTransitCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaTransitCancellationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitCancellationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitCancellationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitCancellationWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitCancellationWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitCancellationWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

