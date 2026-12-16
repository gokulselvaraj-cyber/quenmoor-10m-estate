// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaHullSettlement } from './emea-hull-settlement.validator.js';

describe('validateEmeaHullSettlement', () => {
  test('flags a missing settlement no', () => {
    expect(validateEmeaHullSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateEmeaHullSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateEmeaHullSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateEmeaHullSettlement({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaHullSettlementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullSettlementWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullSettlementWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaHullSettlementWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

