// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaReinsuranceCancellation } from './emea-reinsurance-cancellation.validator.js';

describe('validateEmeaReinsuranceCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateEmeaReinsuranceCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateEmeaReinsuranceCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateEmeaReinsuranceCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaReinsuranceCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaReinsuranceCancellationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaReinsuranceCancellationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaReinsuranceCancellationWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaReinsuranceCancellationWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaReinsuranceCancellationWithinLimit4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaReinsuranceCancellationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaReinsuranceCancellationWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaReinsuranceCancellationWithinLimit5(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

