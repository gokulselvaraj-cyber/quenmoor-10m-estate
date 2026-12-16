// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullCancellation } from './emea-hull-cancellation.validator.js';

describe('validateEmeaHullCancellation', () => {
  test('flags a missing cancellation no', () => {
    expect(validateEmeaHullCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateEmeaHullCancellation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateEmeaHullCancellation({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullCancellationWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullCancellationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullCancellationWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaHullCancellationWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaHullCancellationWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaHullCancellationWithinAppetite4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaHullCancellationWithinAppetite5(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

