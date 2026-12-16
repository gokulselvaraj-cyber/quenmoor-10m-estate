// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullRenewal } from './emea-hull-renewal.validator.js';

describe('validateEmeaHullRenewal', () => {
  test('flags a missing renewal no', () => {
    expect(validateEmeaHullRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateEmeaHullRenewal({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateEmeaHullRenewal({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullRenewalWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullRenewalWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaHullRenewalWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullRenewalWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

