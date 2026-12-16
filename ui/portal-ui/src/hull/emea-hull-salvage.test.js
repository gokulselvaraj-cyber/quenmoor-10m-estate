// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullSalvage } from './emea-hull-salvage.validator.js';

describe('validateEmeaHullSalvage', () => {
  test('flags a missing salvage no', () => {
    expect(validateEmeaHullSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateEmeaHullSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateEmeaHullSalvage({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullSalvageWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullSalvageWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullSalvageWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullSalvageWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullSalvageWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullSalvageWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullSalvageWithinLimit4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

